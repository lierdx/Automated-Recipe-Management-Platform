// Generated from F4_LCD_UI_SS.spj (SquareLine Studio 1.5.4, LVGL 8.3.11).

#ifndef UI_SCREEN3_H
#define UI_SCREEN3_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"
#include <stdint.h>

extern lv_obj_t * ui_Screen3;

extern lv_obj_t * ui_Screen3;
extern lv_obj_t * ui_s3_header;
extern lv_obj_t * ui_s3_title;
extern lv_obj_t * ui_s3_hint;
extern lv_obj_t * ui_s3_error;
extern lv_obj_t * ui_s3_input;
extern lv_obj_t * ui_s3_btn_cancel;
extern lv_obj_t * ui_s3_btn_cancel_label;
extern lv_obj_t * ui_s3_keyboard;
extern lv_obj_t * ui_estop_btn3;
extern lv_obj_t * ui_estop_btn3_label;
extern lv_obj_t * ui_s3_btn_set;
extern lv_obj_t * ui_s3_btn_set_label;

void ui_Screen3_screen_init(void);

void ui_Screen3_open(uint8_t idx);
void ui_Screen3_open_param(uint8_t pid);
void ui_Screen3_set_src(uint8_t scr);
uint8_t ui_Screen3_get_src(void);
uint8_t ui_Screen3_confirm(void);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /* UI_SCREEN3_H */
