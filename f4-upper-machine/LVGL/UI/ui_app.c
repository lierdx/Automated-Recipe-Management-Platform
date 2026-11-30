/**
 * @file ui_app.c
 * @brief UART framing (protocol v2), command queue, auto material-switch
 *        state machine and shared state. No LVGL calls here.
 *
 * 线程契约：
 *   - HAL_UART_RxCpltCallback（中断）：只写 1 字节环形缓冲。
 *   - App_Process（connetF1Task，10ms）：解析、心跳、命令队列、换料状态机。
 *   - App_GetState（UI 任务）：osMutex 保护的状态快照。
 */

#include "ui_app.h"

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "usart.h"
#include "stm32f4xx_hal.h"

#include <stdio.h>
#include <string.h>

#define APP_RX_RING_SIZE      64U
#define APP_CMD_QUEUE_LEN     4U
#define APP_TX_FRAME_LEN      6U
#define APP_TX_TIMEOUT_MS     50U
#define APP_MAX_DIGITS        4U
#define APP_INTER_FRAME_GAP_MS 5U
/* 心跳：500ms 一帧 "h:1"，F1 以 2s 无有效帧判失联并安全停机 */
#define APP_HEARTBEAT_PERIOD_MS 500U

typedef enum
{
    APP_CMD_START = 1,
    APP_CMD_STOP,
    APP_CMD_ESTOP,
    APP_CMD_PARAMS
} app_cmd_type_t;

typedef struct
{
    uint8_t type;
    int32_t value;
} app_cmd_t;

const char *const app_material_names[APP_MATERIAL_COUNT] = { "玉米", "豆粕", "预混料" };

static osMessageQueueId_t s_cmd_queue = NULL;
static osMutexId_t        s_state_lock = NULL;
static app_state_t        s_state;

/* p: 参数块（RAM 生效值，App_SetParam 修改后标记待发，链路恢复自动补发） */
static app_params_t s_params;
static uint8_t      s_params_dirty;

/* 自动换料序列进行中（App_Process 私有，UI 通过 cmd_running 观察） */
static uint8_t s_feeding;

/* 完成显示锁定：三料完成后等重量稳定（2s 不变）即冻结显示，
 * w: 回传不再改写 料3累计/实际重量/总进度，直到下一次开始清除 */
#define APP_FREEZE_STABLE_MS 2000U
static uint8_t  s_display_frozen;
static int32_t  s_freeze_val;
static uint32_t s_freeze_tick;

/* ---- UART receive side -------------------------------------------------- */
static uint8_t           s_rx_byte;
static volatile uint8_t  s_rx_ring[APP_RX_RING_SIZE];
static volatile uint16_t s_rx_head;
static volatile uint16_t s_rx_tail;

/* ---- frame parser (only touched by App_Process) -------------------------
 * 接受前缀：w(重量) k(运行) r(料号) f(故障) e(急停状态)，其余字节用于重同步 */
static char    s_frame_type;
static uint8_t s_frame_have_colon;
static uint8_t s_frame_neg;        /* t:/d: 负号标志 */
static uint8_t s_digit_count;
static char    s_digits[APP_MAX_DIGITS + 1U];
static uint32_t s_last_heartbeat_tick;

static void state_lock(void)
{
    if (s_state_lock != NULL) (void)osMutexAcquire(s_state_lock, osWaitForever);
}

static void state_unlock(void)
{
    if (s_state_lock != NULL) (void)osMutexRelease(s_state_lock);
}

static uint8_t tx_frame(const char *body)
{
    uint8_t frame[APP_TX_FRAME_LEN];
    size_t len = strlen(body);
    HAL_StatusTypeDef st;

    if (len > sizeof(frame)) len = sizeof(frame);

    /* 6 字节定长帧，NUL 填充；帧间 5ms 间隔让 F1 的 ReceiveToIdle 重新挂起 */
    memset(frame, 0, sizeof(frame));
    memcpy(frame, body, len);

    st = HAL_UART_Transmit(&huart3, frame, APP_TX_FRAME_LEN, APP_TX_TIMEOUT_MS);
    return (st == HAL_OK) ? 1U : 0U;
}

static uint8_t tx_frame_gap(const char *body)
{
    uint8_t ok = tx_frame(body);
    osDelay(APP_INTER_FRAME_GAP_MS);
    return ok;
}

