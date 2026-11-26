/**
 * @file ui_app.h
 * @brief Safe bridge between the UART/USART3 task and the LVGL UI task.
 *
 * Threading contract:
 *  - HAL_UART_RxCpltCallback() only moves one byte into a ring buffer.
 *  - App_Process() runs in the communication task, parses frames and sends
 *    commands. It never touches LVGL.
 *  - App_Request*() is called from LVGL event callbacks (UI task). Requests
 *    are queued and actually transmitted by App_Process().
 *  - ui_Screen1_refresh() runs in the UI task and is the only place that
 *    reads the state and updates widgets.
 *
 * Protocol (unchanged, both ends must stay compatible):
 *   F4 -> F1 : 6-byte fixed frame "w:<grams>" / "o:1" / "o:0", NUL padded
 *   F1 -> F4 : "w:<grams>" every 100 ms
 * Target/actual unit is grams (F1 stores 0.01 g internally).
 */

#ifndef UI_APP_H
#define UI_APP_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define APP_TARGET_MIN_G   1
#define APP_TARGET_MAX_G   9999

/* No valid weight frame for this long => device considered offline. */
#define APP_LINK_TIMEOUT_MS 2000U

typedef struct
{
    int32_t  target_g;       /* last target successfully transmitted       */
    int32_t  actual_g;       /* last weight received from F1               */
    uint8_t  has_weight;     /* at least one valid weight frame received   */
    uint8_t  cmd_running;    /* last start/stop command successfully sent  */
    uint32_t last_rx_tick;   /* HAL tick of the last valid weight frame    */
    uint32_t rx_frames;      /* valid frames counter                       */
    uint32_t rx_errors;      /* malformed / out-of-range frames            */
    uint32_t tx_errors;      /* failed UART transmissions                  */
} app_state_t;

/* Create queues/mutex and start the 1-byte UART receive interrupt.
 * Must be called after MX_USART3_UART_Init() and osKernelInitialize(). */
void App_Init(void);

/* Poll the RX ring and command queue. Call from the communication task. */
void App_Process(void);

/* Thread-safe snapshot for the UI task. */
void App_GetState(app_state_t *out);

/* True when a weight frame arrived within APP_LINK_TIMEOUT_MS. */
uint8_t App_LinkUp(const app_state_t *state);

/* Queue requests for the communication task. Return 0 when the queue is full
 * or the value is out of range; no frame is sent in that case. */
uint8_t App_RequestTarget(int32_t grams);
uint8_t App_RequestStart(void);
uint8_t App_RequestStop(void);

#ifdef __cplusplus
}
#endif

#endif /* UI_APP_H */
