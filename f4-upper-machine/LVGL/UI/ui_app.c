/**
 * @file ui_app.c
 * @brief UART framing, command queue and shared state (no LVGL calls here).
 */

#include "ui_app.h"

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "usart.h"
#include "stm32f4xx_hal.h"

#include <stdio.h>
#include <string.h>

#define APP_RX_RING_SIZE   64U
#define APP_CMD_QUEUE_LEN  4U
#define APP_TX_FRAME_LEN   6U
#define APP_TX_TIMEOUT_MS  50U
#define APP_MAX_DIGITS     4U

typedef enum
{
    APP_CMD_SET_TARGET = 1,
    APP_CMD_START,
    APP_CMD_STOP
} app_cmd_type_t;

typedef struct
{
    uint8_t type;
    int32_t value;
} app_cmd_t;

static osMessageQueueId_t s_cmd_queue = NULL;
static osMutexId_t        s_state_lock = NULL;
static app_state_t        s_state;

/* ---- UART receive side -------------------------------------------------- */
static uint8_t           s_rx_byte;
static volatile uint8_t  s_rx_ring[APP_RX_RING_SIZE];
static volatile uint16_t s_rx_head;
static volatile uint16_t s_rx_tail;

/* ---- frame parser (only touched by App_Process) ------------------------- */
static uint8_t s_frame_have_w;
static uint8_t s_frame_have_colon;
static uint8_t s_digit_count;
static char    s_digits[APP_MAX_DIGITS + 1U];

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

    /* Original protocol frames are 6 bytes, NUL padded. F1 appends its own
     * terminator, so a 6-digit "w:9999" (no NUL) is also valid. */
    memset(frame, 0, sizeof(frame));
    memcpy(frame, body, len);

    st = HAL_UART_Transmit(&huart3, frame, APP_TX_FRAME_LEN, APP_TX_TIMEOUT_MS);
    return (st == HAL_OK) ? 1U : 0U;
}

static void parser_reset(void)
{
    s_frame_have_w = 0U;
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
        if (value >= 0 && value <= APP_TARGET_MAX_G)
        {
            s_state.actual_g = value;
            s_state.has_weight = 1U;
            s_state.last_rx_tick = HAL_GetTick();
            s_state.rx_frames++;
        }
        else
        {
            s_state.rx_errors++;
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
    if (s_frame_have_w == 0U)
    {
        if (c == 'w') s_frame_have_w = 1U;
        return;
    }

    if (s_frame_have_colon == 0U)
    {
        if (c == ':')
        {
            s_frame_have_colon = 1U;
        }
        else if (c != 'w')
        {
            /* Not a "w:" frame; stay ready to resynchronise on next 'w'. */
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

        /* A full 4-digit payload fills the 6-byte frame; finalise it now. */
        if (s_digit_count >= APP_MAX_DIGITS)
        {
            parser_finalize();
        }
        return;
    }

    /* NUL padding / any non-digit terminates the current frame. */
    parser_finalize();
}

static uint8_t send_target_frame(int32_t grams)
{
    char body[8];

    (void)snprintf(body, sizeof(body), "w:%ld", (long)grams);
    return tx_frame(body);
}

static void handle_command(const app_cmd_t *cmd)
{
    uint8_t ok = 0U;

    switch (cmd->type)
    {
        case APP_CMD_SET_TARGET:
            ok = send_target_frame(cmd->value);
            if (ok != 0U)
            {
                state_lock();
                s_state.target_g = cmd->value;
                state_unlock();
            }
            break;

        case APP_CMD_START:
        {
            int32_t target;
            uint8_t target_ok = 1U;

            /* Re-send the target before every start. F1 keeps maxweight in RAM
             * and falls back to its 5000 (50 g) default after a reset, so a
             * start that relied only on a previous "w:" could dispense the
             * wrong amount. The 5 ms gap lets F1's 6-byte receive-to-idle
             * handler finish and re-arm between the two frames. */
            state_lock();
            target = s_state.target_g;
            state_unlock();

            if (target >= APP_TARGET_MIN_G)
            {
                target_ok = send_target_frame(target);
                if (target_ok != 0U) osDelay(5);
            }

            if (target_ok != 0U)
            {
                ok = tx_frame("o:1");
                if (ok != 0U)
                {
                    state_lock();
                    s_state.cmd_running = 1U;
                    state_unlock();
                }
            }
            break;
        }

        case APP_CMD_STOP:
            ok = tx_frame("o:0");
            if (ok != 0U)
            {
                state_lock();
                s_state.cmd_running = 0U;
                state_unlock();
            }
            break;

        default:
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
    parser_reset();
    s_rx_head = 0U;
    s_rx_tail = 0U;

    if (s_state_lock == NULL)
    {
        s_state_lock = osMutexNew(NULL);
    }
    if (s_cmd_queue == NULL)
    {
        s_cmd_queue = osMessageQueueNew(APP_CMD_QUEUE_LEN, sizeof(app_cmd_t), NULL);
    }

    /* 1-byte interrupt keeps the ISR tiny and lets the parser resynchronise
     * if a byte is lost (the old 6-byte blocking receive could stay shifted
     * forever). Wire format is unchanged. */
    (void)HAL_UART_Receive_IT(&huart3, &s_rx_byte, 1U);
}

void App_Process(void)
{
    app_cmd_t cmd;

    while (s_rx_tail != s_rx_head)
    {
        uint16_t tail = s_rx_tail;
        uint8_t c = s_rx_ring[tail];
        s_rx_tail = (uint16_t)((tail + 1U) % APP_RX_RING_SIZE);
        parser_feed(c);
    }

    if (s_cmd_queue != NULL)
    {
        while (osMessageQueueGet(s_cmd_queue, &cmd, NULL, 0U) == osOK)
        {
            handle_command(&cmd);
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
    if ((state == NULL) || (state->has_weight == 0U)) return 0U;

    return ((uint32_t)(HAL_GetTick() - state->last_rx_tick) < APP_LINK_TIMEOUT_MS)
               ? 1U : 0U;
}

static uint8_t queue_command(uint8_t type, int32_t value)
{
    app_cmd_t cmd;

    if (s_cmd_queue == NULL) return 0U;

    cmd.type = type;
    cmd.value = value;

    return (osMessageQueuePut(s_cmd_queue, &cmd, 0U, 0U) == osOK) ? 1U : 0U;
}

uint8_t App_RequestTarget(int32_t grams)
{
    if ((grams < APP_TARGET_MIN_G) || (grams > APP_TARGET_MAX_G)) return 0U;

    return queue_command(APP_CMD_SET_TARGET, grams);
}

uint8_t App_RequestStart(void)
{
    return queue_command(APP_CMD_START, 0);
}

uint8_t App_RequestStop(void)
{
    return queue_command(APP_CMD_STOP, 0);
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
        /* Drop the byte when full; next valid frame re-synchronises. */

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
