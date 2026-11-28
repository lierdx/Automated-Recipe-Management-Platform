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
    APP_CMD_ESTOP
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

/* 自动换料序列进行中（App_Process 私有，UI 通过 cmd_running 观察） */
static uint8_t s_feeding;

/* ---- UART receive side -------------------------------------------------- */
static uint8_t           s_rx_byte;
static volatile uint8_t  s_rx_ring[APP_RX_RING_SIZE];
static volatile uint16_t s_rx_head;
static volatile uint16_t s_rx_tail;

/* ---- frame parser (only touched by App_Process) -------------------------
 * 接受前缀：w(重量) k(运行) r(料号) f(故障) e(急停状态)，其余字节用于重同步 */
static char    s_frame_type;
static uint8_t s_frame_have_colon;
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

        state_lock();
        switch (s_frame_type)
        {
            case 'w':                       /* 当前料实际重量 */
                if ((value >= 0) && (value <= APP_TARGET_MAX_G))
                {
                    s_state.actual_g = value;
                    s_state.material_g[s_state.cur_material] = value;
                    s_state.has_weight = 1U;
                    s_state.last_rx_tick = HAL_GetTick();
                    s_state.rx_frames++;
                }
                else
                {
                    s_state.rx_errors++;
                }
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
        if ((c == 'w') || (c == 'k') || (c == 'r') || (c == 'f') || (c == 'e'))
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

static void handle_command(const app_cmd_t *cmd)
{
    uint8_t ok = 1U;
    uint8_t i;

    switch (cmd->type)
    {
        case APP_CMD_START:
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
                     * 看起来像没有重新开始。 */
                    state_lock();
                    for (i = 0U; i < APP_MATERIAL_COUNT; i++)
                    {
                        s_state.material_g[i] = 0;
                    }
                    state_unlock();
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

    /* 自动换料：当前料达到目标 -> o:0 -> 下一料 n:/w:/o:1；三料完成停机 */
    if (s_feeding != 0U)
    {
        uint8_t cur;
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
            (void)tx_frame("o:0");

            if ((cur + 1U) < APP_MATERIAL_COUNT)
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
