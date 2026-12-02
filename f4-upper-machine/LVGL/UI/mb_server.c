/**
 * @file mb_server.c
 * @brief Modbus TCP server over LWIP netconn API.
 *
 * 等价于 Linux socket 编程的 accept 循环：listen:502 -> accept -> serve。
 * 功能码：0x03 读保持寄存器 / 0x06 写单寄存器 / 0x10 写多寄存器。
 * 单客户端串行服务：客户端断开（或 30s 超时）后立即回到 accept 等下一个。
 */

#include "mb_server.h"

#include "lwip/api.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "ui_app.h"

#include <string.h>

#define MB_PORT            502U
#define MB_HEADER_LEN      7U    /* MBAP: tid(2) pid(2) len(2) uid(1) */
#define MB_MAX_PDU         253U  /* Modbus PDU 上限 */
#define MB_MAX_REGS        32U   /* 单次读/写寄存器数上限 */
#define MB_LISTEN_TMO_MS   5000U /* accept 超时：回去检查 netconn 有效性 */
#define MB_CLIENT_TMO_MS   30000U/* 客户端空闲超时后断开，防连接泄漏 */

/* ---- 寄存器地址 ---------------------------------------------------------- */
#define MB_REG_STATUS      0x0001U
#define MB_REG_MATERIAL    0x0002U
#define MB_REG_FAULT       0x0003U
#define MB_REG_TARE        0x0004U
#define MB_REG_DRIFT       0x0005U  /* 0.1g 单位（与 d: 帧一致） */
#define MB_REG_MAT_BASE    0x0010U  /* 0x0010~0x0012 */
#define MB_REG_TOTAL       0x0013U
#define MB_REG_TGT_BASE    0x0020U  /* 0x0020~0x0022 */
#define MB_REG_PAR_BASE    0x0030U  /* 0x0030~0x0038 = p:1~p:9 */
#define MB_REG_CMD         0x0100U

/* ---- 状态字 -------------------------------------------------------------- */
#define MB_ST_IDLE         0U
#define MB_ST_RUNNING      1U
#define MB_ST_DONE         2U
#define MB_ST_OVER         3U
#define MB_ST_UNDER        4U
#define MB_ST_ESTOP        5U
#define MB_ST_WEIGHT       6U
#define MB_ST_MASTER_LOST  7U
#define MB_ST_F1_LOST      8U

/* TCP 是字节流：netconn_recv 一包可能含多条消息的字节。读完 want 字节后
 * 多出来的部分必须存入回推缓冲留给下一次 recv_bytes，否则会被 netbuf_delete
 * 连同缓冲一起丢掉（首个 bug：12 字节请求读 7 字节头后 PDU 全丢 → 超时）。 */
static uint8_t  s_pend[300U];
static uint16_t s_pend_len;

static void pend_reset(void) { s_pend_len = 0U; }

/* 从 netconn 读 want 字节（先消费回推缓冲，再阻塞收新包） */
static uint8_t recv_bytes(struct netconn *conn, uint8_t *buf, uint16_t want)
{
    uint16_t got = 0U;

    while ((got < want) && (s_pend_len > 0U))
    {
        buf[got++] = s_pend[0];
        s_pend_len--;
        if (s_pend_len > 0U)
            memmove(&s_pend[0], &s_pend[1], (size_t)s_pend_len);
    }

    while (got < want)
    {
        struct netbuf *nb = NULL;

        if ((netconn_recv(conn, &nb) != ERR_OK) || (nb == NULL)) return 0U;

        void   *data = NULL;
        u16_t   dlen = 0U;

        netbuf_first(nb);
        do
        {
            netbuf_data(nb, &data, &dlen);
            uint16_t take = (uint16_t)dlen;
            uint16_t need = (uint16_t)(want - got);

            if (take <= need)
            {
                memcpy(&buf[got], data, take);
                got = (uint16_t)(got + take);
            }
            else
            {
                uint16_t extra = (uint16_t)(take - need);
                memcpy(&buf[got], data, need);
                got = (uint16_t)(got + need);
                if (extra > (uint16_t)(sizeof(s_pend) - s_pend_len))
                    extra = (uint16_t)(sizeof(s_pend) - s_pend_len);
                memcpy(&s_pend[s_pend_len], &((const uint8_t *)data)[need], extra);
                s_pend_len = (uint16_t)(s_pend_len + extra);
            }
        } while (netbuf_next(nb) >= 0); /* 必须「排干」整个 netbuf：即使 got 已满，
            剩余块也要全部进 s_pend，否则随 netbuf_delete 一起丢（粘包丢数据） */

        netbuf_delete(nb);
    }
    return 1U;
}