static void parser_reset(void)
{
    s_frame_type = 0;
    s_frame_have_colon = 0U;
    s_frame_neg = 0U;
    s_digit_count = 0U;
    s_digits[0] = '\0';
}

static void parser_finalize(void)
{
    if (s_digit_count > 0U)
    {
        int32_t value = 0;
        uint8_t i;

        for (i = 0U; i < s_digit_count; i++)
        {
            value = (value * 10) + (int32_t)(s_digits[i] - '0');
        }
        if (s_frame_neg != 0U)
        {
            value = -value;
        }

        state_lock();
        switch (s_frame_type)
        {
            case 'w':                       /* 当前料实际重量 */
                s_state.last_rx_tick = HAL_GetTick();
                s_state.rx_frames++;
                if (s_display_frozen == 0U)
                {
                    if ((value >= 0) && (value <= APP_TARGET_MAX_G))
                    {
                        s_state.actual_g = value;
                        s_state.material_g[s_state.cur_material] = value;
                        s_state.has_weight = 1U;
                    }
                    else
                    {
                        s_state.rx_errors++;
                    }
                }
                /* 锁定期间：只保链路，不改显示值 */
                break;

            case 'k':                       /* 运行状态回报 */
                s_state.f1_running = (value != 0) ? 1U : 0U;
                s_state.last_rx_tick = HAL_GetTick();
                s_state.rx_frames++;
                break;

            case 'r':                       /* 当前料号回报 1~3 */
                if ((value >= 1) && (value <= 3))
                {
                    s_state.f1_material = (uint8_t)value;
                    s_state.last_rx_tick = HAL_GetTick();
                    s_state.rx_frames++;
                }
                else
                {
                    s_state.rx_errors++;
                }
                break;

            case 'f':                       /* 故障码 */
                if ((value >= 0) && (value <= 9))
                {
                    s_state.fault_code = (uint8_t)value;
                    /* F1 欠差/超差锁存：立即终止自动换料序列。
                     * 若不终止，状态机看到 actual>=target 会推进下一料，
                     * 其 o:1 会清掉 F1 的锁存(f:4->f:0)，故障一闪而过。 */
                    if (((uint8_t)value == APP_FAULT_UNDER) ||
                        ((uint8_t)value == APP_FAULT_OVER))
                    {
                        s_feeding = 0U;
                        s_state.cmd_running = 0U;
                    }
                    s_state.last_rx_tick = HAL_GetTick();
                    s_state.rx_frames++;
                }
                else
                {
                    s_state.rx_errors++;
                }
                break;

            case 'e':                       /* 急停状态 1=已锁存 0=已复位 */
                s_state.estop_latched = (value != 0) ? 1U : 0U;
                if (s_state.estop_latched != 0U)
                {
                    /* F1 已锁存：本地同步停止序列 */
                    s_feeding = 0U;
                    s_state.cmd_running = 0U;
                }
                else
                {
                    s_state.estop_req = 0U; /* F1 已复位，清除本地急停标记 */
                }
                s_state.last_rx_tick = HAL_GetTick();
                s_state.rx_frames++;
                break;

            case 't':                       /* 皮重 g（可带负号） */
                s_state.tare_g = value;
                s_state.last_rx_tick = HAL_GetTick();
                s_state.rx_frames++;
                break;

            case 'd':                       /* 零点漂移 0.1g（可带负号） */
                s_state.drift_g = value;
                s_state.last_rx_tick = HAL_GetTick();
                s_state.rx_frames++;
                break;

            default:
                s_state.rx_errors++;
                break;
        }
        state_unlock();
    }
    else
    {
        state_lock();
        s_state.rx_errors++;
        state_unlock();
    }

    parser_reset();
}

static void parser_feed(uint8_t c)
{
    if (s_frame_type == 0)
    {
        if ((c == 'w') || (c == 'k') || (c == 'r') || (c == 'f') ||
            (c == 'e') || (c == 't') || (c == 'd'))
        {
            s_frame_type = (char)c;
        }
        return;
    }

    if (s_frame_have_colon == 0U)
    {
        if (c == ':')
        {
            s_frame_have_colon = 1U;
        }
        else if (c != s_frame_type)
        {
            parser_reset();
        }
        return;
    }

    /* 可选负号：仅作为负载首字符有效（t:/d: 皮重/漂移可为负） */
    if ((c == '-') && (s_digit_count == 0U) && (s_frame_neg == 0U))
    {
        s_frame_neg = 1U;
        return;
    }

    if ((c >= '0') && (c <= '9'))
    {
        if (s_digit_count < APP_MAX_DIGITS)
        {
            s_digits[s_digit_count++] = (char)c;
            s_digits[s_digit_count] = '\0';
        }
        if (s_digit_count >= APP_MAX_DIGITS)
        {
            parser_finalize();
        }
        return;
    }

    /* NUL 填充 / 任意非数字结束当前帧 */
    parser_finalize();
}

