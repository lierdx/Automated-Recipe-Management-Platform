// Generated from F4_LCD_UI_SS.spj (SquareLine Studio 1.5.4, LVGL 8.3.11).
// Geometry/styles come from the user-adjusted SquareLine project; the runtime
// sections at the bottom are hand-maintained. Do NOT edit positions here.

#include "../ui.h"
#include "../ui_app.h"

#include <stdio.h>
#include <string.h>

lv_obj_t * ui_Screen4 = NULL;

lv_obj_t * ui_s4_header = NULL;
lv_obj_t * ui_s4_title = NULL;
lv_obj_t * ui_s4_recipe = NULL;
lv_obj_t * ui_s4_row1 = NULL;
lv_obj_t * ui_s4_row1_name = NULL;
lv_obj_t * ui_s4_row1_value = NULL;
lv_obj_t * ui_s4_row2 = NULL;
lv_obj_t * ui_s4_row2_name = NULL;
lv_obj_t * ui_s4_row2_value = NULL;
lv_obj_t * ui_s4_row3 = NULL;
lv_obj_t * ui_s4_row3_name = NULL;
lv_obj_t * ui_s4_row3_value = NULL;
lv_obj_t * ui_s4_row4 = NULL;
lv_obj_t * ui_s4_row4_name = NULL;
lv_obj_t * ui_s4_row4_value = NULL;
lv_obj_t * ui_s4_btn_save = NULL;
lv_obj_t * ui_s4_btn_save_label = NULL;
lv_obj_t * ui_s4_btn_cancel = NULL;
lv_obj_t * ui_s4_btn_cancel_label = NULL;
lv_obj_t * ui_estop_btn4 = NULL;
lv_obj_t * ui_estop_btn4_label = NULL;

