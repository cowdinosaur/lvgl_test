#include "demo_showcase.h"
#include "lvgl/lvgl.h"
#include <stdio.h>

/* Tab view for organizing different demos */
static lv_obj_t *tabview;
static lv_obj_t *tab1, *tab2, *tab3, *tab4;

/* Objects for animation */
static lv_obj_t *moving_obj;
static lv_obj_t *sizing_obj;

/* Demo functions */
static void create_widgets_demo(void);
static void create_styles_demo(void);
static void create_animation_demo(void);
static void create_chart_demo(void);

/* Animation callback */
static void anim_x_cb(void * var, int32_t v) {
    lv_obj_set_x(var, v);
}

static void anim_size_cb(void * var, int32_t v) {
    lv_obj_set_size(var, v, v);
}

/* Button click callbacks */
static void btn_event_cb(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        lv_obj_t * btn = lv_event_get_target(e);
        lv_obj_t * label = lv_obj_get_child(btn, 0);
        static int click_count = 0;
        click_count++;
        lv_label_set_text_fmt(label, "Clicked %d times", click_count);
    }
}

static void slider_event_cb(lv_event_t * e) {
    lv_obj_t * slider = lv_event_get_target(e);
    int32_t value = lv_slider_get_value(slider);
    lv_obj_t * label = lv_obj_get_user_data(slider);
    lv_label_set_text_fmt(label, "Slider Value: %d", (int)value);
}

static void move_btn_cb(lv_event_t * e) {
    (void)e; /* unused */
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, moving_obj);
    lv_anim_set_exec_cb(&a, anim_x_cb);
    lv_anim_set_values(&a, 0, 300);
    lv_anim_set_time(&a, 1000);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_start(&a);
}

static void size_btn_cb(lv_event_t * e) {
    (void)e; /* unused */
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, sizing_obj);
    lv_anim_set_exec_cb(&a, anim_size_cb);
    lv_anim_set_values(&a, 50, 100);
    lv_anim_set_time(&a, 800);
    lv_anim_set_playback_time(&a, 800);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_set_path_cb(&a, lv_anim_path_overshoot);
    lv_anim_start(&a);
}