/* 启动某料：n:<i> -> w:<目标> -> o:1（帧间 5ms） */
static uint8_t start_material(uint8_t idx)
{
    char body[8];
    int32_t target;
    uint8_t ok;

    state_lock();
    target = s_state.targets[idx];
    state_unlock();

    if ((idx >= APP_MATERIAL_COUNT) || (target < APP_TARGET_MIN_G)) return 0U;

    (void)snprintf(body, sizeof(body), "n:%d", (int)(idx + 1U));
    ok = tx_frame_gap(body);
    if (ok == 0U) return 0U;

    (void)snprintf(body, sizeof(body), "w:%ld", (long)target);
    ok = tx_frame_gap(body);
    if (ok == 0U) return 0U;

    ok = tx_frame_gap("o:1");
    if (ok == 0U) return 0U;

    state_lock();
    s_state.cur_material = idx;
    s_state.target_g = target;
    s_state.actual_g = 0;
    s_state.has_weight = 0U;
    s_state.material_g[idx] = 0;
    s_state.cmd_running = 1U;
    s_state.all_done = 0U;
    state_unlock();

    return 1U;
}

/* 批量下发 p:1~9（帧间 5ms）。注意：会把 F4 侧 9 个参数全部发送，
 * 以 LCD 当前显示值为准（F1 侧直接改过的参数会被覆盖）。 */
static uint8_t send_params(void)
{
    char body[8];
    uint16_t vals[9];
    uint8_t i;
    uint8_t ok = 1U;

    vals[0] = s_params.switch_pct;
    vals[1] = s_params.zt_idle_s;
    vals[2] = s_params.zt_window_s;
    for (i = 0U; i < 3U; i++)
    {
        vals[3U + i] = s_params.pos_tol[i];
        vals[6U + i] = s_params.neg_tol[i];
    }
    for (i = 0U; i < 9U; i++)
    {
        (void)snprintf(body, sizeof(body), "p:%u%u", (unsigned)(i + 1U), (unsigned)vals[i]);
        if (tx_frame_gap(body) == 0U)
        {
            ok = 0U;
            break;
        }
    }
    return ok;
}

static void handle_command(const app_cmd_t *cmd)
{
    uint8_t ok = 1U;
    uint8_t i;

    switch (cmd->type)
    {        case APP_CMD_START:
            /* 急停锁存期间不允许启动 */
            state_lock();
            ok = ((s_state.estop_req == 0U) && (s_state.estop_latched == 0U)) ? 1U : 0U;
            state_unlock();
            if (ok != 0U)
            {
                s_feeding = start_material(0U);   /* 从料 1 开始整批 */
                ok = s_feeding;
                if (ok != 0U)
                {
                    /* 新批次：清空全部各料累计。
                     * 否则上一批已满的料（如豆粕）在轮到它之前一直显示旧值，
                     * 看起来像没有重新开始。同时解除完成显示锁定。 */
                    state_lock();
                    for (i = 0U; i < APP_MATERIAL_COUNT; i++)
                    {
                        s_state.material_g[i] = 0;
                    }
                    state_unlock();
                    s_display_frozen = 0U;
                    s_freeze_val = 0;
                }
            }
            break;

        case APP_CMD_STOP:
            ok = tx_frame("o:0");
            s_feeding = 0U;
            state_lock();
            s_state.cmd_running = 0U;
            state_unlock();
            break;

        case APP_CMD_ESTOP:
            ok = tx_frame("e:1");
            s_feeding = 0U;
            state_lock();
            s_state.estop_req = 1U;
            s_state.cmd_running = 0U;
            state_unlock();
            break;

        case APP_CMD_PARAMS:
            if (send_params() != 0U)
            {
                s_params_dirty = 0U;
            }
            else
            {
                s_params_dirty = 1U;   /* 发送失败，待链路恢复补发 */
            }
            ok = 1U;
            break;

        default:
            ok = 0U;
            break;
    }

    if (ok == 0U)
    {
        state_lock();
        s_state.tx_errors++;
        state_unlock();
    }
}