void ui_Screen4_screen_init(void)
{
    ui_Screen4 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_Screen4, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_Screen4, lv_color_hex(0x0F1A2B), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_Screen4, LV_OPA_COVER, LV_PART_MAIN);
    ui_s4_header = lv_obj_create(ui_Screen4);
    lv_obj_set_pos(ui_s4_header, 5, 1);
    lv_obj_set_size(ui_s4_header, 310, 28);
    lv_obj_set_style_bg_color(ui_s4_header, lv_color_hex(0x16233A), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s4_header, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_header, LV_OBJ_FLAG_SCROLLABLE);
    ui_s4_title = lv_label_create(ui_s4_header);
    lv_obj_set_pos(ui_s4_title, -11, -11);
    lv_obj_set_size(ui_s4_title, 110, 26);
    lv_label_set_text(ui_s4_title, "配料参数");
    lv_obj_set_style_text_color(ui_s4_title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s4_title, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s4_title, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_title, LV_OBJ_FLAG_CLICKABLE);
    ui_s4_recipe = lv_label_create(ui_s4_header);
    lv_obj_set_pos(ui_s4_recipe, 92, -7);
    lv_obj_set_size(ui_s4_recipe, 100, 18);
    lv_label_set_text(ui_s4_recipe, "配方 P01");
    lv_obj_set_style_text_color(ui_s4_recipe, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s4_recipe, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s4_recipe, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_recipe, LV_OBJ_FLAG_CLICKABLE);
    ui_s4_row1 = lv_obj_create(ui_Screen4);
    lv_obj_set_pos(ui_s4_row1, 5, 32);
    lv_obj_set_size(ui_s4_row1, 310, 28);
    lv_obj_set_style_radius(ui_s4_row1, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_s4_row1, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s4_row1, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_row1, LV_OBJ_FLAG_SCROLLABLE);
    ui_s4_row1_name = lv_label_create(ui_s4_row1);
    lv_obj_set_pos(ui_s4_row1_name, -11, -11);
    lv_obj_set_size(ui_s4_row1_name, 150, 26);
    lv_label_set_text(ui_s4_row1_name, "快慢切换");
    lv_obj_set_style_text_color(ui_s4_row1_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s4_row1_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s4_row1_name, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_row1_name, LV_OBJ_FLAG_CLICKABLE);
    ui_s4_row1_value = lv_label_create(ui_s4_row1);
    lv_obj_set_pos(ui_s4_row1_value, 150, -9);
    lv_obj_set_size(ui_s4_row1_value, 64, 26);
    lv_label_set_text(ui_s4_row1_value, "85 %");
    lv_obj_set_style_text_color(ui_s4_row1_value, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s4_row1_value, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s4_row1_value, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_row1_value, LV_OBJ_FLAG_CLICKABLE);
    ui_s4_row2 = lv_obj_create(ui_Screen4);
    lv_obj_set_pos(ui_s4_row2, 5, 64);
    lv_obj_set_size(ui_s4_row2, 310, 28);
    lv_obj_set_style_radius(ui_s4_row2, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_s4_row2, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s4_row2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_row2, LV_OBJ_FLAG_SCROLLABLE);
    ui_s4_row2_name = lv_label_create(ui_s4_row2);
    lv_obj_set_pos(ui_s4_row2_name, -11, -11);
    lv_obj_set_size(ui_s4_row2_name, 150, 26);
    lv_label_set_text(ui_s4_row2_name, "料1 允差");
    lv_obj_set_style_text_color(ui_s4_row2_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s4_row2_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s4_row2_name, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_row2_name, LV_OBJ_FLAG_CLICKABLE);
    ui_s4_row2_value = lv_label_create(ui_s4_row2);
    lv_obj_set_pos(ui_s4_row2_value, 150, -9);
    lv_obj_set_size(ui_s4_row2_value, 64, 26);
    lv_label_set_text(ui_s4_row2_value, "+2/-2 g");
    lv_obj_set_style_text_color(ui_s4_row2_value, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s4_row2_value, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s4_row2_value, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_row2_value, LV_OBJ_FLAG_CLICKABLE);
    ui_s4_row3 = lv_obj_create(ui_Screen4);
    lv_obj_set_pos(ui_s4_row3, 5, 96);
    lv_obj_set_size(ui_s4_row3, 310, 28);
    lv_obj_set_style_radius(ui_s4_row3, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_s4_row3, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s4_row3, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_row3, LV_OBJ_FLAG_SCROLLABLE);
    ui_s4_row3_name = lv_label_create(ui_s4_row3);
    lv_obj_set_pos(ui_s4_row3_name, -11, -11);
    lv_obj_set_size(ui_s4_row3_name, 150, 26);
    lv_label_set_text(ui_s4_row3_name, "料2 允差");
    lv_obj_set_style_text_color(ui_s4_row3_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s4_row3_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s4_row3_name, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_row3_name, LV_OBJ_FLAG_CLICKABLE);
    ui_s4_row3_value = lv_label_create(ui_s4_row3);
    lv_obj_set_pos(ui_s4_row3_value, 150, -9);
    lv_obj_set_size(ui_s4_row3_value, 64, 26);
    lv_label_set_text(ui_s4_row3_value, "+2/-2 g");
    lv_obj_set_style_text_color(ui_s4_row3_value, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s4_row3_value, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s4_row3_value, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_row3_value, LV_OBJ_FLAG_CLICKABLE);
    ui_s4_row4 = lv_obj_create(ui_Screen4);
    lv_obj_set_pos(ui_s4_row4, 5, 128);
    lv_obj_set_size(ui_s4_row4, 310, 28);
    lv_obj_set_style_radius(ui_s4_row4, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_s4_row4, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s4_row4, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_row4, LV_OBJ_FLAG_SCROLLABLE);
    ui_s4_row4_name = lv_label_create(ui_s4_row4);
    lv_obj_set_pos(ui_s4_row4_name, -11, -11);
    lv_obj_set_size(ui_s4_row4_name, 150, 26);
    lv_label_set_text(ui_s4_row4_name, "料3 允差");
    lv_obj_set_style_text_color(ui_s4_row4_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s4_row4_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s4_row4_name, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_row4_name, LV_OBJ_FLAG_CLICKABLE);
    ui_s4_row4_value = lv_label_create(ui_s4_row4);
    lv_obj_set_pos(ui_s4_row4_value, 150, -9);
    lv_obj_set_size(ui_s4_row4_value, 64, 26);
    lv_label_set_text(ui_s4_row4_value, "+2/-2 g");
    lv_obj_set_style_text_color(ui_s4_row4_value, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s4_row4_value, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s4_row4_value, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_row4_value, LV_OBJ_FLAG_CLICKABLE);
    ui_s4_btn_save = lv_btn_create(ui_Screen4);
    lv_obj_set_pos(ui_s4_btn_save, 5, 196);
    lv_obj_set_size(ui_s4_btn_save, 150, 38);
    lv_obj_set_style_bg_color(ui_s4_btn_save, lv_color_hex(0x1E8E4D), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s4_btn_save, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_btn_save, LV_OBJ_FLAG_SCROLLABLE);
    ui_s4_btn_save_label = lv_label_create(ui_s4_btn_save);
    lv_obj_set_pos(ui_s4_btn_save_label, -13, 1);
    lv_obj_set_size(ui_s4_btn_save_label, 150, 28);
    lv_label_set_text(ui_s4_btn_save_label, "保存并返回");
    lv_obj_set_style_text_color(ui_s4_btn_save_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s4_btn_save_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s4_btn_save_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_btn_save_label, LV_OBJ_FLAG_CLICKABLE);
    ui_s4_btn_cancel = lv_btn_create(ui_Screen4);
    lv_obj_set_pos(ui_s4_btn_cancel, 165, 196);
    lv_obj_set_size(ui_s4_btn_cancel, 70, 38);
    lv_obj_set_style_bg_color(ui_s4_btn_cancel, lv_color_hex(0x374151), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s4_btn_cancel, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_btn_cancel, LV_OBJ_FLAG_SCROLLABLE);
    ui_s4_btn_cancel_label = lv_label_create(ui_s4_btn_cancel);
    lv_obj_set_pos(ui_s4_btn_cancel_label, -16, 1);
    lv_obj_set_size(ui_s4_btn_cancel_label, 76, 43);
    lv_label_set_text(ui_s4_btn_cancel_label, "返回");
    lv_obj_set_style_text_color(ui_s4_btn_cancel_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s4_btn_cancel_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s4_btn_cancel_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s4_btn_cancel_label, LV_OBJ_FLAG_CLICKABLE);
    ui_estop_btn4 = lv_btn_create(ui_Screen4);
    lv_obj_set_pos(ui_estop_btn4, 245, 196);
    lv_obj_set_size(ui_estop_btn4, 70, 38);
    lv_obj_set_style_bg_color(ui_estop_btn4, lv_color_hex(0xC62828), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_estop_btn4, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_estop_btn4, LV_OBJ_FLAG_SCROLLABLE);
    ui_estop_btn4_label = lv_label_create(ui_estop_btn4);
    lv_obj_set_pos(ui_estop_btn4_label, -16, 1);
    lv_obj_set_size(ui_estop_btn4_label, 76, 43);
    lv_label_set_text(ui_estop_btn4_label, "急停");
    lv_obj_set_style_text_color(ui_estop_btn4_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_estop_btn4_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_estop_btn4_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_estop_btn4_label, LV_OBJ_FLAG_CLICKABLE);

    /* 参数行点击 → Screen3 数字键盘（.spj 事件为 CALL FUNCTION，此处补标志） */
    lv_obj_add_flag(ui_s4_row1, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_s4_row2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_s4_row3, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_s4_row4, LV_OBJ_FLAG_CLICKABLE);

}


