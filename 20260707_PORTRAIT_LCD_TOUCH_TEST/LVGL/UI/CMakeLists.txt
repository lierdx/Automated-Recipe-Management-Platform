SET(SOURCES components/ui_comp_image2.c
    components/ui_comp.c
    screens/ui_Screen1.c
    screens/ui_Screen2.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c
    ui_events.c
    images/ui_img_miku1_png.c
    images/ui_img_miku2_png.c
    fonts/ui_font_font20.c)

add_library(ui ${SOURCES})
