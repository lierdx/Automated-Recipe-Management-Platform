// Generated from F4_LCD_UI_SS.spj (SquareLine Studio 1.5.4, LVGL 8.3.11).
// Geometry/styles come from the user-adjusted SquareLine project; the runtime
// sections at the bottom are hand-maintained. Do NOT edit positions here.

#include "../ui.h"
#include "../ui_app.h"

#include <stdio.h>
#include <string.h>

lv_obj_t * ui_Screen1 = NULL;

lv_obj_t * ui_header = NULL;
lv_obj_t * ui_title_label = NULL;
lv_obj_t * ui_recipe_label = NULL;
lv_obj_t * ui_link_label = NULL;
lv_obj_t * ui_target_card = NULL;
lv_obj_t * ui_target_name = NULL;
lv_obj_t * ui_target_value = NULL;
lv_obj_t * ui_target_unit = NULL;
lv_obj_t * ui_actual_card = NULL;
lv_obj_t * ui_actual_name = NULL;
lv_obj_t * ui_actual_value = NULL;
lv_obj_t * ui_actual_unit = NULL;
lv_obj_t * ui_status_panel = NULL;
lv_obj_t * ui_status_name = NULL;
lv_obj_t * ui_status_value = NULL;
lv_obj_t * ui_total_bar = NULL;
lv_obj_t * ui_chip1 = NULL;
lv_obj_t * ui_chip1_name = NULL;
lv_obj_t * ui_chip1_value = NULL;
lv_obj_t * ui_chip1_bar = NULL;
lv_obj_t * ui_chip2 = NULL;
lv_obj_t * ui_chip2_name = NULL;
lv_obj_t * ui_chip2_value = NULL;
lv_obj_t * ui_chip2_bar = NULL;
lv_obj_t * ui_chip3 = NULL;
lv_obj_t * ui_chip3_name = NULL;
lv_obj_t * ui_chip3_value = NULL;
lv_obj_t * ui_chip3_bar = NULL;
lv_obj_t * ui_btn_target = NULL;
lv_obj_t * ui_btn_target_label = NULL;
lv_obj_t * ui_btn_start = NULL;
lv_obj_t * ui_btn_start_label = NULL;
lv_obj_t * ui_btn_stop = NULL;
lv_obj_t * ui_btn_stop_label = NULL;
lv_obj_t * ui_estop_btn1 = NULL;
lv_obj_t * ui_estop_btn1_label = NULL;
lv_obj_t * ui_s1_btn_set = NULL;
lv_obj_t * ui_s1_btn_set_label = NULL;