void App_Init(void)
{
    memset(&s_state, 0, sizeof(s_state));

    /* 默认配方（与 UI 初始显示一致）：玉米 20 / 豆粕 30 / 预混料 18 */
    s_state.targets[0] = 20;
    s_state.targets[1] = 30;
    s_state.targets[2] = 18;

    /* p: 参数默认值（与 F1 main.h 编译期默认一致）。
     * 不做上电自动同步，避免覆盖 F1 Flash 里已调好的参数；
     * 仅在 LCD "保存并返回" 或链路恢复补发时下发。 */
    s_params.switch_pct = 85U;
    s_params.zt_idle_s = 10U;
    s_params.zt_window_s = 5U;
    s_params.pos_tol[0] = 2U;
    s_params.pos_tol[1] = 2U;
    s_params.pos_tol[2] = 2U;
    s_params.neg_tol[0] = 2U;
    s_params.neg_tol[1] = 2U;
    s_params.neg_tol[2] = 2U;
    s_params_dirty = 0U;

    parser_reset();
    s_rx_head = 0U;
    s_rx_tail = 0U;
    s_feeding = 0U;

    if (s_state_lock == NULL)
    {
        s_state_lock = osMutexNew(NULL);
    }
    if (s_cmd_queue == NULL)
    {
        s_cmd_queue = osMessageQueueNew(APP_CMD_QUEUE_LEN, sizeof(app_cmd_t), NULL);
    }

    /* 1 字节中断接收：ISR 极小，丢字节后靠下一帧前缀自动重同步 */
    (void)HAL_UART_Receive_IT(&huart3, &s_rx_byte, 1U);
}

void App_Process(void)
{
    app_cmd_t cmd;

    /* 周期心跳（链路唯一依据） */
    if ((uint32_t)(HAL_GetTick() - s_last_heartbeat_tick) >= APP_HEARTBEAT_PERIOD_MS)
    {
        s_last_heartbeat_tick = HAL_GetTick();
        (void)tx_frame("h:1");
    }

    /* 优先处理急停等命令，再跑换料状态机 */
    if (s_cmd_queue != NULL)
    {
        while (osMessageQueueGet(s_cmd_queue, &cmd, NULL, 0U) == osOK)
        {
            handle_command(&cmd);
        }
    }

    /* 参数补发：链路恢复后自动下发待发参数 */
    if (s_params_dirty != 0U)
    {
        if ((uint32_t)(HAL_GetTick() - s_state.last_rx_tick) < APP_LINK_TIMEOUT_MS)
        {
            if (send_params() != 0U) s_params_dirty = 0U;
        }
    }

    /* 自动换料：当前料达到目标 -> o:0 -> 下一料 n:/w:/o:1；三料完成停机 */
    if (s_feeding != 0U)
    {        uint8_t cur;
        int32_t target;
        int32_t actual;
        uint8_t have;

        state_lock();
        cur = s_state.cur_material;
        target = s_state.targets[cur];
        actual = s_state.actual_g;
        have = s_state.has_weight;
        state_unlock();

        if ((have != 0U) && (actual >= target))
        {
            uint8_t flt;

            state_lock();
            flt = s_state.fault_code;
            state_unlock();

            (void)tx_frame("o:0");

            if ((flt == APP_FAULT_UNDER) || (flt == APP_FAULT_OVER))
            {
                /* F1 已欠差/超差锁存：不换料、不推进，终止序列等用户处理 */
                s_feeding = 0U;
                state_lock();
                s_state.cmd_running = 0U;
                state_unlock();
            }
            else if ((cur + 1U) < APP_MATERIAL_COUNT)
            {
                s_feeding = start_material((uint8_t)(cur + 1U));
            }
            else
            {
                s_feeding = 0U;
                state_lock();
                s_state.cmd_running = 0U;
                s_state.all_done = 1U;
                state_unlock();
            }
        }
    }

    /* RX 环形缓冲 -> 解析器 */
    while (s_rx_tail != s_rx_head)
    {
        uint16_t tail = s_rx_tail;
        uint8_t c = s_rx_ring[tail];
        s_rx_tail = (uint16_t)((tail + 1U) % APP_RX_RING_SIZE);
        parser_feed(c);
    }

    /* 完成显示锁定监控：三料完成后，actual 2s 不变即冻结 */
    if (s_display_frozen == 0U)
    {
        uint8_t done;
        int32_t a;

        state_lock();
        done = s_state.all_done;
        a = s_state.actual_g;
        state_unlock();

        if (done != 0U)
        {
            if (a != s_freeze_val)
            {
                s_freeze_val = a;
                s_freeze_tick = HAL_GetTick();
            }
            else if ((uint32_t)(HAL_GetTick() - s_freeze_tick) >= APP_FREEZE_STABLE_MS)
            {
                s_display_frozen = 1U;   /* 已稳定：锁定，w: 不再改写显示 */
            }
        }
        else
        {
            s_freeze_val = 0;
        }
    }
}

