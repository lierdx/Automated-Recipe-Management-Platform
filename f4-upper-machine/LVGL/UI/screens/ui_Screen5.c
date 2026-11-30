// Generated from F4_LCD_UI_SS.spj (SquareLine Studio 1.5.4, LVGL 8.3.11).
// Geometry/styles come from the user-adjusted SquareLine project; the runtime
// sections at the bottom are hand-maintained. Do NOT edit positions here.

#include "../ui.h"
#include "../ui_app.h"

#include <stdio.h>
#include <string.h>

lv_obj_t * ui_Screen5 = NULL;

lv_obj_t * ui_s5_header = NULL;
lv_obj_t * ui_s5_title = NULL;
lv_obj_t * ui_s5_hint = NULL;
lv_obj_t * ui_s5_row1 = NULL;
lv_obj_t * ui_s5_row1_name = NULL;
lv_obj_t * ui_s5_row1_value = NULL;
lv_obj_t * ui_s5_row2 = NULL;
lv_obj_t * ui_s5_row2_name = NULL;
lv_obj_t * ui_s5_row2_value = NULL;
lv_obj_t * ui_s5_row3 = NULL;
lv_obj_t * ui_s5_row3_name = NULL;
lv_obj_t * ui_s5_row3_value = NULL;
lv_obj_t * ui_s5_row4 = NULL;
lv_obj_t * ui_s5_row4_name = NULL;
lv_obj_t * ui_s5_row4_value = NULL;
lv_obj_t * ui_s5_btn_save = NULL;
lv_obj_t * ui_s5_btn_save_label = NULL;
lv_obj_t * ui_s5_btn_cancel = NULL;
lv_obj_t * ui_s5_btn_cancel_label = NULL;
lv_obj_t * ui_estop_btn5 = NULL;
lv_obj_t * ui_estop_btn5_label = NULL;

