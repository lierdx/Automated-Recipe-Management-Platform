/**
 * @file lv_port_indev.c
 * @brief LVGL input port for the XPT2046 resistive touch panel.
 *
 * ---------------------------------------------------------------------------
 * Single source of truth
 * ---------------------------------------------------------------------------
 * Screen size comes from bsp_lcd.h (LCD_WIDTH / LCD_HEIGHT) and therefore
 * always matches BSP_LCD_ORIENTATION and the LVGL display driver.
 *
 * Touch axis mapping is fully controlled by the four macros below. The
 * previous version defined SWAP/INVERT macros but did not use them: the swap
 * and inversion were hard-coded in the function arguments, so calibration
 * changes had no effect. This file now applies SWAP/INVERT explicitly.
 *
 * ---------------------------------------------------------------------------
 * How to calibrate on real hardware
 * ---------------------------------------------------------------------------
 * 1. Build with the pressure print below enabled (or use a temporary label)
 *    and touch the four screen corners.
 * 2. Record the raw values reported by tp_dev.x[0] / tp_dev.y[0].
 * 3. TOUCH_RAW_X_* describe the raw X channel; TOUCH_RAW_Y_* the raw Y
 *    channel. Use the minimum/maximum observed across the panel, not the
 *    extreme 0 / 4095 values (resistive panels never reach them).
 * 4. TOUCH_SWAP_XY=1 means raw Y drives screen X (90-degree mounting).
 *    TOUCH_INVERT_X / TOUCH_INVERT_Y flip the corresponding screen axis.
 * 5. If a corner maps to the opposite corner, toggle one INVERT flag;
 *    if the axes are crossed, toggle SWAP_XY.
 *
 * The 200..3900 ranges below are the existing provisional values and have
 * NOT been measured on the target panel. Verify them on the real hardware.
 * ---------------------------------------------------------------------------
 */

#include "lv_port_indev.h"
#include "bsp_touch.h"
#include "bsp_lcd.h"
#include "lvgl.h"
#include <stdio.h>

/* Raw ADC ranges of each XPT2046 channel (provisional, measure on target). */
#define TOUCH_RAW_X_MIN  200
#define TOUCH_RAW_X_MAX  3900
#define TOUCH_RAW_Y_MIN  200
#define TOUCH_RAW_Y_MAX  3900

/* Orientation of the touch panel relative to the visible screen.
 * Display uses MADCTL 0xA8 (landscape, 180 deg vs the 0x68 default), so the
 * touch axes must be flipped on both X and Y compared to a 0x68 build. */
#define TOUCH_SWAP_XY    1   /* landscape: raw Y -> screen X */
#define TOUCH_INVERT_X   1
#define TOUCH_INVERT_Y   0

/* Set to 1 to print one line per press for calibration (blocking printf). */
#define TOUCH_DEBUG_PRINT 0

lv_indev_t *indev_touchpad = NULL;

volatile uint8_t  g_touch_pressed = 0;
volatile uint16_t g_touch_x = 0;
volatile uint16_t g_touch_y = 0;

static void touchpad_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data);

static int32_t Touch_MapValue(int32_t value,
                              int32_t in_min,
                              int32_t in_max,
                              int32_t out_min,
                              int32_t out_max)
{
    if (in_min < in_max)
    {
        if (value < in_min) value = in_min;
        if (value > in_max) value = in_max;
    }
    else
    {
        if (value > in_min) value = in_min;
        if (value < in_max) value = in_max;
    }

    return ((value - in_min) * (out_max - out_min)) /
           (in_max - in_min) + out_min;
}

void lv_port_indev_init(void)
{
    static lv_indev_drv_t indev_drv;

    if (BSP_Touch_Init() != 0U)
    {
        printf("[TOUCH] BSP_Touch_Init returned non-zero\r\n");
    }

    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = touchpad_read;

    indev_touchpad = lv_indev_drv_register(&indev_drv);

    printf("[TOUCH] XPT2046 registered for %dx%d %s\r\n",
           LCD_WIDTH, LCD_HEIGHT,
           (BSP_LCD_ORIENTATION == 0) ? "landscape" : "portrait");
}

static void touchpad_read(lv_indev_drv_t *indev_drv,
                          lv_indev_data_t *data)
{
    static lv_coord_t last_x = 0;
    static lv_coord_t last_y = 0;

    uint16_t raw_x;
    uint16_t raw_y;
    int32_t h_raw;
    int32_t v_raw;
    int32_t h_min, h_max, v_min, v_max;
    int32_t screen_x;
    int32_t screen_y;

    (void)indev_drv;

    if (BSP_Touch_Scan(1U) != 0U)
    {
        raw_x = tp_dev.x[0];
        raw_y = tp_dev.y[0];

        /* A failed XPT2046 read leaves 0x0000/0xFFFF behind. Those values
         * clamp to a screen edge and could trigger an unrelated button, so
         * treat them as "released" instead. */
        if ((raw_x < 50U) || (raw_x > 4050U) ||
            (raw_y < 50U) || (raw_y > 4050U))
        {
            g_touch_pressed = 0U;
            data->state = LV_INDEV_STATE_REL;
            data->point.x = last_x;
            data->point.y = last_y;
            return;
        }

#if TOUCH_SWAP_XY
        /* Raw Y drives the horizontal screen axis, raw X the vertical one. */
        h_raw = (int32_t)raw_y;
        v_raw = (int32_t)raw_x;
        h_min = TOUCH_RAW_Y_MIN;
        h_max = TOUCH_RAW_Y_MAX;
        v_min = TOUCH_RAW_X_MIN;
        v_max = TOUCH_RAW_X_MAX;
#else
        h_raw = (int32_t)raw_x;
        v_raw = (int32_t)raw_y;
        h_min = TOUCH_RAW_X_MIN;
        h_max = TOUCH_RAW_X_MAX;
        v_min = TOUCH_RAW_Y_MIN;
        v_max = TOUCH_RAW_Y_MAX;
#endif

        screen_x = Touch_MapValue(h_raw, h_min, h_max,
                                  TOUCH_INVERT_X ? (LCD_WIDTH - 1) : 0,
                                  TOUCH_INVERT_X ? 0 : (LCD_WIDTH - 1));

        screen_y = Touch_MapValue(v_raw, v_min, v_max,
                                  TOUCH_INVERT_Y ? (LCD_HEIGHT - 1) : 0,
                                  TOUCH_INVERT_Y ? 0 : (LCD_HEIGHT - 1));

        if (screen_x < 0) screen_x = 0;
        if (screen_x >= LCD_WIDTH) screen_x = LCD_WIDTH - 1;
        if (screen_y < 0) screen_y = 0;
        if (screen_y >= LCD_HEIGHT) screen_y = LCD_HEIGHT - 1;

        last_x = (lv_coord_t)screen_x;
        last_y = (lv_coord_t)screen_y;

        g_touch_x = (uint16_t)screen_x;
        g_touch_y = (uint16_t)screen_y;
        g_touch_pressed = 1U;

        data->state = LV_INDEV_STATE_PR;
        data->point.x = last_x;
        data->point.y = last_y;

#if TOUCH_DEBUG_PRINT
        printf("[TOUCH RAW] X=%u Y=%u -> LVGL X=%u Y=%u\r\n",
               (unsigned)raw_x, (unsigned)raw_y,
               (unsigned)g_touch_x, (unsigned)g_touch_y);
#endif
    }
    else
    {
        g_touch_pressed = 0U;
        data->state = LV_INDEV_STATE_REL;
        data->point.x = last_x;
        data->point.y = last_y;
    }
}