void ui_Screen1_screen_init(void)
{
    ui_Screen1 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_Screen1, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_Screen1, lv_color_hex(0x0F1A2B), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_Screen1, LV_OPA_COVER, LV_PART_MAIN);
    ui_header = lv_obj_create(ui_Screen1);
    lv_obj_set_pos(ui_header, 5, 0);
    lv_obj_set_size(ui_header, 265, 28);
    lv_obj_set_style_bg_color(ui_header, lv_color_hex(0x16233A), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_header, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_header, LV_OBJ_FLAG_SCROLLABLE);
    ui_title_label = lv_label_create(ui_header);
    lv_obj_set_pos(ui_title_label, -4, -11);
    lv_obj_set_size(ui_title_label, 60, 26);
    lv_label_set_text(ui_title_label, "配料");
    lv_obj_set_style_text_color(ui_title_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_title_label, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_title_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_title_label, LV_OBJ_FLAG_CLICKABLE);
    ui_recipe_label = lv_label_create(ui_header);
    lv_obj_set_pos(ui_recipe_label, 49, -8);
    lv_obj_set_size(ui_recipe_label, 100, 18);
    lv_label_set_text(ui_recipe_label, "配方 P01");
    lv_obj_set_style_text_color(ui_recipe_label, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_recipe_label, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_recipe_label, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_recipe_label, LV_OBJ_FLAG_CLICKABLE);
    ui_link_label = lv_label_create(ui_header);
    lv_obj_set_pos(ui_link_label, 204, -8);
    lv_obj_set_size(ui_link_label, 52, 18);
    lv_label_set_text(ui_link_label, "F1 OK");
    lv_obj_set_style_text_color(ui_link_label, lv_color_hex(0x2ECC71), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_link_label, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_link_label, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_link_label, LV_OBJ_FLAG_CLICKABLE);
    ui_target_card = lv_obj_create(ui_Screen1);
    lv_obj_set_pos(ui_target_card, 5, 32);
    lv_obj_set_size(ui_target_card, 150, 55);
    lv_obj_set_style_bg_color(ui_target_card, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_target_card, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_target_card, LV_OBJ_FLAG_SCROLLABLE);
    ui_target_name = lv_label_create(ui_target_card);
    lv_obj_set_pos(ui_target_name, -9, -11);
    lv_obj_set_size(ui_target_name, 90, 18);
    lv_label_set_text(ui_target_name, "目标重量");
    lv_obj_set_style_text_color(ui_target_name, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_target_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_target_name, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_target_name, LV_OBJ_FLAG_CLICKABLE);
    ui_target_value = lv_label_create(ui_target_card);
    lv_obj_set_pos(ui_target_value, 23, 6);
    lv_obj_set_size(ui_target_value, 94, 40);
    lv_label_set_text(ui_target_value, "1000");
    lv_obj_set_style_text_color(ui_target_value, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_target_value, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_target_value, &ui_font_font32, LV_PART_MAIN);
    lv_obj_clear_flag(ui_target_value, LV_OBJ_FLAG_CLICKABLE);
    ui_target_unit = lv_label_create(ui_target_card);
    lv_obj_set_pos(ui_target_unit, 106, 18);
    lv_obj_set_size(ui_target_unit, 20, 18);
    lv_label_set_text(ui_target_unit, "g");
    lv_obj_set_style_text_color(ui_target_unit, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_target_unit, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_target_unit, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_target_unit, LV_OBJ_FLAG_CLICKABLE);
    ui_actual_card = lv_obj_create(ui_Screen1);
    lv_obj_set_pos(ui_actual_card, 165, 32);
    lv_obj_set_size(ui_actual_card, 150, 55);
    lv_obj_set_style_bg_color(ui_actual_card, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_actual_card, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_actual_card, LV_OBJ_FLAG_SCROLLABLE);
    ui_actual_name = lv_label_create(ui_actual_card);
    lv_obj_set_pos(ui_actual_name, -9, -11);
    lv_obj_set_size(ui_actual_name, 90, 18);
    lv_label_set_text(ui_actual_name, "实际重量");
    lv_obj_set_style_text_color(ui_actual_name, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_actual_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_actual_name, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_actual_name, LV_OBJ_FLAG_CLICKABLE);
    ui_actual_value = lv_label_create(ui_actual_card);
    lv_obj_set_pos(ui_actual_value, 32, 6);
    lv_obj_set_size(ui_actual_value, 94, 40);
    lv_label_set_text(ui_actual_value, "128");
    lv_obj_set_style_text_color(ui_actual_value, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_actual_value, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_actual_value, &ui_font_font32, LV_PART_MAIN);
    lv_obj_clear_flag(ui_actual_value, LV_OBJ_FLAG_CLICKABLE);
    ui_actual_unit = lv_label_create(ui_actual_card);
    lv_obj_set_pos(ui_actual_unit, 106, 18);
    lv_obj_set_size(ui_actual_unit, 20, 18);
    lv_label_set_text(ui_actual_unit, "g");
    lv_obj_set_style_text_color(ui_actual_unit, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_actual_unit, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_actual_unit, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_actual_unit, LV_OBJ_FLAG_CLICKABLE);
    ui_status_panel = lv_obj_create(ui_Screen1);
    lv_obj_set_pos(ui_status_panel, 5, 92);
    lv_obj_set_size(ui_status_panel, 310, 44);
    lv_obj_set_style_bg_color(ui_status_panel, lv_color_hex(0x14243E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_status_panel, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_status_panel, LV_OBJ_FLAG_SCROLLABLE);
    ui_status_name = lv_label_create(ui_status_panel);
    lv_obj_set_pos(ui_status_name, -2, -8);
    lv_obj_set_size(ui_status_name, 34, 18);
    lv_label_set_text(ui_status_name, "状态");
    lv_obj_set_style_text_color(ui_status_name, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_status_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_status_name, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_status_name, LV_OBJ_FLAG_CLICKABLE);
    ui_status_value = lv_label_create(ui_status_panel);
    lv_obj_set_pos(ui_status_value, 35, -10);
    lv_obj_set_size(ui_status_value, 120, 26);
    lv_label_set_text(ui_status_value, "待机");
    lv_obj_set_style_text_color(ui_status_value, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_status_value, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_status_value, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_status_value, LV_OBJ_FLAG_CLICKABLE);
    ui_total_bar = lv_bar_create(ui_status_panel);
    lv_obj_set_pos(ui_total_bar, -2, 12);
    lv_obj_set_size(ui_total_bar, 285, 10);
    lv_bar_set_range(ui_total_bar, 0, 100);
    lv_bar_set_value(ui_total_bar, 0, LV_ANIM_OFF);
    lv_obj_set_style_radius(ui_total_bar, 5, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_total_bar, lv_color_hex(0x26354D), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_total_bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_total_bar, 5, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_total_bar, lv_color_hex(0x2D7DFF), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(ui_total_bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_clear_flag(ui_total_bar, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_total_bar, LV_OBJ_FLAG_CLICKABLE);
    ui_chip1 = lv_obj_create(ui_Screen1);
    lv_obj_set_pos(ui_chip1, 5, 143);
    lv_obj_set_size(ui_chip1, 100, 42);
    lv_obj_set_style_bg_color(ui_chip1, lv_color_hex(0x1A263A), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_chip1, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_chip1, LV_OBJ_FLAG_SCROLLABLE);
    ui_chip1_name = lv_label_create(ui_chip1);
    lv_obj_set_pos(ui_chip1_name, -11, -11);
    lv_obj_set_size(ui_chip1_name, 66, 18);
    lv_label_set_text(ui_chip1_name, "玉米");
    lv_obj_set_style_text_color(ui_chip1_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_chip1_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_chip1_name, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_chip1_name, LV_OBJ_FLAG_CLICKABLE);
    ui_chip1_value = lv_label_create(ui_chip1);
    lv_obj_set_pos(ui_chip1_value, -10, 3);
    lv_obj_set_size(ui_chip1_value, 66, 19);
    lv_label_set_text(ui_chip1_value, "0/20g");
    lv_obj_set_style_text_color(ui_chip1_value, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_chip1_value, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_chip1_value, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_chip1_value, LV_OBJ_FLAG_CLICKABLE);
    ui_chip1_bar = lv_bar_create(ui_chip1);
    lv_obj_set_pos(ui_chip1_bar, -10, 18);
    lv_obj_set_size(ui_chip1_bar, 90, 6);
    lv_bar_set_range(ui_chip1_bar, 0, 600);
    lv_bar_set_value(ui_chip1_bar, 0, LV_ANIM_OFF);
    lv_obj_set_style_radius(ui_chip1_bar, 3, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_chip1_bar, lv_color_hex(0x26354D), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_chip1_bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_chip1_bar, 3, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_chip1_bar, lv_color_hex(0x2ECC71), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(ui_chip1_bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_clear_flag(ui_chip1_bar, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_chip1_bar, LV_OBJ_FLAG_CLICKABLE);
    ui_chip2 = lv_obj_create(ui_Screen1);
    lv_obj_set_pos(ui_chip2, 110, 143);
    lv_obj_set_size(ui_chip2, 100, 42);
    lv_obj_set_style_bg_color(ui_chip2, lv_color_hex(0x1A263A), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_chip2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_chip2, LV_OBJ_FLAG_SCROLLABLE);
    ui_chip2_name = lv_label_create(ui_chip2);
    lv_obj_set_pos(ui_chip2_name, -11, -11);
    lv_obj_set_size(ui_chip2_name, 66, 18);
    lv_label_set_text(ui_chip2_name, "豆粕");
    lv_obj_set_style_text_color(ui_chip2_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_chip2_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_chip2_name, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_chip2_name, LV_OBJ_FLAG_CLICKABLE);
    ui_chip2_value = lv_label_create(ui_chip2);
    lv_obj_set_pos(ui_chip2_value, -10, 3);
    lv_obj_set_size(ui_chip2_value, 66, 18);
    lv_label_set_text(ui_chip2_value, "0/30g");
    lv_obj_set_style_text_color(ui_chip2_value, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_chip2_value, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_chip2_value, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_chip2_value, LV_OBJ_FLAG_CLICKABLE);
    ui_chip2_bar = lv_bar_create(ui_chip2);
    lv_obj_set_pos(ui_chip2_bar, -10, 18);
    lv_obj_set_size(ui_chip2_bar, 90, 6);
    lv_bar_set_range(ui_chip2_bar, 0, 300);
    lv_bar_set_value(ui_chip2_bar, 0, LV_ANIM_OFF);
    lv_obj_set_style_radius(ui_chip2_bar, 3, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_chip2_bar, lv_color_hex(0x26354D), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_chip2_bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_chip2_bar, 3, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_chip2_bar, lv_color_hex(0x2ECC71), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(ui_chip2_bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_clear_flag(ui_chip2_bar, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_chip2_bar, LV_OBJ_FLAG_CLICKABLE);
    ui_chip3 = lv_obj_create(ui_Screen1);
    lv_obj_set_pos(ui_chip3, 215, 143);
    lv_obj_set_size(ui_chip3, 100, 42);
    lv_obj_set_style_bg_color(ui_chip3, lv_color_hex(0x1A263A), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_chip3, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_chip3, LV_OBJ_FLAG_SCROLLABLE);
    ui_chip3_name = lv_label_create(ui_chip3);
    lv_obj_set_pos(ui_chip3_name, -7, -11);
    lv_obj_set_size(ui_chip3_name, 68, 18);
    lv_label_set_text(ui_chip3_name, "预混料");
    lv_obj_set_style_text_color(ui_chip3_name, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_chip3_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_chip3_name, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_chip3_name, LV_OBJ_FLAG_CLICKABLE);
    ui_chip3_value = lv_label_create(ui_chip3);
    lv_obj_set_pos(ui_chip3_value, -7, 3);
    lv_obj_set_size(ui_chip3_value, 66, 18);
    lv_label_set_text(ui_chip3_value, "0/18g");
    lv_obj_set_style_text_color(ui_chip3_value, lv_color_hex(0x8FA3BF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_chip3_value, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_chip3_value, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_chip3_value, LV_OBJ_FLAG_CLICKABLE);
    ui_chip3_bar = lv_bar_create(ui_chip3);
    lv_obj_set_pos(ui_chip3_bar, -10, 18);
    lv_obj_set_size(ui_chip3_bar, 90, 6);
    lv_bar_set_range(ui_chip3_bar, 0, 100);
    lv_bar_set_value(ui_chip3_bar, 0, LV_ANIM_OFF);
    lv_obj_set_style_radius(ui_chip3_bar, 3, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_chip3_bar, lv_color_hex(0x26354D), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_chip3_bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_chip3_bar, 3, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_chip3_bar, lv_color_hex(0x2ECC71), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(ui_chip3_bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_clear_flag(ui_chip3_bar, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_chip3_bar, LV_OBJ_FLAG_CLICKABLE);
    ui_btn_target = lv_btn_create(ui_Screen1);
    lv_obj_set_pos(ui_btn_target, 5, 196);
    lv_obj_set_size(ui_btn_target, 70, 38);
    lv_obj_set_style_bg_color(ui_btn_target, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_btn_target, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_btn_target, LV_OBJ_FLAG_SCROLLABLE);
    ui_btn_target_label = lv_label_create(ui_btn_target);
    lv_obj_set_pos(ui_btn_target_label, -13, 1);
    lv_obj_set_size(ui_btn_target_label, 70, 28);
    lv_label_set_text(ui_btn_target_label, "目标");
    lv_obj_set_style_text_color(ui_btn_target_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_btn_target_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_btn_target_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_btn_target_label, LV_OBJ_FLAG_CLICKABLE);
    ui_btn_start = lv_btn_create(ui_Screen1);
    lv_obj_set_pos(ui_btn_start, 85, 196);
    lv_obj_set_size(ui_btn_start, 70, 38);
    lv_obj_set_style_bg_color(ui_btn_start, lv_color_hex(0x1E8E4D), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_btn_start, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_btn_start, LV_OBJ_FLAG_SCROLLABLE);
    ui_btn_start_label = lv_label_create(ui_btn_start);
    lv_obj_set_pos(ui_btn_start_label, -13, 1);
    lv_obj_set_size(ui_btn_start_label, 70, 28);
    lv_label_set_text(ui_btn_start_label, "开始");
    lv_obj_set_style_text_color(ui_btn_start_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_btn_start_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_btn_start_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_btn_start_label, LV_OBJ_FLAG_CLICKABLE);
    ui_btn_stop = lv_btn_create(ui_Screen1);
    lv_obj_set_pos(ui_btn_stop, 165, 196);
    lv_obj_set_size(ui_btn_stop, 70, 38);
    lv_obj_set_style_bg_color(ui_btn_stop, lv_color_hex(0xD97706), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_btn_stop, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_btn_stop, LV_OBJ_FLAG_SCROLLABLE);
    ui_btn_stop_label = lv_label_create(ui_btn_stop);
    lv_obj_set_pos(ui_btn_stop_label, -16, 1);
    lv_obj_set_size(ui_btn_stop_label, 76, 28);
    lv_label_set_text(ui_btn_stop_label, "停止");
    lv_obj_set_style_text_color(ui_btn_stop_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_btn_stop_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_btn_stop_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_btn_stop_label, LV_OBJ_FLAG_CLICKABLE);
    ui_estop_btn1 = lv_btn_create(ui_Screen1);
    lv_obj_set_pos(ui_estop_btn1, 245, 196);
    lv_obj_set_size(ui_estop_btn1, 70, 38);
    lv_obj_set_style_bg_color(ui_estop_btn1, lv_color_hex(0xC62828), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_estop_btn1, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_estop_btn1, LV_OBJ_FLAG_SCROLLABLE);
    ui_estop_btn1_label = lv_label_create(ui_estop_btn1);
    lv_obj_set_pos(ui_estop_btn1_label, -16, 1);
    lv_obj_set_size(ui_estop_btn1_label, 76, 28);
    lv_label_set_text(ui_estop_btn1_label, "急停");
    lv_obj_set_style_text_color(ui_estop_btn1_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_estop_btn1_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_estop_btn1_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_estop_btn1_label, LV_OBJ_FLAG_CLICKABLE);
    ui_s1_btn_set = lv_btn_create(ui_Screen1);
    lv_obj_set_pos(ui_s1_btn_set, 275, 1);
    lv_obj_set_size(ui_s1_btn_set, 35, 26);
    lv_obj_set_style_bg_color(ui_s1_btn_set, lv_color_hex(0x2D7DFF), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s1_btn_set, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s1_btn_set, LV_OBJ_FLAG_SCROLLABLE);
    ui_s1_btn_set_label = lv_label_create(ui_s1_btn_set);
    lv_obj_set_pos(ui_s1_btn_set_label, -15, -2);
    lv_obj_set_size(ui_s1_btn_set_label, 40, 26);
    lv_label_set_text(ui_s1_btn_set_label, "设置");
    lv_obj_set_style_text_color(ui_s1_btn_set_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s1_btn_set_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s1_btn_set_label, &ui_font_font14, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s1_btn_set_label, LV_OBJ_FLAG_CLICKABLE);

}


/* ---------------- hand-maintained runtime section ----------------
 * ui_Screen1_refresh() 只允许在 LVGL 任务(RefreshScreenTask)中调用。
 * 状态优先级：急停锁存 > F1 故障 > 链路失联 > 运行 > 完成 > 待机。 */

static void set_text_if_changed(lv_obj_t *label, const char *txt)
{
    const char *old;

    if (label == NULL) return;
    old = lv_label_get_text(label);
    if ((old == NULL) || (strcmp(old, txt) != 0))
    {
        lv_label_set_text(label, txt);
    }
}

static void refresh_chip(lv_obj_t *vlab, lv_obj_t *bar, int32_t done, int32_t target)
{
    char buf[24];

    snprintf(buf, sizeof(buf), "%ld/%ldg", (long)done, (long)target);
    set_text_if_changed(vlab, buf);

    if (target > 0)
    {
        int32_t v = done;
        if (v < 0) v = 0;
        if (v > target) v = target;
        lv_bar_set_range(bar, 0, target);
        lv_bar_set_value(bar, v, LV_ANIM_OFF);
    }
}

void ui_Screen1_refresh(void)
{
    app_state_t st;
    const char *status_txt;
    uint32_t status_col;
    char buf[24];
    int32_t sum_t = 0;
    int32_t sum_a = 0;
    int i;
    uint8_t link;

    App_GetState(&st);
    link = App_LinkUp(&st);

    for (i = 0; i < APP_MATERIAL_COUNT; i++)
    {
        sum_t += st.targets[i];
        sum_a += st.material_g[i];
    }
    if (sum_a > sum_t) sum_a = sum_t;

    /* header 链路指示：急停期间固定显示"急停"。
     * 否则失联时按急停，F1 的 e:1 回报帧（单帧）会把链路短暂点亮成 F1 OK。 */
    if ((st.estop_req != 0U) || (st.estop_latched != 0U))
    {
        set_text_if_changed(ui_link_label, "急停");
        lv_obj_set_style_text_color(ui_link_label, lv_color_hex(0xEF4444), LV_PART_MAIN);
    }
    else if (link != 0U)
    {
        set_text_if_changed(ui_link_label, "F1 OK");
        lv_obj_set_style_text_color(ui_link_label, lv_color_hex(0x2ECC71), LV_PART_MAIN);
    }
    else
    {
        set_text_if_changed(ui_link_label, "失联");
        lv_obj_set_style_text_color(ui_link_label, lv_color_hex(0xEF4444), LV_PART_MAIN);
    }

    /* 状态文本 */
    if ((st.estop_req != 0U) || (st.estop_latched != 0U))
    {
        status_txt = "已急停";  status_col = 0xEF4444U;
    }
    else if (st.fault_code == APP_FAULT_MASTER_LOST)
    {
        status_txt = "主控失联"; status_col = 0xEF4444U;
    }
    else if (st.fault_code == APP_FAULT_WEIGHT)
    {
        status_txt = "称重异常"; status_col = 0xEF4444U;
    }
    else if (st.fault_code == APP_FAULT_OVER)
    {
        status_txt = "超差"; status_col = 0xEF4444U;
    }
    else if (st.fault_code == APP_FAULT_UNDER)
    {
        status_txt = "欠差"; status_col = 0xD97706U;
    }
    else if (link == 0U)
    {
        status_txt = "F1 失联";  status_col = 0xD97706U;
    }
    else if ((st.f1_running != 0U) || (st.cmd_running != 0U))
    {
        status_txt = "运行中";   status_col = 0x2ECC71U;
    }
    else if (st.all_done != 0U)
    {
        status_txt = "完成";     status_col = 0x2ECC71U;
    }
    else
    {
        status_txt = "待机";     status_col = 0xFFFFFFU;
    }
    set_text_if_changed(ui_status_value, status_txt);
    lv_obj_set_style_text_color(ui_status_value, lv_color_hex(status_col), LV_PART_MAIN);

    /* 当前料目标 / 当前料实际(本料从 0 累计) */
    snprintf(buf, sizeof(buf), "%ld", (long)st.targets[st.cur_material]);
    set_text_if_changed(ui_target_value, buf);
    snprintf(buf, sizeof(buf), "%ld", (long)st.actual_g);
    set_text_if_changed(ui_actual_value, buf);

    /* 总进度条 */
    if (sum_t > 0)
    {
        lv_bar_set_range(ui_total_bar, 0, sum_t);
        lv_bar_set_value(ui_total_bar, sum_a, LV_ANIM_OFF);
    }

    /* 三个物料芯片 */
    refresh_chip(ui_chip1_value, ui_chip1_bar, st.material_g[0], st.targets[0]);
    refresh_chip(ui_chip2_value, ui_chip2_bar, st.material_g[1], st.targets[1]);
    refresh_chip(ui_chip3_value, ui_chip3_bar, st.material_g[2], st.targets[2]);
}

