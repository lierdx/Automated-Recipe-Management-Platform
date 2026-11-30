// Generated from F4_LCD_UI_SS.spj (SquareLine Studio 1.5.4, LVGL 8.3.11).
// Geometry/styles come from the user-adjusted SquareLine project; the runtime
// sections at the bottom are hand-maintained. Do NOT edit positions here.

#include "../ui.h"
#include "../ui_app.h"

#include <stdio.h>
#include <string.h>

lv_obj_t * ui_Screen2 = NULL;

lv_obj_t * ui_s2_header = NULL;
lv_obj_t * ui_s2_title = NULL;
lv_obj_t * ui_s2_recipe = NULL;
lv_obj_t * ui_s2_row1 = NULL;
lv_obj_t * ui_s2_row1_name = NULL;
lv_obj_t * ui_s2_row1_value = NULL;
lv_obj_t * ui_s2_row2 = NULL;
lv_obj_t * ui_s2_row2_name = NULL;
lv_obj_t * ui_s2_row2_value = NULL;
lv_obj_t * ui_s2_row3 = NULL;
lv_obj_t * ui_s2_row3_name = NULL;
lv_obj_t * ui_s2_row3_value = NULL;
lv_obj_t * ui_s2_total_label = NULL;
lv_obj_t * ui_s2_hint = NULL;
lv_obj_t * ui_s2_btn_save = NULL;
lv_obj_t * ui_s2_btn_save_label = NULL;
lv_obj_t * ui_s2_btn_cancel = NULL;
lv_obj_t * ui_s2_btn_cancel_label = NULL;
lv_obj_t * ui_estop_btn2 = NULL;
lv_obj_t * ui_estop_btn2_label = NULL;
lv_obj_t * ui_s2_btn_set1 = NULL;
lv_obj_t * ui_s2_btn_set1_label = NULL;

