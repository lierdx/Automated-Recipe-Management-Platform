// Event handlers shared by the hand-maintained screens.
// The original file was SquareLine generated; it no longer performs direct
// GPIO/LVGL work. Requests are queued for the communication task.

#ifndef _UI_EVENTS_H
#define _UI_EVENTS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

void ui_event_open_target(lv_event_t * e);
void ui_event_start(lv_event_t * e);
void ui_event_stop(lv_event_t * e);
void ui_event_target_ok(lv_event_t * e);
void ui_event_target_cancel(lv_event_t * e);
void ui_event_keyboard(lv_event_t * e);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /* _UI_EVENTS_H */