static uint8_t send_response(struct netconn *conn, uint16_t tid, uint8_t unit,
                             const uint8_t *pdu, uint16_t pdu_len)
{
    uint8_t frame[MB_HEADER_LEN + MB_MAX_PDU];

    frame[0] = (uint8_t)(tid >> 8);
    frame[1] = (uint8_t)(tid & 0xFFU);
    frame[2] = 0U;                             /* protocol id = 0 */
    frame[3] = 0U;
    frame[4] = (uint8_t)((pdu_len + 1U) >> 8); /* len = PDU + unit id */
    frame[5] = (uint8_t)((pdu_len + 1U) & 0xFFU);
    frame[6] = unit;
    memcpy(&frame[MB_HEADER_LEN], pdu, pdu_len);

    /* 单次 write：保证一帧尽量不跨 TCP 段，简化对端拼帧 */
    return (netconn_write(conn, frame, (uint16_t)(MB_HEADER_LEN + pdu_len), NETCONN_COPY) == ERR_OK) ? 1U : 0U;
}

/* 状态字映射（与 Screen1 状态优先级一致） */
static uint16_t status_word(const app_state_t *st)
{
    if ((st->estop_req != 0U) || (st->estop_latched != 0U)) return MB_ST_ESTOP;
    if (st->fault_code == APP_FAULT_MASTER_LOST) return MB_ST_MASTER_LOST;
    if (st->fault_code == APP_FAULT_WEIGHT)      return MB_ST_WEIGHT;
    if (st->fault_code == APP_FAULT_OVER)        return MB_ST_OVER;
    if (st->fault_code == APP_FAULT_UNDER)       return MB_ST_UNDER;
    if (App_LinkUp(st) == 0U)                    return MB_ST_F1_LOST;
    if (st->all_done != 0U)                      return MB_ST_DONE;
    if ((st->cmd_running != 0U) || (st->f1_running != 0U)) return MB_ST_RUNNING;
    return MB_ST_IDLE;
}

static uint16_t read_reg(uint16_t addr, const app_state_t *st, const app_params_t *par)
{
    if ((addr >= MB_REG_MAT_BASE) && (addr < MB_REG_MAT_BASE + APP_MATERIAL_COUNT))
        return (uint16_t)st->material_g[addr - MB_REG_MAT_BASE];
    if ((addr >= MB_REG_TGT_BASE) && (addr < MB_REG_TGT_BASE + APP_MATERIAL_COUNT))
        return (uint16_t)st->targets[addr - MB_REG_TGT_BASE];
    if ((addr >= MB_REG_PAR_BASE) && (addr < MB_REG_PAR_BASE + 9U))
    {
        uint16_t i = (uint16_t)(addr - MB_REG_PAR_BASE); /* 0..8 = p:1~p:9 */
        if (i == 0U) return par->switch_pct;
        if (i == 1U) return par->zt_idle_s;
        if (i == 2U) return par->zt_window_s;
        if (i < 6U)  return par->pos_tol[i - 3U];
        return par->neg_tol[i - 6U];
    }

    switch (addr)
    {
        case MB_REG_STATUS:   return status_word(st);
        case MB_REG_MATERIAL: return (uint16_t)(st->cur_material + 1U);
        case MB_REG_FAULT:    return st->fault_code;
        case MB_REG_TARE:     return (uint16_t)st->tare_g;   /* int32 截断 int16，皮重不会超 ±32767g */
        case MB_REG_DRIFT:    return (uint16_t)st->drift_g;  /* 0.1g */
        case MB_REG_TOTAL:    return (uint16_t)(st->material_g[0] + st->material_g[1] + st->material_g[2]);
        case MB_REG_CMD:      return 0U;                     /* 命令寄存器只写 */
        default:              return 0U;
    }
}

static uint8_t write_reg(uint16_t addr, uint16_t val, uint8_t *sync_params)
{
    if ((addr >= MB_REG_TGT_BASE) && (addr < MB_REG_TGT_BASE + APP_MATERIAL_COUNT))
        return App_SetTarget((uint8_t)(addr - MB_REG_TGT_BASE), (int32_t)val);

    if ((addr >= MB_REG_PAR_BASE) && (addr < MB_REG_PAR_BASE + 9U))
    {
        if (App_SetParam((uint8_t)(addr - MB_REG_PAR_BASE + 1U), (int32_t)val) == 0U) return 0U;
        *sync_params = 1U; /* 批量写完后一次性下发 p:1~9 */
        return 1U;
    }

    if (addr == MB_REG_CMD)
    {
        switch (val)
        {
            case 1U: return App_RequestStart();
            case 2U: return App_RequestStop();
            case 3U: return App_RequestEstop();
            default: return 0U;
        }
    }
    return 0U; /* 只读地址 / 未知地址 */
}

static uint16_t build_exc(uint8_t *resp, uint8_t fc, uint8_t code)
{
    resp[0] = (uint8_t)(fc | 0x80U);
    resp[1] = code;
    return 2U;
}

