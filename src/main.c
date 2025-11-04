#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <SDL2/SDL.h>
#include "lvgl/lvgl.h"
#include "demo_showcase.h"

/* Simple display using SDL2 with LVGL v9 API */
static lv_display_t *disp;
static lv_color_t buf[800 * 10];
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static SDL_Texture *texture = NULL;
static lv_indev_t *mouse_indev = NULL;

/* SDL flush callback for LVGL v9 */
void sdl_flush_cb(lv_display_t * display, const lv_area_t * area, uint8_t * px_map) {
    (void)display; /* unused */

    int32_t w = lv_area_get_width(area);
    int32_t h = lv_area_get_height(area);
    int32_t x1 = area->x1;
    int32_t y1 = area->y1;

    /* Lock the texture for direct pixel access */
    void *pixels;
    int pitch;
    if (SDL_LockTexture(texture, NULL, &pixels, &pitch) != 0) {
        printf("SDL_LockTexture error: %s\n", SDL_GetError());
        lv_display_flush_ready(display);
        return;
    }

    /* Copy LVGL buffer to SDL texture */
    uint16_t *src = (uint16_t*)px_map;
    uint16_t *dst = (uint16_t*)pixels + (y1 * 800) + x1;  /* 800 is the width */

    for (int32_t y = 0; y < h; y++) {
        memcpy(dst, src, w * sizeof(uint16_t));
        src += w;
        dst += 800;  /* Move to next row in texture */
    }

    /* Unlock the texture */
    SDL_UnlockTexture(texture);

    /* Tell LVGL we're done */
    lv_display_flush_ready(display);
}

/* Mouse input callback for LVGL v9 */
void mouse_read_cb(lv_indev_t * indev, lv_indev_data_t * data) {
    (void)indev; /* unused */

    int x, y;
    Uint32 buttons = SDL_GetMouseState(&x, &y);

    data->point.x = x;
    data->point.y = y;
    data->state = (buttons & SDL_BUTTON_LMASK) ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

/* Render the SDL display */
void render_display(void) {
    if (!renderer || !texture) return;

    /* Clear the renderer */
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    /* Copy the texture to the renderer */
    SDL_RenderCopy(renderer, texture, NULL, NULL);

    /* Present the renderer */
    SDL_RenderPresent(renderer);
}

/* Create a display using SDL2 with LVGL v9 API */
void create_display(void) {
    /* Initialize SDL */
    if(SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return;
    }

    /* Create window with additional flags */
    window = SDL_CreateWindow("LVGL Raspberry Pi Experiment",
                             SDL_WINDOWPOS_CENTERED,
                             SDL_WINDOWPOS_CENTERED,
                             800, 480,
                             SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if(!window) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        SDL_Quit();
        return;
    }

    /* Pump events to ensure window appears on macOS */
    for(int i = 0; i < 100; i++) {
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
            // Handle events to make window visible
        }
        SDL_Delay(10);
    }

    /* Create renderer */
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if(!renderer) {
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return;
    }

    /* Create texture with RGB565 format to match LVGL */
    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STREAMING, 800, 480);
    if(!texture) {
        printf("SDL_CreateTexture Error: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return;
    }

    /* Verify pixel format */
    Uint32 format;
    SDL_QueryTexture(texture, &format, NULL, NULL, NULL);
    printf("Texture format: %s (expected: RGB565)\n", SDL_GetPixelFormatName(format));

    /* Create LVGL display */
    disp = lv_display_create(800, 480);
    if(!disp) {
        printf("Failed to create LVGL display\n");
        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return;
    }

    /* Set display properties */
    lv_display_set_flush_cb(disp, sdl_flush_cb);

    /* Set up display buffers */
    lv_display_set_buffers(disp, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_PARTIAL);

    /* Create mouse input device */
    mouse_indev = lv_indev_create();
    lv_indev_set_type(mouse_indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(mouse_indev, mouse_read_cb);

    printf("SDL2 display created successfully\n");

    /* Initial render to clear the screen */
    render_display();
}

int main(void)
{
    printf("LVGL Raspberry Pi Experiment Starting...\n");

    /* Initialize LVGL */
    lv_init();

    /* Create a simple display */
    create_display();

    /* Create the showcase demo UI */
    demo_showcase_create();

    printf("LVGL application created. Entering main loop...\n");

    /* Main loop */
    while(1) {
        /* Handle SDL events */
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
            if(event.type == SDL_QUIT) {
                printf("Quit event received, exiting...\n");
                goto cleanup;
            }
        }

        lv_tick_inc(5);        /* Tell LVGL that 5ms have passed */
        lv_timer_handler();    /* Handle LVGL timers */

        /* Render the display after LVGL has updated */
        render_display();

        usleep(16667);         /* ~60 FPS (16.67ms delay) */
    }

cleanup:
    printf("Cleaning up...\n");
    if(texture) SDL_DestroyTexture(texture);
    if(renderer) SDL_DestroyRenderer(renderer);
    if(window) SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}