/**
 * @file ui_config.h
 * @brief Centralised layout, colour, font and timing constants for the HMI.
 *
 * All screens are hand-maintained LVGL code (the original ui_Screen1.c /
 * ui_Screen2.c / ui_events.c files were SquareLine Studio generated, see
 * project.info). They are now edited manually: regenerating with SquareLine
 * would overwrite them, so keep the layout constants here and re-apply the
 * changes if the project is regenerated.
 *
 * The layout is designed for 320x240 landscape. The compile-time check below
 * prevents silently mixing a portrait build with a landscape layout.
 */

#ifndef UI_CONFIG_H
#define UI_CONFIG_H

#include "lvgl.h"
#include "bsp_lcd.h"

#if (LCD_WIDTH != 320) || (LCD_HEIGHT != 240)
#error "HMI layout is 320x240 landscape. Update UI_* layout values in ui_config.h if BSP_LCD_ORIENTATION is changed."
#endif

#define UI_W LCD_WIDTH
#define UI_H LCD_HEIGHT

/* Chinese text MUST use ui_font_font20: it is the only font in the project
 * that contains the required CJK glyphs. Its covered characters are:
 *   配料重量目标实际状态开始停止完成克去皮功能温度湿度：时当前方名纯水关
 * Do not introduce Chinese strings outside this set without regenerating
 * the font (otherwise LVGL renders empty boxes). Numeric values use
 * Montserrat (enabled in lv_conf.h) which is ASCII-only. */
LV_FONT_DECLARE(ui_font_font20);
#define UI_FONT_TEXT  (&ui_font_font20)
#define UI_FONT_NUM   (&lv_font_montserrat_32)
#define UI_FONT_SMALL (&lv_font_montserrat_14)

/* ------------------------------- colours ------------------------------- */
#define UI_COLOR_BG           0x0B0F14
#define UI_COLOR_HEADER       0x121C26
#define UI_COLOR_CARD         0x18242E
#define UI_COLOR_CARD_PRESS   0x22323F
#define UI_COLOR_CARD_BORDER  0x2E4457
#define UI_COLOR_TEXT         0xFFFFFF
#define UI_COLOR_TEXT_DIM     0xA9B7C2
#define UI_COLOR_TEXT_MUTED   0x6B7A86
#define UI_COLOR_ACCENT       0x2F81F7
#define UI_COLOR_START        0x1F9D55
#define UI_COLOR_START_PRESS  0x177A42
#define UI_COLOR_STOP         0xD64545
#define UI_COLOR_STOP_PRESS   0xA82F2F
#define UI_COLOR_WARN         0xE0A030
#define UI_COLOR_LINK_OK      0x1F9D55
#define UI_COLOR_LINK_LOST    0x5A6672
#define UI_COLOR_INPUT_BG     0x0E1620
#define UI_COLOR_KEY          0x24313D
#define UI_COLOR_KEY_PRESS    0x33506B
#define UI_COLOR_BAR_BG       0x263340

/* --------------------------- main screen layout ------------------------ */
#define UI_MARGIN        6
#define UI_HEADER_H      30

#define UI_CARD_Y        34
#define UI_CARD_H        70
#define UI_CARD_W        151
#define UI_CARD2_X       (UI_MARGIN + UI_CARD_W + 6)

#define UI_STATUS_Y      110
#define UI_STATUS_H      42

#define UI_BTN_Y         160
#define UI_BTN_H         72
#define UI_BTN_TARGET_W  96
#define UI_BTN_RUN_W     100
#define UI_BTN_START_X   (UI_MARGIN + UI_BTN_TARGET_W + 6)
#define UI_BTN_STOP_X    (UI_BTN_START_X + UI_BTN_RUN_W + 6)

/* --------------------------- input screen layout ----------------------- */
#define UI_EDIT_X        6
#define UI_EDIT_Y        32
#define UI_EDIT_W        268
#define UI_EDIT_H        42
#define UI_EDIT_UNIT_X   280
#define UI_INPUT_BTN_Y   78
#define UI_INPUT_BTN_H   38
#define UI_OK_X          128
#define UI_OK_W          96
#define UI_CANCEL_X      228
#define UI_CANCEL_W      86
#define UI_KEYBOARD_X    6
#define UI_KEYBOARD_Y    118
#define UI_KEYBOARD_W    308
#define UI_KEYBOARD_H    118

#endif /* UI_CONFIG_H */
