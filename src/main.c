#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "lvgl/lvgl.h"
#include "app.h"

#if LV_USE_SDL
#include "lv_drivers/sdl/sdl.h"
#elif LV_USE_FBDEV
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/input/evdev.h"
#endif

int main(void)
{
    printf("LVGL Raspberry Pi Experiment Starting...\n");

    /* Initialize LVGL */
    lv_init();

#if LV_USE_SDL
    /* SDL backend for desktop testing */
    sdl_init();

    /* Create a display */
    lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.flush_cb = sdl_display_flush;
    disp_drv.hor_res = 800;
    disp_drv.ver_res = 480;
    lv_disp_drv_register(&disp_drv);

    /* Create input device */
    lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = sdl_mouse_read;
    lv_indev_drv_register(&indev_drv);

#elif LV_USE_FBDEV
    /* Framebuffer backend for Raspberry Pi */
    fbdev_init();
    evdev_init();

    /* Create a display */
    static lv_disp_draw_buf_t draw_buf;
    static lv_color_t buf[800 * 10];  /* Buffer for 10 lines */
    lv_disp_draw_buf_init(&draw_buf, buf, NULL, 800 * 10);

    lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = 800;
    disp_drv.ver_res = 480;
    disp_drv.flush_cb = fbdev_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    /* Create input device */
    lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = evdev_read;
    lv_indev_drv_register(&indev_drv);
#endif

    /* Create the application UI */
    app_create();

    printf("LVGL application created. Entering main loop...\n");

    /* Main loop */
    while(1) {
        lv_timer_handler();
        usleep(5000);  /* 5ms delay */
    }

    return 0;
}