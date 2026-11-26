// Event handlers for the hand-maintained UI.
// Runs in the LVGL task (RefreshScreenTask) only. It never blocks on UART:
// commands are queued for the communication task by ui_app.c.

#include "ui.h"
#include "ui_app.h"

void ui_event_open_target(lv_event_t * e)
{
    (void)e;
    ui_Screen2_open();
}

void ui_event_start(lv_event_t * e)
{
    app_state_t state;

    (void)e;
    App_GetState(&state);

    /* Do not pretend to start without a live link and a valid target. */
    if ((App_LinkUp(&state) == 0U) || (state.target_g <= 0)) return;

    (void)App_RequestStart();
}

void ui_event_stop(lv_event_t * e)
{
    app_state_t state;

    (void)e;
    App_GetState(&state);

    if (App_LinkUp(&state) == 0U) return;

    (void)App_RequestStop();
}

void ui_event_target_ok(lv_event_t * e)
{
    (void)e;
    ui_Screen2_confirm();
}

void ui_event_target_cancel(lv_event_t * e)
{
    (void)e;
    ui_Screen2_cancel();
}

void ui_event_keyboard(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if (code == LV_EVENT_READY)
    {
        ui_Screen2_confirm();
    }
    else if (code == LV_EVENT_CANCEL)
    {
        ui_Screen2_cancel();
    }
}
