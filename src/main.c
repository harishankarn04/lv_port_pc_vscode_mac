#include "lvgl.h"
#include "hal/hal.h"
#include "lv_hb_canvas_label.h"

#ifdef _WIN32
#include <windows.h>
#define usleep(x) Sleep((x) / 1000)
#else
#include <unistd.h>
#endif

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    /* Init LVGL + SDL HAL */
    lv_init();
    sdl_hal_init(480, 320);

    lv_obj_t * scr = lv_scr_act();

    /* Debug label so we know LVGL works */
    lv_obj_t * label = lv_label_create(scr);
    lv_label_set_text(label, "TEST LABEL");
    lv_obj_set_style_text_color(label, lv_color_hex(0xFF0000), 0);
    lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 10);

    /* HarfBuzz + FreeType text */
    lv_hb_label_create(scr, "ശുഭ മധ്യാഹ്നം",      "fonts/Nirmala.ttc", 32, 20,  60);
    lv_hb_label_create(scr, "नमस्ते दुनिया", "fonts/Nirmala.ttc", 32, 20, 120);
    lv_hb_label_create(scr, "ಶುಭ ಮಧ್ಯಾನ", "fonts/Nirmala.ttc", 32, 20, 180);
    //lv_hb_label_create(scr, "مرحبا بالعالم", "fonts/Nirmala.ttc", 32, 20, 180);
    lv_hb_label_create(scr, "Vishal Patil",   "fonts/MTCORSVA.ttf", 32, 20, 240);

    lv_obj_invalidate(scr);

    /* Main loop – keeps the window alive */
    while(1) {
        lv_timer_handler();
        lv_tick_inc(5);
        usleep(5000);
    }

    return 0;
}
