// Event handlers for the SLS-exported UI (project F4_LCD_UI_SS).
// Runs in the LVGL task (RefreshScreenTask) only. It never blocks on UART:
// commands are queued for the communication task by ui_app.c.

#include "ui.h"
#include "ui_app.h"

void event_start_clicked(lv_event_t * e)
{
    app_state_t state;

    (void)e;
    App_GetState(&state);

    /* 链路不通或任一料目标未设置时不启动 */
    if (App_LinkUp(&state) == 0U) return;
    if ((state.targets[0] < APP_TARGET_MIN_G) ||
        (state.targets[1] < APP_TARGET_MIN_G) ||
        (state.targets[2] < APP_TARGET_MIN_G)) return;
    if ((state.estop_req != 0U) || (state.estop_latched != 0U)) return;

    (void)App_RequestStart();
}

void event_stop_clicked(lv_event_t * e)
{
    app_state_t state;

    (void)e;
    App_GetState(&state);

    if (App_LinkUp(&state) == 0U) return;

    (void)App_RequestStop();
}

void event_estop(lv_event_t * e)
{
    (void)e;
    (void)App_RequestEstop();
}

void event_estop_s2(lv_event_t * e)
{
    (void)e;
    (void)App_RequestEstop();
}

void event_estop_s3(lv_event_t * e)
{
    (void)e;
    (void)App_RequestEstop();
}

void event_row1_clicked(lv_event_t * e)
{
    (void)e;
    ui_Screen3_open(0U);
    _ui_screen_change(&ui_Screen3, LV_SCR_LOAD_ANIM_FADE_ON, 10, 0, &ui_Screen3_screen_init);
}

void event_row2_clicked(lv_event_t * e)
{
    (void)e;
    ui_Screen3_open(1U);
    _ui_screen_change(&ui_Screen3, LV_SCR_LOAD_ANIM_FADE_ON, 10, 0, &ui_Screen3_screen_init);
}

void event_row3_clicked(lv_event_t * e)
{
    (void)e;
    ui_Screen3_open(2U);
    _ui_screen_change(&ui_Screen3, LV_SCR_LOAD_ANIM_FADE_ON, 10, 0, &ui_Screen3_screen_init);
}

void event_save_targets(lv_event_t * e)
{
    /* 目标值在 Screen3 确认时已写入 app 状态，这里无需再做任何事。
     * 返回 Screen1 的切屏动作由 ui.c 中的 to_screen1_cb 完成。 */
    (void)e;
}

uint8_t event_confirm_target(lv_event_t * e)
{
    (void)e;
    return ui_Screen3_confirm();
}

void event_kb_ready(lv_event_t * e)
{
    (void)e;
    (void)ui_Screen3_confirm();
}