void ui_Screen5_screen_init(void)
{
    ui_Screen5 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_Screen5, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_Screen5, lv_color_hex(0x0F1A2B), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_Screen5, LV_OPA_COVER, LV_PART_MAIN);
    ui_s5_header = lv_obj_create(ui_Screen5);
    lv_obj_set_pos(ui_s5_header, 5, 1);
    lv_obj_set_size(ui_s5_header, 310, 28);
    lv_obj_set_style_bg_color(ui_s5_header, lv_color_hex(0x16233A), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s5_header, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_header, LV_OBJ_FLAG_SCROLLABLE);
    ui_s5_title = lv_label_create(ui_s5_header);
    lv_obj_set_pos(ui_s5_title, -11, -11);
    lv_obj_set_size(ui_s5_title, 110, 26);
    lv_label_set_text(ui_s5_title, "零点设置");
    lv_obj_set_style_text_color(ui_s5_title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s5_title, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s5_title, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_title, LV_OBJ_FLAG_CLICKABLE);
    ui_s5_hint = lv_label_create(ui_Screen5);
    lv_obj_set_pos(ui_s5_hint, 8, 160);
    lv_obj_set_size(ui_s5_hint, 200, 18);
    lv_label_set_text(ui_s5_hint, "待机追踪");
    lv_obj_set_style_text_color(ui_s5_hint, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s5_hint, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s5_hint, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_hint, LV_OBJ_FLAG_CLICKABLE);
    ui_s5_row1 = lv_obj_create(ui_Screen5);
    lv_obj_set_pos(ui_s5_row1, 5, 32);
    lv_obj_set_size(ui_s5_row1, 310, 28);
    lv_obj_set_style_radius(ui_s5_row1, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_s5_row1, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s5_row1, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_row1, LV_OBJ_FLAG_SCROLLABLE);
    ui_s5_row1_name = lv_label_create(ui_s5_row1);
    lv_obj_set_pos(ui_s5_row1_name, -11, -11);
    lv_obj_set_size(ui_s5_row1_name, 150, 26);
    lv_label_set_text(ui_s5_row1_name, "空闲门槛");
    lv_obj_set_style_text_color(ui_s5_row1_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s5_row1_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s5_row1_name, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_row1_name, LV_OBJ_FLAG_CLICKABLE);
    ui_s5_row1_value = lv_label_create(ui_s5_row1);
    lv_obj_set_pos(ui_s5_row1_value, 150, -11);
    lv_obj_set_size(ui_s5_row1_value, 64, 26);
    lv_label_set_text(ui_s5_row1_value, "10 秒");
    lv_obj_set_style_text_color(ui_s5_row1_value, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s5_row1_value, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s5_row1_value, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_row1_value, LV_OBJ_FLAG_CLICKABLE);
    ui_s5_row2 = lv_obj_create(ui_Screen5);
    lv_obj_set_pos(ui_s5_row2, 5, 64);
    lv_obj_set_size(ui_s5_row2, 310, 28);
    lv_obj_set_style_radius(ui_s5_row2, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_s5_row2, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s5_row2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_row2, LV_OBJ_FLAG_SCROLLABLE);
    ui_s5_row2_name = lv_label_create(ui_s5_row2);
    lv_obj_set_pos(ui_s5_row2_name, -11, -11);
    lv_obj_set_size(ui_s5_row2_name, 150, 26);
    lv_label_set_text(ui_s5_row2_name, "观察窗口");
    lv_obj_set_style_text_color(ui_s5_row2_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s5_row2_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s5_row2_name, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_row2_name, LV_OBJ_FLAG_CLICKABLE);
    ui_s5_row2_value = lv_label_create(ui_s5_row2);
    lv_obj_set_pos(ui_s5_row2_value, 150, -11);
    lv_obj_set_size(ui_s5_row2_value, 64, 26);
    lv_label_set_text(ui_s5_row2_value, "5 秒");
    lv_obj_set_style_text_color(ui_s5_row2_value, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s5_row2_value, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s5_row2_value, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_row2_value, LV_OBJ_FLAG_CLICKABLE);
    ui_s5_row3 = lv_obj_create(ui_Screen5);
    lv_obj_set_pos(ui_s5_row3, 5, 96);
    lv_obj_set_size(ui_s5_row3, 310, 28);
    lv_obj_set_style_radius(ui_s5_row3, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_s5_row3, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s5_row3, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_row3, LV_OBJ_FLAG_SCROLLABLE);
    ui_s5_row3_name = lv_label_create(ui_s5_row3);
    lv_obj_set_pos(ui_s5_row3_name, -11, -11);
    lv_obj_set_size(ui_s5_row3_name, 150, 26);
    lv_label_set_text(ui_s5_row3_name, "皮重");
    lv_obj_set_style_text_color(ui_s5_row3_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s5_row3_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s5_row3_name, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_row3_name, LV_OBJ_FLAG_CLICKABLE);
    ui_s5_row3_value = lv_label_create(ui_s5_row3);
    lv_obj_set_pos(ui_s5_row3_value, 150, -11);
    lv_obj_set_size(ui_s5_row3_value, 64, 26);
    lv_label_set_text(ui_s5_row3_value, "0 g");
    lv_obj_set_style_text_color(ui_s5_row3_value, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s5_row3_value, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s5_row3_value, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_row3_value, LV_OBJ_FLAG_CLICKABLE);
    ui_s5_row4 = lv_obj_create(ui_Screen5);
    lv_obj_set_pos(ui_s5_row4, 5, 128);
    lv_obj_set_size(ui_s5_row4, 310, 28);
    lv_obj_set_style_radius(ui_s5_row4, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_s5_row4, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s5_row4, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_row4, LV_OBJ_FLAG_SCROLLABLE);
    ui_s5_row4_name = lv_label_create(ui_s5_row4);
    lv_obj_set_pos(ui_s5_row4_name, -11, -11);
    lv_obj_set_size(ui_s5_row4_name, 150, 26);
    lv_label_set_text(ui_s5_row4_name, "漂移");
    lv_obj_set_style_text_color(ui_s5_row4_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s5_row4_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s5_row4_name, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_row4_name, LV_OBJ_FLAG_CLICKABLE);
    ui_s5_row4_value = lv_label_create(ui_s5_row4);
    lv_obj_set_pos(ui_s5_row4_value, 150, -11);
    lv_obj_set_size(ui_s5_row4_value, 64, 26);
    lv_label_set_text(ui_s5_row4_value, "0 g");
    lv_obj_set_style_text_color(ui_s5_row4_value, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s5_row4_value, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s5_row4_value, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_row4_value, LV_OBJ_FLAG_CLICKABLE);
    ui_s5_btn_save = lv_btn_create(ui_Screen5);
    lv_obj_set_pos(ui_s5_btn_save, 5, 196);
    lv_obj_set_size(ui_s5_btn_save, 150, 38);
    lv_obj_set_style_bg_color(ui_s5_btn_save, lv_color_hex(0x1E8E4D), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s5_btn_save, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_btn_save, LV_OBJ_FLAG_SCROLLABLE);
    ui_s5_btn_save_label = lv_label_create(ui_s5_btn_save);
    lv_obj_set_pos(ui_s5_btn_save_label, -13, 1);
    lv_obj_set_size(ui_s5_btn_save_label, 150, 28);
    lv_label_set_text(ui_s5_btn_save_label, "保存并返回");
    lv_obj_set_style_text_color(ui_s5_btn_save_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s5_btn_save_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s5_btn_save_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_btn_save_label, LV_OBJ_FLAG_CLICKABLE);
    ui_s5_btn_cancel = lv_btn_create(ui_Screen5);
    lv_obj_set_pos(ui_s5_btn_cancel, 165, 196);
    lv_obj_set_size(ui_s5_btn_cancel, 70, 38);
    lv_obj_set_style_bg_color(ui_s5_btn_cancel, lv_color_hex(0x374151), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s5_btn_cancel, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_btn_cancel, LV_OBJ_FLAG_SCROLLABLE);
    ui_s5_btn_cancel_label = lv_label_create(ui_s5_btn_cancel);
    lv_obj_set_pos(ui_s5_btn_cancel_label, -16, 1);
    lv_obj_set_size(ui_s5_btn_cancel_label, 76, 43);
    lv_label_set_text(ui_s5_btn_cancel_label, "返回");
    lv_obj_set_style_text_color(ui_s5_btn_cancel_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s5_btn_cancel_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s5_btn_cancel_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s5_btn_cancel_label, LV_OBJ_FLAG_CLICKABLE);
    ui_estop_btn5 = lv_btn_create(ui_Screen5);
    lv_obj_set_pos(ui_estop_btn5, 245, 196);
    lv_obj_set_size(ui_estop_btn5, 70, 38);
    lv_obj_set_style_bg_color(ui_estop_btn5, lv_color_hex(0xC62828), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_estop_btn5, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_estop_btn5, LV_OBJ_FLAG_SCROLLABLE);
    ui_estop_btn5_label = lv_label_create(ui_estop_btn5);
    lv_obj_set_pos(ui_estop_btn5_label, -16, 1);
    lv_obj_set_size(ui_estop_btn5_label, 76, 43);
    lv_label_set_text(ui_estop_btn5_label, "急停");
    lv_obj_set_style_text_color(ui_estop_btn5_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_estop_btn5_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_estop_btn5_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_estop_btn5_label, LV_OBJ_FLAG_CLICKABLE);

    lv_obj_add_flag(ui_s5_row1, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_s5_row2, LV_OBJ_FLAG_CLICKABLE);

}