/* ---------------- hand-maintained runtime section ----------------
 * 配料参数页刷新（LVGL 任务上下文）。
 * 落差补偿学习值由 F1 自学习维护（EWMA，钳位 ±5g），协议暂无回报帧，
 * 先显示 app 侧预留值，待 F1 增加回报后接入。 */

static void s4_set_text_if_changed(lv_obj_t *label, const char *txt)
{
    const char *old;

    if (label == NULL) return;
    old = lv_label_get_text(label);
    if ((old == NULL) || (strcmp(old, txt) != 0))
    {
        lv_label_set_text(label, txt);
    }
}

void ui_Screen4_refresh(void)
{
    app_params_t par;
    char buf[32];

    App_GetParams(&par);

    snprintf(buf, sizeof(buf), "%u %%", (unsigned)par.switch_pct);
    s4_set_text_if_changed(ui_s4_row1_value, buf);

    snprintf(buf, sizeof(buf), "+%u/-%u g", (unsigned)par.pos_tol[0], (unsigned)par.neg_tol[0]);
    s4_set_text_if_changed(ui_s4_row2_value, buf);
    snprintf(buf, sizeof(buf), "+%u/-%u g", (unsigned)par.pos_tol[1], (unsigned)par.neg_tol[1]);
    s4_set_text_if_changed(ui_s4_row3_value, buf);
    snprintf(buf, sizeof(buf), "+%u/-%u g", (unsigned)par.pos_tol[2], (unsigned)par.neg_tol[2]);
    s4_set_text_if_changed(ui_s4_row4_value, buf);

    /* 落差补偿行已按需求移除；学习值留在 app_state.est_g 供后续使用 */
}

