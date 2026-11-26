/**
 * @file lv_port_indev.c
 * @brief LVGL input port for XPT2046 resistive touch.
 *
 * IMPORTANT:
 * The raw calibration values below are provisional test values.
 * After the display test passes, read raw values at the four corners and
 * adjust TOUCH_RAW_* / SWAP / INVERT settings.
 */

#include "lv_port_indev.h"
#include "bsp_touch.h"
#include "lvgl.h"
#include <stdio.h>
#define TOUCH_RAW_Y_MIN  200
#define TOUCH_RAW_Y_MAX  3900

#define TOUCH_RAW_X_MIN  200
#define TOUCH_RAW_X_MAX  3900

#define TOUCH_SWAP_XY    0
#define TOUCH_INVERT_X   0
#define TOUCH_INVERT_Y   0

#define LCD_HOR_RES      320
#define LCD_VER_RES      240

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

    printf("[TOUCH] XPT2046 registered for 320x240 landscape\r\n");
}

static void touchpad_read(lv_indev_drv_t *indev_drv,
                          lv_indev_data_t *data)
{
    static lv_coord_t last_x = 0;
    static lv_coord_t last_y = 0;
    static uint8_t old_pressed = 0;

    uint16_t raw_x;
    uint16_t raw_y;
    int32_t screen_x;
    int32_t screen_y;

    (void)indev_drv;

    if (BSP_Touch_Scan(1U) != 0U)
    {
        raw_x = tp_dev.x[0];
        raw_y = tp_dev.y[0];

        screen_x = Touch_MapValue(raw_y,
                                  TOUCH_RAW_Y_MIN,
                                  TOUCH_RAW_Y_MAX,
                                  0,
                                  LCD_HOR_RES - 1);

        screen_y = Touch_MapValue(raw_x,
                                  TOUCH_RAW_X_MAX,
                                  TOUCH_RAW_X_MIN,
                                  0,
                                  LCD_VER_RES - 1);

        if (screen_x < 0) screen_x = 0;
        if (screen_x >= LCD_HOR_RES) screen_x = LCD_HOR_RES - 1;
        if (screen_y < 0) screen_y = 0;
        if (screen_y >= LCD_VER_RES) screen_y = LCD_VER_RES - 1;

        last_x = (lv_coord_t)screen_x;
        last_y = (lv_coord_t)screen_y;

        g_touch_x = (uint16_t)screen_x;
        g_touch_y = (uint16_t)screen_y;
        g_touch_pressed = 1U;

        data->state = LV_INDEV_STATE_PR;
        data->point.x = last_x;
        data->point.y = last_y;

        if (old_pressed == 0U)
        {
            printf("[TOUCH RAW] X=%u Y=%u -> LVGL X=%u Y=%u\r\n",
                   (unsigned)raw_x,
                   (unsigned)raw_y,
                   (unsigned)g_touch_x,
                   (unsigned)g_touch_y);
            old_pressed = 1U;
        }
    }
    else
    {
        g_touch_pressed = 0U;
        data->state = LV_INDEV_STATE_REL;
        data->point.x = last_x;
        data->point.y = last_y;

        if (old_pressed != 0U)
        {
            printf("[TOUCH] RELEASE X=%u Y=%u\r\n",
                   (unsigned)g_touch_x,
                   (unsigned)g_touch_y);
            old_pressed = 0U;
        }
    }
}