// Generated from F4_LCD_UI_SS.spj (SquareLine Studio 1.5.4, LVGL 8.3.11).
// Geometry/styles come from the user-adjusted SquareLine project; the runtime
// sections at the bottom are hand-maintained. Do NOT edit positions here.

#include "../ui.h"
#include "../ui_app.h"

#include <stdio.h>
#include <string.h>

lv_obj_t * ui_Screen3 = NULL;

lv_obj_t * ui_s3_header = NULL;
lv_obj_t * ui_s3_title = NULL;
lv_obj_t * ui_s3_hint = NULL;
lv_obj_t * ui_s3_error = NULL;
lv_obj_t * ui_s3_input = NULL;
lv_obj_t * ui_s3_btn_cancel = NULL;
lv_obj_t * ui_s3_btn_cancel_label = NULL;
lv_obj_t * ui_s3_btn_ok = NULL;
lv_obj_t * ui_s3_btn_ok_label = NULL;
lv_obj_t * ui_s3_keyboard = NULL;
lv_obj_t * ui_estop_btn3 = NULL;
lv_obj_t * ui_estop_btn3_label = NULL;

void ui_Screen3_screen_init(void)
{
    ui_Screen3 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_Screen3, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_Screen3, lv_color_hex(0x0F1A2B), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_Screen3, LV_OPA_COVER, LV_PART_MAIN);
    ui_s3_header = lv_obj_create(ui_Screen3);
    lv_obj_set_pos(ui_s3_header, 5, 1);
    lv_obj_set_size(ui_s3_header, 310, 28);
    lv_obj_set_style_bg_color(ui_s3_header, lv_color_hex(0x16233A), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s3_header, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s3_header, LV_OBJ_FLAG_SCROLLABLE);
    ui_s3_title = lv_label_create(ui_s3_header);
    lv_obj_set_pos(ui_s3_title, -2, -10);
    lv_obj_set_size(ui_s3_title, 140, 26);
    lv_label_set_text(ui_s3_title, "料2 豆粕");
    lv_obj_set_style_text_color(ui_s3_title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s3_title, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s3_title, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s3_title, LV_OBJ_FLAG_CLICKABLE);
    ui_s3_hint = lv_label_create(ui_Screen3);
    lv_obj_set_pos(ui_s3_hint, 8, 74);
    lv_obj_set_size(ui_s3_hint, 120, 18);
    lv_label_set_text(ui_s3_hint, "范围 1-9999 g");
    lv_obj_set_style_text_color(ui_s3_hint, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s3_hint, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s3_hint, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s3_hint, LV_OBJ_FLAG_CLICKABLE);
    ui_s3_error = lv_label_create(ui_Screen3);
    lv_obj_set_pos(ui_s3_error, 216, 75);
    lv_obj_set_size(ui_s3_error, 90, 18);
    lv_label_set_text(ui_s3_error, "超出范围");
    lv_obj_set_style_text_color(ui_s3_error, lv_color_hex(0xEF4444), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s3_error, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s3_error, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s3_error, LV_OBJ_FLAG_CLICKABLE);
    ui_s3_input = lv_textarea_create(ui_Screen3);
    lv_obj_set_pos(ui_s3_input, 5, 30);
    lv_obj_set_size(ui_s3_input, 310, 20);
    lv_textarea_set_one_line(ui_s3_input, true);
    lv_textarea_set_accepted_chars(ui_s3_input, "0123456789");
    lv_textarea_set_max_length(ui_s3_input, 8);
    lv_obj_set_style_text_color(ui_s3_input, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s3_input, &ui_font_font20, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_s3_input, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s3_input, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_text_color(ui_s3_input, lv_color_hex(0x8FA3BF), LV_PART_TEXTAREA_PLACEHOLDER);
    lv_obj_set_style_text_font(ui_s3_input, &ui_font_font14, LV_PART_TEXTAREA_PLACEHOLDER);
    ui_s3_btn_cancel = lv_btn_create(ui_Screen3);
    lv_obj_set_pos(ui_s3_btn_cancel, 245, 96);
    lv_obj_set_size(ui_s3_btn_cancel, 70, 38);
    lv_obj_set_style_bg_color(ui_s3_btn_cancel, lv_color_hex(0x374151), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s3_btn_cancel, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s3_btn_cancel, LV_OBJ_FLAG_SCROLLABLE);
    ui_s3_btn_cancel_label = lv_label_create(ui_s3_btn_cancel);
    lv_obj_set_pos(ui_s3_btn_cancel_label, -16, 1);
    lv_obj_set_size(ui_s3_btn_cancel_label, 76, 43);
    lv_label_set_text(ui_s3_btn_cancel_label, "取消");
    lv_obj_set_style_text_color(ui_s3_btn_cancel_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s3_btn_cancel_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s3_btn_cancel_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s3_btn_cancel_label, LV_OBJ_FLAG_CLICKABLE);
    ui_s3_btn_ok = lv_btn_create(ui_Screen3);
    lv_obj_set_pos(ui_s3_btn_ok, 245, 147);
    lv_obj_set_size(ui_s3_btn_ok, 70, 38);
    lv_obj_set_style_bg_color(ui_s3_btn_ok, lv_color_hex(0x1E8E4D), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s3_btn_ok, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s3_btn_ok, LV_OBJ_FLAG_SCROLLABLE);
    ui_s3_btn_ok_label = lv_label_create(ui_s3_btn_ok);
    lv_obj_set_pos(ui_s3_btn_ok_label, -16, 1);
    lv_obj_set_size(ui_s3_btn_ok_label, 76, 43);
    lv_label_set_text(ui_s3_btn_ok_label, "确认");
    lv_obj_set_style_text_color(ui_s3_btn_ok_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s3_btn_ok_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s3_btn_ok_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s3_btn_ok_label, LV_OBJ_FLAG_CLICKABLE);
    ui_s3_keyboard = lv_keyboard_create(ui_Screen3);
    lv_obj_set_pos(ui_s3_keyboard, -39, -1);
    lv_obj_set_size(ui_s3_keyboard, 241, 150);
    lv_keyboard_set_mode(ui_s3_keyboard, LV_KEYBOARD_MODE_NUMBER);
    lv_keyboard_set_textarea(ui_s3_keyboard, ui_s3_input);
    lv_obj_set_style_bg_color(ui_s3_keyboard, lv_color_hex(0x16233A), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s3_keyboard, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_s3_keyboard, lv_color_hex(0x26354D), LV_PART_ITEMS);
    lv_obj_set_style_bg_opa(ui_s3_keyboard, LV_OPA_COVER, LV_PART_ITEMS);
    lv_obj_set_style_text_color(ui_s3_keyboard, lv_color_hex(0xFFFFFF), LV_PART_ITEMS);
    lv_obj_clear_flag(ui_s3_keyboard, LV_OBJ_FLAG_SCROLLABLE);
    ui_estop_btn3 = lv_btn_create(ui_Screen3);
    lv_obj_set_pos(ui_estop_btn3, 245, 196);
    lv_obj_set_size(ui_estop_btn3, 70, 38);
    lv_obj_set_style_bg_color(ui_estop_btn3, lv_color_hex(0xC62828), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_estop_btn3, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_estop_btn3, LV_OBJ_FLAG_SCROLLABLE);
    ui_estop_btn3_label = lv_label_create(ui_estop_btn3);
    lv_obj_set_pos(ui_estop_btn3_label, -16, 1);
    lv_obj_set_size(ui_estop_btn3_label, 76, 43);
    lv_label_set_text(ui_estop_btn3_label, "急停");
    lv_obj_set_style_text_color(ui_estop_btn3_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_estop_btn3_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_estop_btn3_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_estop_btn3_label, LV_OBJ_FLAG_CLICKABLE);

    /* 初始隐藏键盘与错误提示（输入框 PRESSED 时显示键盘） */
    lv_obj_add_flag(ui_s3_keyboard, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(ui_s3_error, LV_OBJ_FLAG_HIDDEN);

}


/* ---------------- hand-maintained runtime section ----------------
 * 料号选择与目标值确认。ui_Screen3_open() / ui_Screen3_confirm()
 * 只允许在 LVGL 任务上下文调用。 */

static uint8_t s_selected = 0;

void ui_Screen3_open(uint8_t idx)
{
    char buf[24];

    if (idx >= APP_MATERIAL_COUNT) idx = 0;
    s_selected = idx;

    snprintf(buf, sizeof(buf), "料%d %s", (int)(idx + 1), app_material_names[idx]);
    lv_label_set_text(ui_s3_title, buf);
    lv_textarea_set_text(ui_s3_input, "");
    lv_obj_add_flag(ui_s3_error, LV_OBJ_FLAG_HIDDEN);
}

/* 校验 1~9999 且无前导 0；有效则写入 app 目标并返回 1，无效则显示错误返回 0 */
uint8_t ui_Screen3_confirm(void)
{
    const char *txt;
    const char *p;
    int32_t value = 0;
    uint8_t ok = 0;

    txt = lv_textarea_get_text(ui_s3_input);
    if ((txt != NULL) && (txt[0] >= '1') && (txt[0] <= '9'))
    {
        ok = 1U;
        for (p = txt; *p != '\0'; p++)
        {
            if ((*p < '0') || (*p > '9')) { ok = 0U; break; }
            value = (value * 10) + (int32_t)(*p - '0');
        }
        if ((value < APP_TARGET_MIN_G) || (value > APP_TARGET_MAX_G)) ok = 0U;
    }

    if (ok != 0U)
    {
        (void)App_SetTarget(s_selected, value);
        lv_obj_add_flag(ui_s3_error, LV_OBJ_FLAG_HIDDEN);
    }
    else
    {
        lv_label_set_text(ui_s3_error, "超出范围");
        lv_obj_clear_flag(ui_s3_error, LV_OBJ_FLAG_HIDDEN);
    }
    return ok;
}

