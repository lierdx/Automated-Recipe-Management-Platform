// Event handlers for the SLS-exported UI (project F4_LCD_UI_SS).
// Runs in the LVGL task (RefreshScreenTask) only. It never blocks on UART:
// commands are queued for the communication task by ui_app.c.

#ifndef _UI_EVENTS_H
#define _UI_EVENTS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

/* Screen1：开始 / 停止 / 急停（急停三屏各一个按钮） */
void event_start_clicked(lv_event_t * e);
void event_stop_clicked(lv_event_t * e);
void event_estop(lv_event_t * e);
void event_estop_s2(lv_event_t * e);
void event_estop_s3(lv_event_t * e);

/* Screen2：行点击选料（补充功能，.spj 未含行事件）；保存并返回 */
void event_row1_clicked(lv_event_t * e);
void event_row2_clicked(lv_event_t * e);
void event_row3_clicked(lv_event_t * e);
void event_save_targets(lv_event_t * e);

/* Screen3：确认按钮（返回 1 = 校验通过且已写入目标）与键盘 READY */
uint8_t event_confirm_target(lv_event_t * e);
uint8_t event_kb_ready(lv_event_t * e);

/* Screen4 配料参数：行点击 → Screen3 编辑对应 p: 参数 */
void event_s4row1_clicked(lv_event_t * e);
void event_s4row2_clicked(lv_event_t * e);
void event_s4row3_clicked(lv_event_t * e);
void event_s4row4_clicked(lv_event_t * e);

/* Screen5 零点设置：行点击 → Screen3 编辑对应 p: 参数 */
void event_s5row1_clicked(lv_event_t * e);
void event_s5row2_clicked(lv_event_t * e);

/* Screen4/5 保存并返回：链路通立即下发 p:1~9，否则标记待发 */
void event_save_params(lv_event_t * e);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /* _UI_EVENTS_H */