/* Tab 1: Basic Widgets Demo */
static void create_widgets_demo(void) {
    /* Create a container for the widgets */
    lv_obj_t * cont = lv_obj_create(tab1);
    lv_obj_set_size(cont, lv_pct(90), lv_pct(85));
    lv_obj_center(cont);
    lv_obj_set_layout(cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(cont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    /* Title */
    lv_obj_t * title = lv_label_create(cont);
    lv_label_set_text(title, "LVGL Widgets Showcase");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(title, lv_color_hex(0x2196F3), 0);

    /* Button Section */
    lv_obj_t * btn_cont = lv_obj_create(cont);
    lv_obj_set_size(btn_cont, lv_pct(100), 60);
    lv_obj_set_layout(btn_cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(btn_cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(btn_cont, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    /* Regular Button */
    lv_obj_t * btn = lv_btn_create(btn_cont);
    lv_obj_set_size(btn, 120, 40);
    lv_obj_add_event_cb(btn, btn_event_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t * btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "Click me!");

    /* Toggle Button */
    lv_obj_t * toggle_btn = lv_btn_create(btn_cont);
    lv_obj_set_size(toggle_btn, 120, 40);
    lv_obj_add_flag(toggle_btn, LV_OBJ_FLAG_CHECKABLE);
    lv_obj_t * toggle_label = lv_label_create(toggle_btn);
    lv_label_set_text(toggle_label, "Toggle");

    /* Slider Section */
    lv_obj_t * slider_cont = lv_obj_create(cont);
    lv_obj_set_size(slider_cont, lv_pct(100), 80);
    lv_obj_set_layout(slider_cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(slider_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(slider_cont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * slider_label = lv_label_create(slider_cont);
    lv_label_set_text(slider_label, "Slider Value: 50");

    lv_obj_t * slider = lv_slider_create(slider_cont);
    lv_obj_set_width(slider, lv_pct(80));
    lv_slider_set_range(slider, 0, 100);
    lv_slider_set_value(slider, 50, LV_ANIM_OFF);
    lv_obj_add_event_cb(slider, slider_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_set_user_data(slider, slider_label);

    /* Progress Bar */
    lv_obj_t * bar = lv_bar_create(cont);
    lv_obj_set_width(bar, lv_pct(80));
    lv_bar_set_range(bar, 0, 100);
    lv_bar_set_value(bar, 70, LV_ANIM_ON);

    /* Switch */
    lv_obj_t * switch_cont = lv_obj_create(cont);
    lv_obj_set_size(switch_cont, lv_pct(100), 50);
    lv_obj_set_layout(switch_cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(switch_cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(switch_cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * switch_label = lv_label_create(switch_cont);
    lv_label_set_text(switch_label, "Switch:");

    lv_obj_t * sw = lv_switch_create(switch_cont);
    lv_obj_add_state(sw, LV_STATE_CHECKED);
}

/* Tab 2: Styles Demo */
static void create_styles_demo(void) {
    /* Create a container */
    lv_obj_t * cont = lv_obj_create(tab2);
    lv_obj_set_size(cont, lv_pct(90), lv_pct(85));
    lv_obj_center(cont);
    lv_obj_set_layout(cont, LV_LAYOUT_GRID);

    /* Define grid layout */
    static lv_coord_t col_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    static lv_coord_t row_dsc[] = {60, 60, 60, 60, LV_GRID_TEMPLATE_LAST};
    lv_obj_set_grid_dsc_array(cont, col_dsc, row_dsc);

    /* Title */
    lv_obj_t * title = lv_label_create(cont);
    lv_label_set_text(title, "Style Showcase");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_14, 0);
    lv_obj_set_grid_cell(title, LV_GRID_ALIGN_STRETCH, 0, 2, LV_GRID_ALIGN_STRETCH, 0, 1);

    /* Styled buttons */
    /* Red button */
    lv_obj_t * red_btn = lv_btn_create(cont);
    lv_obj_set_grid_cell(red_btn, LV_GRID_ALIGN_STRETCH, 0, 1, LV_GRID_ALIGN_STRETCH, 1, 1);
    lv_obj_set_style_bg_color(red_btn, lv_color_hex(0xF44336), 0);
    lv_obj_set_style_border_color(red_btn, lv_color_hex(0xD32F2F), 0);
    lv_obj_set_style_border_width(red_btn, 2, 0);
    lv_obj_t * red_label = lv_label_create(red_btn);
    lv_label_set_text(red_label, "Red Style");
    lv_obj_center(red_label);

    /* Blue button */
    lv_obj_t * blue_btn = lv_btn_create(cont);
    lv_obj_set_grid_cell(blue_btn, LV_GRID_ALIGN_STRETCH, 1, 1, LV_GRID_ALIGN_STRETCH, 1, 1);
    lv_obj_set_style_bg_color(blue_btn, lv_color_hex(0x2196F3), 0);
    lv_obj_set_style_shadow_color(blue_btn, lv_color_hex(0x1976D2), 0);
    lv_obj_set_style_shadow_width(blue_btn, 10, 0);
    lv_obj_set_style_shadow_opa(blue_btn, LV_OPA_50, 0);
    lv_obj_t * blue_label = lv_label_create(blue_btn);
    lv_label_set_text(blue_label, "Blue Shadow");
    lv_obj_center(blue_label);

    /* Gradient button */
    lv_obj_t * grad_btn = lv_btn_create(cont);
    lv_obj_set_grid_cell(grad_btn, LV_GRID_ALIGN_STRETCH, 0, 1, LV_GRID_ALIGN_STRETCH, 2, 1);
    lv_obj_set_style_bg_grad_dir(grad_btn, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_bg_color(grad_btn, lv_color_hex(0xFF9800), 0);
    lv_obj_set_style_bg_grad_color(grad_btn, lv_color_hex(0xFF5722), 0);
    lv_obj_t * grad_label = lv_label_create(grad_btn);
    lv_label_set_text(grad_label, "Gradient");
    lv_obj_center(grad_label);

    /* Rounded button */
    lv_obj_t * round_btn = lv_btn_create(cont);
    lv_obj_set_grid_cell(round_btn, LV_GRID_ALIGN_STRETCH, 1, 1, LV_GRID_ALIGN_STRETCH, 2, 1);
    lv_obj_set_style_radius(round_btn, 30, 0);
    lv_obj_set_style_bg_color(round_btn, lv_color_hex(0x4CAF50), 0);
    lv_obj_set_style_border_width(round_btn, 0, 0);
    lv_obj_t * round_label = lv_label_create(round_btn);
    lv_label_set_text(round_label, "Rounded");
    lv_obj_center(round_label);
}

/* Tab 3: Animation Demo */
static void create_animation_demo(void) {
    /* Create a container */
    lv_obj_t * cont = lv_obj_create(tab3);
    lv_obj_set_size(cont, lv_pct(90), lv_pct(85));
    lv_obj_center(cont);
    lv_obj_set_layout(cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);

    /* Title */
    lv_obj_t * title = lv_label_create(cont);
    lv_label_set_text(title, "Animation Showcase");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_14, 0);

    /* Animation controls */
    lv_obj_t * control_cont = lv_obj_create(cont);
    lv_obj_set_size(control_cont, lv_pct(100), 60);
    lv_obj_set_layout(control_cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(control_cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(control_cont, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    /* Moving object */
    moving_obj = lv_obj_create(cont);
    lv_obj_set_size(moving_obj, 50, 50);
    lv_obj_set_style_bg_color(moving_obj, lv_color_hex(0xFF5722), 0);
    lv_obj_set_style_radius(moving_obj, 25, 0);

    /* Sizing object */
    sizing_obj = lv_obj_create(cont);
    lv_obj_set_size(sizing_obj, 50, 50);
    lv_obj_set_style_bg_color(sizing_obj, lv_color_hex(0x9C27B0), 0);
    lv_obj_set_style_radius(sizing_obj, 10, 0);

    /* Control buttons */
    lv_obj_t * move_btn = lv_btn_create(control_cont);
    lv_obj_add_event_cb(move_btn, move_btn_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t * move_label = lv_label_create(move_btn);
    lv_label_set_text(move_label, "Move");
    lv_obj_center(move_label);

    lv_obj_t * size_btn = lv_btn_create(control_cont);
    lv_obj_add_event_cb(size_btn, size_btn_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t * size_label = lv_label_create(size_btn);
    lv_label_set_text(size_label, "Size Pulse");
    lv_obj_center(size_label);
}

/* Tab 4: Chart Demo */
static void create_chart_demo(void) {
    /* Create a container */
    lv_obj_t * cont = lv_obj_create(tab4);
    lv_obj_set_size(cont, lv_pct(90), lv_pct(85));
    lv_obj_center(cont);
    lv_obj_set_layout(cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);

    /* Title */
    lv_obj_t * title = lv_label_create(cont);
    lv_label_set_text(title, "Chart & Data Visualization");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_14, 0);

    /* Create a line chart */
    lv_obj_t * chart = lv_chart_create(cont);
    lv_obj_set_size(chart, lv_pct(90), 200);
    lv_chart_set_type(chart, LV_CHART_TYPE_LINE);
    lv_chart_set_point_count(chart, 10);
    lv_chart_set_div_line_count(chart, 6, 8);

    /* Add data series */
    lv_chart_series_t * ser1 = lv_chart_add_series(chart, lv_color_hex(0x2196F3), LV_CHART_AXIS_PRIMARY_Y);
    lv_chart_series_t * ser2 = lv_chart_add_series(chart, lv_color_hex(0xFF5722), LV_CHART_AXIS_SECONDARY_Y);

    /* Set initial data */
    lv_coord_t data1[] = {10, 20, 15, 35, 25, 40, 30, 45, 35, 50};
    lv_coord_t data2[] = {5, 15, 25, 20, 30, 25, 35, 30, 40, 35};

    for(int i = 0; i < 10; i++) {
        lv_chart_set_value_by_id(chart, ser1, i, data1[i]);
        lv_chart_set_value_by_id(chart, ser2, i, data2[i]);
    }
}

/* Main demo function */
void demo_showcase_create(void) {
    /* Create tabview */
    tabview = lv_tabview_create(lv_scr_act());

    /* Create tabs */
    tab1 = lv_tabview_add_tab(tabview, "Widgets");
    tab2 = lv_tabview_add_tab(tabview, "Styles");
    tab3 = lv_tabview_add_tab(tabview, "Animation");
    tab4 = lv_tabview_add_tab(tabview, "Charts");

    /* Create content for each tab */
    create_widgets_demo();
    create_styles_demo();
    create_animation_demo();
    create_chart_demo();
}