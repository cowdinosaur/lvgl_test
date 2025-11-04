#include <stdio.h>
#include "app.h"
#include "lvgl/lvgl.h"

/* Variables for the counter */
static lv_obj_t *label;
static int count = 0;

/* Button click callback */
static void btn_event_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_CLICKED) {
        count++;
        lv_label_set_text_fmt(label, "Button clicked %d times", count);

        printf("Button clicked! Count: %d\n", count);
    }
}

/* Slider value change callback */
static void slider_event_cb(lv_event_t *e)
{
    lv_obj_t *slider = lv_event_get_target(e);
    int32_t value = lv_slider_get_value(slider);

    /* Update label with slider value */
    lv_obj_t *slider_label = lv_obj_get_user_data(slider);
    lv_label_set_text_fmt(slider_label, "Value: %d", value);
}

void app_create(void)
{
    printf("Creating LVGL application UI...\n");

    /* Create a main screen */
    lv_obj_t *scr = lv_scr_act();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x003a57), LV_PART_MAIN);

    /* Create a title label */
    lv_obj_t *title = lv_label_create(scr);
    lv_label_set_text(title, "LVGL on Raspberry Pi");
    lv_obj_set_style_text_color(title, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);

    /* Create a button */
    lv_obj_t *btn = lv_btn_create(scr);
    lv_obj_set_size(btn, 120, 50);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, -40);
    lv_obj_add_event_cb(btn, btn_event_cb, LV_EVENT_CLICKED, NULL);

    /* Add label to button */
    lv_obj_t *btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "Click me!");
    lv_obj_center(btn_label);

    /* Create counter label */
    label = lv_label_create(scr);
    lv_label_set_text_fmt(label, "Button clicked %d times", count);
    lv_obj_set_style_text_color(label, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 20);

    /* Create a slider */
    lv_obj_t *slider = lv_slider_create(scr);
    lv_obj_set_width(slider, 200);
    lv_obj_align(slider, LV_ALIGN_CENTER, 0, 80);
    lv_slider_set_range(slider, 0, 100);
    lv_slider_set_value(slider, 50, LV_ANIM_OFF);
    lv_obj_add_event_cb(slider, slider_event_cb, LV_EVENT_VALUE_CHANGED, NULL);

    /* Create label for slider value */
    lv_obj_t *slider_label = lv_label_create(scr);
    lv_label_set_text_fmt(slider_label, "Value: %d", 50);
    lv_obj_set_style_text_color(slider_label, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_align(slider_label, LV_ALIGN_CENTER, 0, 110);

    /* Store slider label as user data for easy access in callback */
    lv_obj_set_user_data(slider, slider_label);

    /* Create a status bar at the bottom */
    lv_obj_t *status_bar = lv_obj_create(scr);
    lv_obj_set_size(status_bar, LV_PCT(100), 30);
    lv_obj_align(status_bar, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_style_bg_color(status_bar, lv_color_hex(0x002a37), LV_PART_MAIN);
    lv_obj_set_style_border_width(status_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(status_bar, 5, LV_PART_MAIN);

    /* Add status text */
    lv_obj_t *status_label = lv_label_create(status_bar);
    lv_label_set_text(status_label, "Status: Running");
    lv_obj_set_style_text_color(status_label, lv_color_hex(0x00ff00), LV_PART_MAIN);
    lv_obj_align(status_label, LV_ALIGN_LEFT_MID, 5, 0);

    printf("LVGL application UI created successfully!\n");
}