static void serve_client(struct netconn *conn)
{
    pend_reset(); /* 新客户端：丢弃旧连接遗留的回推数据 */

    for (;;)
    {
        uint8_t  hdr[MB_HEADER_LEN];
        uint8_t  pdu[MB_MAX_PDU];
        uint8_t  resp[MB_MAX_PDU];
        uint16_t rlen = 0U;
        uint8_t  sync_par = 0U;

        if (recv_bytes(conn, hdr, MB_HEADER_LEN) == 0U) return;

        uint16_t tid  = (uint16_t)(((uint16_t)hdr[0] << 8) | hdr[1]);
        uint16_t pid  = (uint16_t)(((uint16_t)hdr[2] << 8) | hdr[3]);
        uint16_t len  = (uint16_t)(((uint16_t)hdr[4] << 8) | hdr[5]);
        uint8_t  unit = hdr[6];

        /* 协议号非 0 / 长度非法(合法请求至少含功能码1字节, len≥2) → 断开重同步 */
        if ((pid != 0U) || (len < 2U) || (len > (uint16_t)(MB_MAX_PDU + 1U))) return;
        if (recv_bytes(conn, pdu, (uint16_t)(len - 1U)) == 0U) return;

        uint16_t pdulen = (uint16_t)(len - 1U);
        uint8_t  fc     = pdu[0];

        if ((fc == 0x03U) && (pdulen >= 5U))
        {
            uint16_t addr = (uint16_t)(((uint16_t)pdu[1] << 8) | pdu[2]);
            uint16_t cnt  = (uint16_t)(((uint16_t)pdu[3] << 8) | pdu[4]);

            if ((cnt < 1U) || (cnt > MB_MAX_REGS))
            {
                rlen = build_exc(resp, fc, 3U); /* illegal data value */
            }
            else
            {
                app_state_t  st;
                app_params_t par;
                App_GetState(&st);
                App_GetParams(&par);

                resp[0] = fc;
                resp[1] = (uint8_t)(cnt * 2U);
                for (uint16_t i = 0U; i < cnt; i++)
                {
                    uint16_t v = read_reg((uint16_t)(addr + i), &st, &par);
                    resp[2U + (2U * i)]      = (uint8_t)(v >> 8);
                    resp[3U + (2U * i)]      = (uint8_t)(v & 0xFFU);
                }
                rlen = (uint16_t)(2U + (2U * cnt));
            }
        }
        else if ((fc == 0x06U) && (pdulen >= 5U))
        {
            uint16_t addr = (uint16_t)(((uint16_t)pdu[1] << 8) | pdu[2]);
            uint16_t val  = (uint16_t)(((uint16_t)pdu[3] << 8) | pdu[4]);

            if (write_reg(addr, val, &sync_par) != 0U)
            {
                memcpy(resp, pdu, 5U); /* 0x06 正常响应 = 请求回显 */
                rlen = 5U;
            }
            else
            {
                rlen = build_exc(resp, fc, 2U); /* illegal data address */
            }
        }
        else if ((fc == 0x10U) && (pdulen >= 6U))
        {
            uint16_t addr = (uint16_t)(((uint16_t)pdu[1] << 8) | pdu[2]);
            uint16_t cnt  = (uint16_t)(((uint16_t)pdu[3] << 8) | pdu[4]);
            uint8_t  bc   = pdu[5];

            if ((cnt < 1U) || (cnt > MB_MAX_REGS) || (bc != (uint8_t)(cnt * 2U)) ||
                (pdulen < (uint16_t)(6U + bc)))
            {
                rlen = build_exc(resp, fc, 3U);
            }
            else
            {
                uint8_t bad = 0U;
                for (uint16_t i = 0U; i < cnt; i++)
                {
                    uint16_t v = (uint16_t)(((uint16_t)pdu[6U + (2U * i)] << 8) |
                                             pdu[7U + (2U * i)]);
                    if (write_reg((uint16_t)(addr + i), v, &sync_par) == 0U) bad = 1U;
                }

                if (bad != 0U)
                {
                    rlen = build_exc(resp, fc, 2U);
                }
                else
                {
                    resp[0] = fc;
                    resp[1] = pdu[1];
                    resp[2] = pdu[2];
                    resp[3] = pdu[3];
                    resp[4] = pdu[4];
                    rlen = 5U;
                }
            }

            if (sync_par != 0U) (void)App_RequestParamsSync();
        }
        else
        {
            rlen = build_exc(resp, fc, 1U); /* illegal function */
        }

        if (send_response(conn, tid, unit, resp, rlen) == 0U) return;
    }
}

void MBServer_Task(void *argument)
{
    (void)argument;

    for (;;)
    {
        struct netconn *listen = netconn_new(NETCONN_TCP);
        if (listen == NULL) { osDelay(1000U); continue; }

        if ((netconn_bind(listen, IP_ADDR_ANY, MB_PORT) != ERR_OK) ||
            (netconn_listen(listen) != ERR_OK))
        {
            netconn_delete(listen);
            osDelay(1000U);
            continue;
        }
        netconn_set_recvtimeout(listen, MB_LISTEN_TMO_MS);

        for (;;)
        {
            struct netconn *client = NULL;

            if ((netconn_accept(listen, &client) != ERR_OK) || (client == NULL)) continue;

            netconn_set_recvtimeout(client, MB_CLIENT_TMO_MS);
            serve_client(client);
            netconn_close(client);
            netconn_delete(client);
        }
    }
}
