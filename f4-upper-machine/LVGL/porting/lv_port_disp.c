/**
 * @file lv_port_disp.c
 * @brief LVGL display port for the target ILI9341 + FSMC 16-bit LCD.
 *
 * The panel is a 240x320 ILI9341. The logical (visible) orientation is chosen
 * once in bsp_lcd.h (BSP_LCD_ORIENTATION), and this file consumes
 * LCD_WIDTH / LCD_HEIGHT from that header. Do not hard-code another
 * resolution here: LVGL, the LCD driver, the touch mapping and the UI layout
 * must all agree on the same values.
 */

#include "lv_port_disp.h"
#include "bsp_lcd.h"
#include <stdbool.h>

#define MY_DISP_HOR_RES  LCD_WIDTH
#define MY_DISP_VER_RES  LCD_HEIGHT
#define LVGL_BUF_LINES   20

static void disp_flush(lv_disp_drv_t *disp_drv,
                       const lv_area_t *area,
                       lv_color_t *color_p);

void lv_port_disp_init(void)
{
    static lv_disp_draw_buf_t draw_buf;
    static lv_color_t buf1[MY_DISP_HOR_RES * LVGL_BUF_LINES];
    static lv_disp_drv_t disp_drv;

    lv_disp_draw_buf_init(&draw_buf,
                          buf1,
                          NULL,
                          MY_DISP_HOR_RES * LVGL_BUF_LINES);

    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = MY_DISP_HOR_RES;
    disp_drv.ver_res = MY_DISP_VER_RES;
    disp_drv.flush_cb = disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);
}

static void disp_flush(lv_disp_drv_t *disp_drv,
                       const lv_area_t *area,
                       lv_color_t *color_p)
{
    /* Clip defensively. LVGL normally supplies an in-range area. */
    if (area->x2 < 0 || area->y2 < 0 ||
        area->x1 >= MY_DISP_HOR_RES || area->y1 >= MY_DISP_VER_RES) {
        lv_disp_flush_ready(disp_drv);
        return;
    }

    BSP_LCD_ColorFill((uint16_t)area->x1,
                      (uint16_t)area->y1,
                      (uint16_t)area->x2,
                      (uint16_t)area->y2,
                      (uint16_t *)color_p);

    lv_disp_flush_ready(disp_drv);
}
