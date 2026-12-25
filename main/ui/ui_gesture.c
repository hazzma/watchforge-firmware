#include "ui_gesture.h"
#include "ui.h"
#include "ui_apps.h"
#include "ui_integration.h"
#include "data_model.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include <stdio.h>
#include <stdlib.h>

#define EDGE_LEFT_ZONE_PX    34
#define EDGE_BOT_ZONE_Y      466
#define GESTURE_PILL_PX      10
#define GESTURE_TRIGGER_PX   36
#define GESTURE_CROSS_MAX    150
#define VIBRATOR_PIN         GPIO_NUM_41

typedef enum {
    GEST_NONE = 0,
    GEST_TRACK_BACK,
    GEST_TRACK_HOME
} gest_mode_t;

static lv_obj_t *s_left_pill = NULL;
static lv_obj_t *s_bot_pill  = NULL;

static bool s_enabled = true;
static bool s_was_pressed = false;
static gest_mode_t s_mode = GEST_NONE;
static lv_coord_t s_start_x = 0, s_start_y = 0;
static lv_coord_t s_last_x = 0, s_last_y = 0;
static esp_timer_handle_t s_haptic_timer = NULL;

static void haptic_off_cb(void *arg) {
    (void)arg;
    gpio_set_level(VIBRATOR_PIN, 0);
}

static void trigger_haptic_15ms(void) {
    if (!dm_get_vib_en()) return;
    if (!s_haptic_timer) {
        const esp_timer_create_args_t args = {
            .callback = haptic_off_cb,
            .name = "gest_hap"
        };
        esp_timer_create(&args, &s_haptic_timer);
    }
    gpio_set_level(VIBRATOR_PIN, 1);
    if (s_haptic_timer) {
        esp_timer_stop(s_haptic_timer);
        esp_timer_start_once(s_haptic_timer, 15000ULL);
    }
}

static void hide_pills(void) {
    if (s_left_pill) lv_obj_add_flag(s_left_pill, LV_OBJ_FLAG_HIDDEN);
    if (s_bot_pill)  lv_obj_add_flag(s_bot_pill, LV_OBJ_FLAG_HIDDEN);
}

void ui_gesture_init(void) {
    if (s_left_pill) return;
    lv_obj_t *top = lv_layer_top();
    lv_obj_clear_flag(top, LV_OBJ_FLAG_SCROLLABLE);

    s_left_pill = lv_obj_create(top);
    lv_obj_set_size(s_left_pill, 18, 64);
    lv_obj_set_style_radius(s_left_pill, 9, LV_PART_MAIN);
    lv_obj_set_style_bg_color(s_left_pill, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s_left_pill, LV_OPA_80, LV_PART_MAIN);
    lv_obj_set_style_border_width(s_left_pill, 0, LV_PART_MAIN);
    lv_obj_clear_flag(s_left_pill, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(s_left_pill, LV_OBJ_FLAG_HIDDEN);

    s_bot_pill = lv_obj_create(top);
    lv_obj_set_size(s_bot_pill, 120, 6);
    lv_obj_set_style_radius(s_bot_pill, 3, LV_PART_MAIN);
    lv_obj_set_style_bg_color(s_bot_pill, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s_bot_pill, LV_OPA_80, LV_PART_MAIN);
    lv_obj_set_style_border_width(s_bot_pill, 0, LV_PART_MAIN);
    lv_obj_clear_flag(s_bot_pill, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(s_bot_pill, LV_OBJ_FLAG_HIDDEN);
}

void ui_gesture_set_enabled(bool en) {
    s_enabled = en;
    if (!en) {
        s_was_pressed = false;
        s_mode = GEST_NONE;
        hide_pills();
    }
}

void ui_gesture_sync(void) {
    // Handled dynamically per-touch in ui_gesture_process_touch()
}

bool ui_gesture_process_touch(bool pressed, lv_coord_t x, lv_coord_t y) {
    if (!s_enabled) {
        s_was_pressed = pressed;
        s_mode = GEST_NONE;
        return false;
    }

    if (!s_was_pressed && pressed) {
        s_was_pressed = true;
        s_start_x = x;
        s_start_y = y;
        s_last_x = x;
        s_last_y = y;
        // Prioritize bottom-edge Home if in bottom-left corner, otherwise left-edge Back
        if (y >= EDGE_BOT_ZONE_Y && (ui_apps_is_open() || !ui_is_on_home())) {
            s_mode = GEST_TRACK_HOME;
            return true; // Suppress LVGL PR immediately -> zero click-leak
        } else if (x <= EDGE_LEFT_ZONE_PX && ui_apps_is_open()) {
            s_mode = GEST_TRACK_BACK;
            return true; // Suppress LVGL PR immediately -> zero click-leak
        } else {
            s_mode = GEST_NONE;
            return false;
        }
    }

    if (s_was_pressed && pressed) {
        s_last_x = x;
        s_last_y = y;
        if (s_mode == GEST_TRACK_BACK) {
            int dx = x - s_start_x;
            if (dx >= GESTURE_PILL_PX && s_left_pill) {
                int clamped = dx > 90 ? 90 : dx;
                lv_obj_set_pos(s_left_pill, (lv_coord_t)(-18 + (clamped * 28) / 90), 219);
                lv_obj_set_style_bg_color(s_left_pill,
                    lv_color_hex(dx >= GESTURE_TRIGGER_PX ? 0xFF4F00 : 0xFFFFFF), LV_PART_MAIN);
                lv_obj_clear_flag(s_left_pill, LV_OBJ_FLAG_HIDDEN);
            }
            return true;
        }
        if (s_mode == GEST_TRACK_HOME) {
            int up = s_start_y - y;
            if (up >= GESTURE_PILL_PX && s_bot_pill) {
                int clamped = up > 90 ? 90 : up;
                lv_obj_set_pos(s_bot_pill, 145, (lv_coord_t)(492 - (clamped * 16) / 90));
                lv_obj_set_style_bg_color(s_bot_pill,
                    lv_color_hex(up >= GESTURE_TRIGGER_PX ? 0xFF4F00 : 0xFFFFFF), LV_PART_MAIN);
                lv_obj_clear_flag(s_bot_pill, LV_OBJ_FLAG_HIDDEN);
            }
            return true;
        }
        return false;
    }

    if (s_was_pressed && !pressed) {
        s_was_pressed = false;
        gest_mode_t mode = s_mode;
        s_mode = GEST_NONE;
        hide_pills();

        if (mode == GEST_TRACK_BACK) {
            int dx = s_last_x - s_start_x;
            int dy = abs(s_last_y - s_start_y);
            if (dx >= GESTURE_TRIGGER_PX && dy < GESTURE_CROSS_MAX && ui_apps_is_open()) {
                printf("[GEST] BACK dx=%d dy=%d\n", dx, dy);
                trigger_haptic_15ms();
                ui_apps_go_back();
            }
            return true;
        }
        if (mode == GEST_TRACK_HOME) {
            int up = s_start_y - s_last_y;
            int dx = abs(s_last_x - s_start_x);
            if (up >= GESTURE_TRIGGER_PX && dx < GESTURE_CROSS_MAX && (ui_apps_is_open() || !ui_is_on_home())) {
                printf("[GEST] HOME up=%d dx=%d\n", up, dx);
                trigger_haptic_15ms();
                if (ui_apps_is_open()) {
                    ui_apps_close_to_home();
                } else {
                    ui_return_home_screen();
                }
            }
            return true;
        }
    }

    return false;
}
