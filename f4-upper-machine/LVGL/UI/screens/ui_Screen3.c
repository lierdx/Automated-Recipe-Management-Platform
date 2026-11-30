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
lv_obj_t * ui_s3_keyboard = NULL;
lv_obj_t * ui_estop_btn3 = NULL;
lv_obj_t * ui_estop_btn3_label = NULL;
lv_obj_t * ui_s3_btn_set = NULL;
lv_obj_t * ui_s3_btn_set_label = NULL;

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
    ui_s3_btn_set = lv_btn_create(ui_Screen3);
    lv_obj_set_pos(ui_s3_btn_set, 245, 146);
    lv_obj_set_size(ui_s3_btn_set, 70, 38);
    lv_obj_set_style_bg_color(ui_s3_btn_set, lv_color_hex(0x1E8E4D), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_s3_btn_set, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s3_btn_set, LV_OBJ_FLAG_SCROLLABLE);
    ui_s3_btn_set_label = lv_label_create(ui_s3_btn_set);
    lv_obj_set_pos(ui_s3_btn_set_label, -16, 1);
    lv_obj_set_size(ui_s3_btn_set_label, 76, 43);
    lv_label_set_text(ui_s3_btn_set_label, "确认");
    lv_obj_set_style_text_color(ui_s3_btn_set_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_s3_btn_set_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_s3_btn_set_label, &ui_font_font20, LV_PART_MAIN);
    lv_obj_clear_flag(ui_s3_btn_set_label, LV_OBJ_FLAG_CLICKABLE);

    /* 键盘常驻显示（Hidden=False，.spj 中已配置）；错误提示初始隐藏 */
    lv_obj_add_flag(ui_s3_error, LV_OBJ_FLAG_HIDDEN);

}


/* ---------------- hand-maintained runtime section ----------------
 * 输入页两种模式：
 *   料目标模式（s_mode=0）：编辑某料目标 1~9999。
 *   参数模式（s_mode=1~9）：编辑 p: 帧参数；允差行分两步（先正后负）。
 * ui_Screen3_open() / ui_Screen3_open_param() / ui_Screen3_confirm()
 * 只允许在 LVGL 任务上下文调用。 */

static uint8_t s_selected = 0;   /* 料目标模式: 料号 0~2 */
static uint8_t s_mode = 0;       /* 0=料目标, 1~9=p 参数号 */
static uint8_t s_seq_next = 0;   /* 允差两步输入: 下一步参数号(0=无) */
static uint8_t s3_src = 2U;      /* 来源屏: 2=Screen2 目标, 4=Screen4 参数, 5=Screen5 零点 */

static const char *const k_param_titles[10] = {
    NULL, "快慢切换%", "空闲门槛", "观察窗口",
    "料1 正允差", "料2 正允差", "料3 正允差",
    "料1 负允差", "料2 负允差", "料3 负允差"
};

/* 每种编辑内容的合法范围提示（统一在 hint 行显示） */
static const char *const k_param_hints[10] = {
    NULL, "范围 50-95 %", "范围 1-999 秒", "范围 1-60 秒",
    "范围 0-999 g", "范围 0-999 g", "范围 0-999 g",
    "范围 0-999 g", "范围 0-999 g", "范围 0-999 g"
};

void ui_Screen3_set_src(uint8_t scr) { s3_src = scr; }
uint8_t ui_Screen3_get_src(void) { return s3_src; }

static void s3_set_text(lv_obj_t *label, const char *txt)
{
    const char *old;

    if (label == NULL) return;
    old = lv_label_get_text(label);
    if ((old == NULL) || (strcmp(old, txt) != 0))
    {
        lv_label_set_text(label, txt);
    }
}

/* 纯数字、无前导 0（"0" 单独允许，用于允差 0） */
static uint8_t s3_parse_digits(const char *txt, int32_t *out)
{
    const char *p;
    int32_t value = 0;

    if ((txt == NULL) || (txt[0] == '\0')) return 0U;
    for (p = txt; *p != '\0'; p++)
    {
        if ((*p < '0') || (*p > '9')) return 0U;
        value = (value * 10) + (int32_t)(*p - '0');
        if (value > 99999) return 0U;
    }
    if ((txt[0] == '0') && (txt[1] != '\0')) return 0U;
    *out = value;
    return 1U;
}

static void s3_show_error(void)
{
    lv_label_set_text(ui_s3_error, "超出范围");
    lv_obj_clear_flag(ui_s3_error, LV_OBJ_FLAG_HIDDEN);
}

void ui_Screen3_open(uint8_t idx)
{
    char buf[24];

    if (idx >= APP_MATERIAL_COUNT) idx = 0;
    s_mode = 0U;
    s_seq_next = 0U;
    s_selected = idx;

    snprintf(buf, sizeof(buf), "料%d %s", (int)(idx + 1), app_material_names[idx]);
    s3_set_text(ui_s3_title, buf);
    s3_set_text(ui_s3_hint, "范围 1-9999 g");
    lv_textarea_set_text(ui_s3_input, "");
    lv_obj_add_flag(ui_s3_error, LV_OBJ_FLAG_HIDDEN);
}

void ui_Screen3_open_param(uint8_t pid)
{
    if ((pid < 1U) || (pid > 9U)) pid = 1U;
    s_mode = pid;
    s_seq_next = ((pid >= 4U) && (pid <= 6U)) ? (uint8_t)(pid + 3U) : 0U;
    s3_set_text(ui_s3_title, k_param_titles[pid]);
    s3_set_text(ui_s3_hint, k_param_hints[pid]);
    lv_textarea_set_text(ui_s3_input, "");
    lv_obj_add_flag(ui_s3_error, LV_OBJ_FLAG_HIDDEN);
}

/* 校验通过返回 1（调用方随后切屏）；允差两步输入的第一步返回 0 留在本页 */
uint8_t ui_Screen3_confirm(void)
{
    const char *txt;
    int32_t value = 0;
    uint8_t ok;
    uint8_t pid;

    txt = lv_textarea_get_text(ui_s3_input);
    ok = s3_parse_digits(txt, &value);

    if (s_mode == 0U)
    {
        /* 料目标: 1~9999 */
        if ((ok == 0U) || (value < APP_TARGET_MIN_G) || (value > APP_TARGET_MAX_G))
        {
            s3_show_error();
            return 0U;
        }
        (void)App_SetTarget(s_selected, value);
        lv_obj_add_flag(ui_s3_error, LV_OBJ_FLAG_HIDDEN);
        return 1U;
    }

    /* 参数模式: 按 p: 帧号校验范围 */
    pid = s_mode;
    switch (pid)
    {
        case 1U: ok = (ok != 0U) && (value >= 50) && (value <= 95); break;
        case 2U: ok = (ok != 0U) && (value >= 1) && (value <= 999); break;
        case 3U: ok = (ok != 0U) && (value >= 1) && (value <= 60); break;
        default: ok = (ok != 0U) && (value >= 0) && (value <= 999); break;
    }
    if (ok == 0U)
    {
        s3_show_error();
        return 0U;
    }

    (void)App_SetParam(pid, value);
    lv_obj_add_flag(ui_s3_error, LV_OBJ_FLAG_HIDDEN);

    if (s_seq_next != 0U)
    {
        /* 正允差已存，留在本页继续编辑负允差 */
        pid = s_seq_next;
        s_seq_next = 0U;
        s_mode = pid;
        s3_set_text(ui_s3_title, k_param_titles[pid]);
        s3_set_text(ui_s3_hint, k_param_hints[pid]);
        lv_textarea_set_text(ui_s3_input, "");
        return 0U;
    }
    return 1U;
}

