#include "ui.h"
#include "ui_gesture.h"
#include "nvs_flash.h"
#include "nvs.h"

static uint8_t nvs_load_wf_idx(void) {
    nvs_handle_t h;
    uint8_t idx = 0;
    if (nvs_open("watch_cfg", NVS_READONLY, &h) == ESP_OK) {
        nvs_get_u8(h, "wf_idx", &idx);
        nvs_close(h);
    }
    return (idx < UI_WF_COUNT) ? idx : 0;
}

static void nvs_save_wf_idx(uint8_t idx) {
    nvs_handle_t h;
    if (nvs_open("watch_cfg", NVS_READWRITE, &h) == ESP_OK) {
        nvs_set_u8(h, "wf_idx", idx);
        nvs_commit(h);
        nvs_close(h);
    }
}

void ui_init(void) {
    ui_core_init();
    uint8_t saved_wf = nvs_load_wf_idx();
    ui_wf_build(ui_tile_home_obj, saved_wf);
    lv_disp_load_scr(ui_scr_main);
    ui_gesture_init();
}

void ui_set_watchface(uint8_t wf_idx) {
    if (wf_idx >= UI_WF_COUNT) wf_idx = 0;
    nvs_save_wf_idx(wf_idx);
    ui_wf_build(ui_tile_home_obj, wf_idx);
}

uint8_t ui_get_watchface(void) {
    return ui_wf_get_active();
}

void ui_return_home_screen(void) {
    if (ui_scr_main && lv_scr_act() != ui_scr_main) {
        lv_scr_load_anim(ui_scr_main, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 160, 0, true);
    }
    if (ui_main_tileview) {
        lv_obj_set_tile_id(ui_main_tileview, 1, 1, LV_ANIM_OFF);
    }
}

void ui_return_main_keep_tile(void) {
    if (ui_scr_main && lv_scr_act() != ui_scr_main) {
        lv_scr_load_anim(ui_scr_main, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 160, 0, true);
    }
}