void ui_Screen2_screen_init(void)
{
    ui_Screen2 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_Screen2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_Screen2, lv_color_hex(0x0F1A2B), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_Screen2, LV_OPA_COVER, LV_PART_MAIN);
    ui_s2_header = lv_obj_create(ui_Screen2);
    lv_obj_set_pos(ui_s2_header, 5, 1);
    lv_obj_set_size(ui_s2_header, 265, 28);
    lv_obj_set_style_bg_color(ui_s2_header, lv_color_hex(0x16233A), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s2_header, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_header, LV_OBJ_FLAG_SCROLLABLE);
    ui_s2_title = lv_label_create(ui_s2_header);
    lv_obj_set_pos(ui_s2_title, -9, -11);
    lv_obj_set_size(ui_s2_title, 110, 26);
    lv_label_set_text(ui_s2_title, "目标设置");
    lv_obj_set_style_text_color(ui_s2_title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s2_title, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s2_title, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_title, LV_OBJ_FLAG_CLICKABLE);
    ui_s2_recipe = lv_label_create(ui_s2_header);
    lv_obj_set_pos(ui_s2_recipe, 92, -7);
    lv_obj_set_size(ui_s2_recipe, 100, 18);
    lv_label_set_text(ui_s2_recipe, "配方 P01");
    lv_obj_set_style_text_color(ui_s2_recipe, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s2_recipe, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s2_recipe, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_recipe, LV_OBJ_FLAG_CLICKABLE);
    ui_s2_row1 = lv_obj_create(ui_Screen2);
    lv_obj_set_pos(ui_s2_row1, 5, 34);
    lv_obj_set_size(ui_s2_row1, 310, 42);
    lv_obj_set_style_radius(ui_s2_row1, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_s2_row1, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s2_row1, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_row1, LV_OBJ_FLAG_SCROLLABLE);
    ui_s2_row1_name = lv_label_create(ui_s2_row1);
    lv_obj_set_pos(ui_s2_row1_name, -8, -3);
    lv_obj_set_size(ui_s2_row1_name, 140, 26);
    lv_label_set_text(ui_s2_row1_name, "料1 玉米");
    lv_obj_set_style_text_color(ui_s2_row1_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s2_row1_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s2_row1_name, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_row1_name, LV_OBJ_FLAG_CLICKABLE);
    ui_s2_row1_value = lv_label_create(ui_s2_row1);
    lv_obj_set_pos(ui_s2_row1_value, 150, -3);
    lv_obj_set_size(ui_s2_row1_value, 64, 26);
    lv_label_set_text(ui_s2_row1_value, "600 g");
    lv_obj_set_style_text_color(ui_s2_row1_value, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s2_row1_value, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s2_row1_value, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_row1_value, LV_OBJ_FLAG_CLICKABLE);
    ui_s2_row2 = lv_obj_create(ui_Screen2);
    lv_obj_set_pos(ui_s2_row2, 5, 80);
    lv_obj_set_size(ui_s2_row2, 310, 42);
    lv_obj_set_style_radius(ui_s2_row2, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_s2_row2, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s2_row2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_row2, LV_OBJ_FLAG_SCROLLABLE);
    ui_s2_row2_name = lv_label_create(ui_s2_row2);
    lv_obj_set_pos(ui_s2_row2_name, -8, -3);
    lv_obj_set_size(ui_s2_row2_name, 140, 26);
    lv_label_set_text(ui_s2_row2_name, "料2 豆粕");
    lv_obj_set_style_text_color(ui_s2_row2_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s2_row2_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s2_row2_name, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_row2_name, LV_OBJ_FLAG_CLICKABLE);
    ui_s2_row2_value = lv_label_create(ui_s2_row2);
    lv_obj_set_pos(ui_s2_row2_value, 150, -3);
    lv_obj_set_size(ui_s2_row2_value, 64, 26);
    lv_label_set_text(ui_s2_row2_value, "300 g");
    lv_obj_set_style_text_color(ui_s2_row2_value, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s2_row2_value, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s2_row2_value, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_row2_value, LV_OBJ_FLAG_CLICKABLE);
    ui_s2_row3 = lv_obj_create(ui_Screen2);
    lv_obj_set_pos(ui_s2_row3, 5, 126);
    lv_obj_set_size(ui_s2_row3, 310, 42);
    lv_obj_set_style_radius(ui_s2_row3, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_s2_row3, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s2_row3, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_row3, LV_OBJ_FLAG_SCROLLABLE);
    ui_s2_row3_name = lv_label_create(ui_s2_row3);
    lv_obj_set_pos(ui_s2_row3_name, -8, -3);
    lv_obj_set_size(ui_s2_row3_name, 140, 26);
    lv_label_set_text(ui_s2_row3_name, "料3 预混料");
    lv_obj_set_style_text_color(ui_s2_row3_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s2_row3_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s2_row3_name, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_row3_name, LV_OBJ_FLAG_CLICKABLE);
    ui_s2_row3_value = lv_label_create(ui_s2_row3);
    lv_obj_set_pos(ui_s2_row3_value, 150, -3);
    lv_obj_set_size(ui_s2_row3_value, 64, 26);
    lv_label_set_text(ui_s2_row3_value, "100 g");
    lv_obj_set_style_text_color(ui_s2_row3_value, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s2_row3_value, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s2_row3_value, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_row3_value, LV_OBJ_FLAG_CLICKABLE);
    ui_s2_total_label = lv_label_create(ui_Screen2);
    lv_obj_set_pos(ui_s2_total_label, 6, 172);
    lv_obj_set_size(ui_s2_total_label, 110, 18);
    lv_label_set_text(ui_s2_total_label, "总计 1000 g");
    lv_obj_set_style_text_color(ui_s2_total_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s2_total_label, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s2_total_label, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_total_label, LV_OBJ_FLAG_CLICKABLE);
    ui_s2_hint = lv_label_create(ui_Screen2);
    lv_obj_set_pos(ui_s2_hint, 169, 174);
    lv_obj_set_size(ui_s2_hint, 133, 18);
    lv_label_set_text(ui_s2_hint, "每料范围 1-9999 g");
    lv_obj_set_style_text_color(ui_s2_hint, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s2_hint, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s2_hint, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_hint, LV_OBJ_FLAG_CLICKABLE);
    ui_s2_btn_save = lv_btn_create(ui_Screen2);
    lv_obj_set_pos(ui_s2_btn_save, 5, 196);
    lv_obj_set_size(ui_s2_btn_save, 150, 38);
    lv_obj_set_style_bg_color(ui_s2_btn_save, lv_color_hex(0x1E8E4D), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s2_btn_save, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_btn_save, LV_OBJ_FLAG_SCROLLABLE);
    ui_s2_btn_save_label = lv_label_create(ui_s2_btn_save);
    lv_obj_set_pos(ui_s2_btn_save_label, -13, 1);
    lv_obj_set_size(ui_s2_btn_save_label, 150, 28);
    lv_label_set_text(ui_s2_btn_save_label, "保存并返回");
    lv_obj_set_style_text_color(ui_s2_btn_save_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s2_btn_save_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s2_btn_save_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_btn_save_label, LV_OBJ_FLAG_CLICKABLE);
    ui_s2_btn_cancel = lv_btn_create(ui_Screen2);
    lv_obj_set_pos(ui_s2_btn_cancel, 165, 196);
    lv_obj_set_size(ui_s2_btn_cancel, 70, 38);
    lv_obj_set_style_bg_color(ui_s2_btn_cancel, lv_color_hex(0x374151), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s2_btn_cancel, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_btn_cancel, LV_OBJ_FLAG_SCROLLABLE);
    ui_s2_btn_cancel_label = lv_label_create(ui_s2_btn_cancel);
    lv_obj_set_pos(ui_s2_btn_cancel_label, -16, 1);
    lv_obj_set_size(ui_s2_btn_cancel_label, 76, 43);
    lv_label_set_text(ui_s2_btn_cancel_label, "取消");
    lv_obj_set_style_text_color(ui_s2_btn_cancel_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s2_btn_cancel_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s2_btn_cancel_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_btn_cancel_label, LV_OBJ_FLAG_CLICKABLE);
    ui_estop_btn2 = lv_btn_create(ui_Screen2);
    lv_obj_set_pos(ui_estop_btn2, 245, 196);
    lv_obj_set_size(ui_estop_btn2, 70, 38);
    lv_obj_set_style_bg_color(ui_estop_btn2, lv_color_hex(0xC62828), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_estop_btn2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_estop_btn2, LV_OBJ_FLAG_SCROLLABLE);
    ui_estop_btn2_label = lv_label_create(ui_estop_btn2);
    lv_obj_set_pos(ui_estop_btn2_label, -16, 1);
    lv_obj_set_size(ui_estop_btn2_label, 76, 43);
    lv_label_set_text(ui_estop_btn2_label, "急停");
    lv_obj_set_style_text_color(ui_estop_btn2_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_estop_btn2_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_estop_btn2_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_estop_btn2_label, LV_OBJ_FLAG_CLICKABLE);
    ui_s2_btn_set1 = lv_btn_create(ui_Screen2);
    lv_obj_set_pos(ui_s2_btn_set1, 275, 1);
    lv_obj_set_size(ui_s2_btn_set1, 35, 26);
    lv_obj_set_style_bg_color(ui_s2_btn_set1, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s2_btn_set1, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_btn_set1, LV_OBJ_FLAG_SCROLLABLE);
    ui_s2_btn_set1_label = lv_label_create(ui_s2_btn_set1);
    lv_obj_set_pos(ui_s2_btn_set1_label, -15, -2);
    lv_obj_set_size(ui_s2_btn_set1_label, 40, 26);
    lv_label_set_text(ui_s2_btn_set1_label, "设置");
    lv_obj_set_style_text_color(ui_s2_btn_set1_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s2_btn_set1_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s2_btn_set1_label, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s2_btn_set1_label, LV_OBJ_FLAG_CLICKABLE);

    /* 整行点击 = 编辑该料目标（.spj 行事件 CALL event_rowN_clicked） */
    lv_obj_add_flag(ui_s2_row1, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_s2_row2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_s2_row3, LV_OBJ_FLAG_CLICKABLE);

}


/* ---------------- hand-maintained runtime section ----------------
 * 打开/返回本屏时刷新三行目标值与总计（LVGL 任务上下文）。 */

static void s2_set_text_if_changed(lv_obj_t *label, const char *txt)
{
    const char *old;

    if (label == NULL) return;
    old = lv_label_get_text(label);
    if ((old == NULL) || (strcmp(old, txt) != 0))
    {
        lv_label_set_text(label, txt);
    }
}

void ui_Screen2_refresh(void)
{
    app_state_t st;
    char buf[24];
    int32_t total;

    App_GetState(&st);

    snprintf(buf, sizeof(buf), "%ld g", (long)st.targets[0]);
    s2_set_text_if_changed(ui_s2_row1_value, buf);
    snprintf(buf, sizeof(buf), "%ld g", (long)st.targets[1]);
    s2_set_text_if_changed(ui_s2_row2_value, buf);
    snprintf(buf, sizeof(buf), "%ld g", (long)st.targets[2]);
    s2_set_text_if_changed(ui_s2_row3_value, buf);

    total = st.targets[0] + st.targets[1] + st.targets[2];
    snprintf(buf, sizeof(buf), "总计 %ld g", (long)total);
    s2_set_text_if_changed(ui_s2_total_label, buf);
}