void App_GetState(app_state_t *out)
{
    if (out == NULL) return;

    state_lock();
    *out = s_state;
    state_unlock();
}

uint8_t App_LinkUp(const app_state_t *state)
{
    if (state == NULL) return 0U;

    return ((uint32_t)(HAL_GetTick() - state->last_rx_tick) < APP_LINK_TIMEOUT_MS)
               ? 1U : 0U;
}

uint8_t App_SetTarget(uint8_t idx, int32_t grams)
{
    if (idx >= APP_MATERIAL_COUNT) return 0U;
    if ((grams < APP_TARGET_MIN_G) || (grams > APP_TARGET_MAX_G)) return 0U;

    state_lock();
    s_state.targets[idx] = grams;
    state_unlock();
    return 1U;
}

static uint8_t queue_command(uint8_t type)
{
    app_cmd_t cmd;

    if (s_cmd_queue == NULL) return 0U;

    cmd.type = type;
    cmd.value = 0;

    return (osMessageQueuePut(s_cmd_queue, &cmd, 0U, 0U) == osOK) ? 1U : 0U;
}

uint8_t App_RequestStart(void)
{
    return queue_command(APP_CMD_START);
}

uint8_t App_RequestStop(void)
{
    return queue_command(APP_CMD_STOP);
}

uint8_t App_RequestEstop(void)
{
    return queue_command(APP_CMD_ESTOP);
}

void App_GetParams(app_params_t *out)
{
    if (out == NULL) return;

    state_lock();
    *out = s_params;
    state_unlock();
}

uint8_t App_SetParam(uint8_t pid, int32_t value)
{
    uint8_t ok = 0U;

    switch (pid)
    {
        case 1U:
            if ((value >= 50) && (value <= 95)) { s_params.switch_pct = (uint8_t)value; ok = 1U; }
            break;
        case 2U:
            if ((value >= 1) && (value <= 999)) { s_params.zt_idle_s = (uint16_t)value; ok = 1U; }
            break;
        case 3U:
            if ((value >= 1) && (value <= 60)) { s_params.zt_window_s = (uint16_t)value; ok = 1U; }
            break;
        case 4U: case 5U: case 6U:
            if ((value >= 0) && (value <= 999)) { s_params.pos_tol[pid - 4U] = (uint16_t)value; ok = 1U; }
            break;
        case 7U: case 8U: case 9U:
            if ((value >= 0) && (value <= 999)) { s_params.neg_tol[pid - 7U] = (uint16_t)value; ok = 1U; }
            break;
        default:
            break;
    }

    if (ok != 0U) s_params_dirty = 1U;
    return ok;
}

uint8_t App_RequestParamsSync(void)
{
    /* 链路不通：仅标记待发，App_Process 在链路恢复后自动补发 */
    if ((uint32_t)(HAL_GetTick() - s_state.last_rx_tick) >= APP_LINK_TIMEOUT_MS)
    {
        s_params_dirty = 1U;
        return 1U;
    }
    return queue_command(APP_CMD_PARAMS);
}

/* ---- UART interrupt context: copy only, never call LVGL ----------------- */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART3)
    {
        uint16_t next = (uint16_t)((s_rx_head + 1U) % APP_RX_RING_SIZE);

        if (next != s_rx_tail)
        {
            s_rx_ring[s_rx_head] = s_rx_byte;
            s_rx_head = next;
        }

        (void)HAL_UART_Receive_IT(&huart3, &s_rx_byte, 1U);
    }
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART3)
    {
        __HAL_UART_CLEAR_OREFLAG(huart);
        (void)HAL_UART_Receive_IT(&huart3, &s_rx_byte, 1U);
    }
}
