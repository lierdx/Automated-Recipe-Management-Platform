/**
 * @file ui_app.h
 * @brief F4<->F1 protocol v2/v2.1 shared state and command API (no LVGL here).
 *
 * 协议 v2（6 字节定长帧，NUL 填充，115200 8N1）：
 *   F4 -> F1 : w:<g>  当前料目标 1~9999（每料设一次）
 *              o:1/o:0 启动/停止当前料
 *              n:<i>  料号 1~3（每料开始前一次，F1 清零本料累计）
 *              h:1    心跳，500ms 固定发送
 *              e:1    急停命令（F1 立即停机并锁存）
 *              p:<号><值> v2.1 参数帧（见 app_params_t，保存参数时批量下发）
 *   F1 -> F4 : w:<g>  当前料实际重量，每 100ms（本料从 0 累计）
 *              k:<0/1> 运行状态回报（变化时发）
 *              r:<i>   当前料号回报（变化时发）
 *              f:<n>   故障码 0=正常 1=称重异常 2=主控失联 3=欠差 4=超差
 *              e:<0/1> 急停状态 1=已锁存 0=已复位（变化时发）
 *              t:<±g>  皮重（整数克，变化≥1g 且≥1s 节流；去皮/上电/恢复时必发）
 *              d:<±0.1g> 零点漂移（每观察窗口结束、变化≥0.2g 且≥500ms 节流）
 *              y:1     换料就绪握手（v2.2）：本料 complete 且秤面稳定
 *                      （净重波动 ≤1g 持续约 1s）后发送；每 1s 重发直至
 *                      收到新料 n: 或 30s 超时。F4 按状态沿消费第一条，
 *                      10s 内未收到则回退旧按重量派发
 */

#ifndef UI_APP_H
#define UI_APP_H

#include <stdint.h>

#define APP_MATERIAL_COUNT   3U
#define APP_TARGET_MIN_G     1
#define APP_TARGET_MAX_G     9999
#define APP_LINK_TIMEOUT_MS  2000U

/* f: 故障码（协议 v2） */
#define APP_FAULT_NONE        0U
#define APP_FAULT_WEIGHT      1U
#define APP_FAULT_MASTER_LOST 2U
#define APP_FAULT_UNDER       3U   /* 欠差锁定（负偏差超限，F1 停机等待补料） */
#define APP_FAULT_OVER        4U   /* 超差锁定（正偏差超限） */

/* p: 参数帧号（v2.1，F1 Flash 掉电保持） */
#define APP_P_SWITCH   1U
#define APP_P_ZT_IDLE  2U
#define APP_P_ZT_WIN   3U

typedef struct
{
    /* 当前料目标（= targets[cur_material]，兼容旧字段） */
    int32_t target_g;
    /* 当前料实际重量（w: 帧，本料从 0 累计） */
    int32_t actual_g;
    uint8_t has_weight;      /* 收到过 w: 帧 */
    uint8_t cmd_running;     /* 本地已请求启动（自动换料序列进行中） */
    uint8_t f1_running;      /* k: 回报 */
    uint8_t f1_material;     /* r: 回报，1~3 */
    uint8_t fault_code;      /* f: 回报 */
    uint8_t estop_latched;   /* e: 回报，1=已触发锁存 */
    uint8_t estop_req;       /* 本地已发 e:1（F1 回报前的显示依据） */
    uint8_t cur_material;    /* 当前料号 0~2 */
    uint8_t all_done;        /* 三料全部完成 */
    int32_t targets[APP_MATERIAL_COUNT];    /* 各料目标 g */
    int32_t material_g[APP_MATERIAL_COUNT]; /* 各料累计快照 g */
    /* 预留显示字段（F1 协议暂无回报帧，恒为 0，待 F1 增加上报后接入） */
    int8_t  est_g[APP_MATERIAL_COUNT];      /* 落差补偿学习值（F1 自学习, ±5g） */
    int32_t tare_g;          /* 当前皮重（Screen5 显示） */
    int32_t drift_g;         /* 零点漂移（Screen5 显示） */
    uint32_t last_rx_tick;
    uint32_t rx_frames;
    uint32_t rx_errors;
    uint32_t tx_errors;
} app_state_t;

/* p: 参数块（v2.1，与 F1 par 结构对应，默认值一致） */
typedef struct
{
    uint8_t  switch_pct;     /* p:1 快慢切换点 %（50~95，默认 85） */
    uint16_t zt_idle_s;      /* p:2 零点追踪空闲门槛 s（1~999，默认 10） */
    uint16_t zt_window_s;    /* p:3 零点追踪观察窗口 s（1~60，默认 5） */
    uint16_t pos_tol[APP_MATERIAL_COUNT]; /* p:4~6 每料正允差 g（0~999，默认 2） */
    uint16_t neg_tol[APP_MATERIAL_COUNT]; /* p:7~9 每料负允差 g（0~999，默认 2） */
} app_params_t;

/* 料名（font20 字库内：玉米 / 豆粕 / 预混料） */
extern const char *const app_material_names[APP_MATERIAL_COUNT];

/* 在调度器启动前调用（MX_FREERTOS_Init） */
void App_Init(void);
/* connetF1Task 周期调用：心跳、RX 解析、命令队列、自动换料状态机、参数补发 */
void App_Process(void);
void App_GetState(app_state_t *out);
/* 有任一有效帧且距上一帧 < APP_LINK_TIMEOUT_MS 视为链路正常 */
uint8_t App_LinkUp(const app_state_t *state);

void App_GetParams(app_params_t *out);
/* 设置 p: 参数（pid=1~9），合法值写本地并标记待下发 */
uint8_t App_SetParam(uint8_t pid, int32_t value);
/* 参数同步：链路通则立即发 p:1~9，链路不通则标记待发（恢复后自动补发） */
uint8_t App_RequestParamsSync(void);

/* 设置某料目标（1~9999），只写本地，启动时随 n: 一起下发 */
uint8_t App_SetTarget(uint8_t idx, int32_t grams);
/* 启动整批：n:1 -> w:t1 -> o:1；v2.2 起料间切换由 F1 的 y:1 握手触发
 * （旧固件 10s 超时回退按重量派发），换料后等净重稳定再 o:1 */
uint8_t App_RequestStart(void);
/* 停止当前料（o:0），可再按开始续跑 */
uint8_t App_RequestStop(void);
/* 急停：发送 e:1，本地立即停序列 */
uint8_t App_RequestEstop(void);

#endif /* UI_APP_H */