/* ---------------- hand-maintained runtime section ----------------
 * 零点设置页刷新（LVGL 任务上下文）。
 * 皮重/漂移两行只读：F1 协议暂无对应回报帧，先显示 app 侧预留值，
 * 待 F1 增加上报后接入。 */

static void s5_set_text_if_changed(lv_obj_t *label, const char *txt)
{
    const char *old;

    if (label == NULL) return;
    old = lv_label_get_text(label);
    if ((old == NULL) || (strcmp(old, txt) != 0))
    {
        lv_label_set_text(label, txt);
    }
}

void ui_Screen5_refresh(void)
{
    app_params_t par;
    app_state_t st;
    char buf[24];

    App_GetParams(&par);
    App_GetState(&st);

    snprintf(buf, sizeof(buf), "%u 秒", (unsigned)par.zt_idle_s);
    s5_set_text_if_changed(ui_s5_row1_value, buf);
    snprintf(buf, sizeof(buf), "%u 秒", (unsigned)par.zt_window_s);
    s5_set_text_if_changed(ui_s5_row2_value, buf);

    snprintf(buf, sizeof(buf), "%ld g", (long)st.tare_g);
    s5_set_text_if_changed(ui_s5_row3_value, buf);

    /* 漂移以 0.1g 为单位（d: 帧），显示 x.x g，可带负号 */
    {
        int32_t d10 = st.drift_g;
        int32_t a = (d10 < 0) ? -d10 : d10;
        snprintf(buf, sizeof(buf), "%s%ld.%ld g", (d10 < 0) ? "-" : "",
                 (long)(a / 10), (long)(a % 10));
    }
    s5_set_text_if_changed(ui_s5_row4_value, buf);
}

