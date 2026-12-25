#include "ui_camera.h"
#include "ui_helpers.h"
#include "ui_integration.h"
#include "ble_manager.h"
#include "pwr_manager.h"
#include "data_model.h"
#include <string.h>

typedef enum {
    CAM_UI_READY = 0,
    CAM_UI_NO_PERM,
    CAM_UI_RECORDING
} cam_ui_state_t;

static volatile cam_ui_state_t s_cam_state = CAM_UI_READY;
static bool s_is_video_mode = false;
static bool s_camera_active = false;

static lv_obj_t *s_status_badge = NULL;
static lv_obj_t *s_status_lbl   = NULL;
static lv_obj_t *s_pill_photo   = NULL;
static lv_obj_t *s_pill_video   = NULL;
static lv_obj_t *s_shutter_ring = NULL;
static lv_obj_t *s_shutter_core = NULL;
static lv_timer_t *s_snap_flash_timer = NULL;
static bool s_snap_flashing = false;

static void cam_apply_state_ui(void) {
    if (!s_camera_active) return;

    bool ble_ok = dm_get_ble_connected();
    cam_ui_state_t st = s_cam_state;

    if (s_status_badge && s_status_lbl) {
        if (s_snap_flashing) {
            lv_obj_set_style_bg_color(s_status_badge, lv_color_hex(0x3A2400), LV_PART_MAIN);
            lv_label_set_text(s_status_lbl, s_is_video_mode ? "REC..." : "SNAP!");
            lv_obj_set_style_text_color(s_status_lbl, lv_color_hex(0xFF9F0A), LV_PART_MAIN);
        } else if (!ble_ok) {
            lv_obj_set_style_bg_color(s_status_badge, lv_color_hex(0x2C2C30), LV_PART_MAIN);
            lv_label_set_text(s_status_lbl, "BLE OFF");
            lv_obj_set_style_text_color(s_status_lbl, lv_color_hex(0x8E8E93), LV_PART_MAIN);
        } else if (st == CAM_UI_NO_PERM) {
            lv_obj_set_style_bg_color(s_status_badge, lv_color_hex(0x3A2400), LV_PART_MAIN);
            lv_label_set_text(s_status_lbl, "NO PERM");
            lv_obj_set_style_text_color(s_status_lbl, lv_color_hex(0xFF9F0A), LV_PART_MAIN);
        } else if (st == CAM_UI_RECORDING) {
            lv_obj_set_style_bg_color(s_status_badge, lv_color_hex(0x3D0C0A), LV_PART_MAIN);
            lv_label_set_text(s_status_lbl, "REC");
            lv_obj_set_style_text_color(s_status_lbl, lv_color_hex(0xFF453A), LV_PART_MAIN);
        } else {
            lv_obj_set_style_bg_color(s_status_badge, lv_color_hex(0x0B2E16), LV_PART_MAIN);
            lv_label_set_text(s_status_lbl, "READY");
            lv_obj_set_style_text_color(s_status_lbl, lv_color_hex(0x30D158), LV_PART_MAIN);
        }
    }

    if (s_pill_photo && s_pill_video) {
        lv_obj_set_style_bg_color(s_pill_photo, lv_color_hex(!s_is_video_mode ? 0xFF4F00 : 0x1E1E22), LV_PART_MAIN);
        lv_obj_t *lp = lv_obj_get_child(s_pill_photo, 0);
        if (lp) lv_obj_set_style_text_color(lp, lv_color_hex(!s_is_video_mode ? 0xFFFFFF : 0x8E8E93), LV_PART_MAIN);

        lv_obj_set_style_bg_color(s_pill_video, lv_color_hex(s_is_video_mode ? 0xFF4F00 : 0x1E1E22), LV_PART_MAIN);
        lv_obj_t *lv = lv_obj_get_child(s_pill_video, 0);
        if (lv) lv_obj_set_style_text_color(lv, lv_color_hex(s_is_video_mode ? 0xFFFFFF : 0x8E8E93), LV_PART_MAIN);
    }

    if (s_shutter_ring && s_shutter_core) {
        if (s_snap_flashing) {
            lv_obj_set_style_border_color(s_shutter_ring, lv_color_hex(0xFF9F0A), LV_PART_MAIN);
            lv_obj_set_style_bg_color(s_shutter_core, lv_color_hex(0xFF9F0A), LV_PART_MAIN);
            lv_obj_set_style_radius(s_shutter_core, LV_RADIUS_CIRCLE, LV_PART_MAIN);
            lv_obj_set_size(s_shutter_core, 78, 78);
            lv_obj_center(s_shutter_core);
        } else if (st == CAM_UI_RECORDING) {
            lv_obj_set_style_border_color(s_shutter_ring, lv_color_hex(0xFF453A), LV_PART_MAIN);
            lv_obj_set_style_bg_color(s_shutter_core, lv_color_hex(0xFF453A), LV_PART_MAIN);
            lv_obj_set_style_radius(s_shutter_core, 18, LV_PART_MAIN);
            lv_obj_set_size(s_shutter_core, 54, 54);
            lv_obj_center(s_shutter_core);
        } else if (s_is_video_mode) {
            lv_obj_set_style_border_color(s_shutter_ring, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
            lv_obj_set_style_bg_color(s_shutter_core, lv_color_hex(0xFF453A), LV_PART_MAIN);
            lv_obj_set_style_radius(s_shutter_core, LV_RADIUS_CIRCLE, LV_PART_MAIN);
            lv_obj_set_size(s_shutter_core, 100, 100);
            lv_obj_center(s_shutter_core);
        } else {
            lv_obj_set_style_border_color(s_shutter_ring, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
            lv_obj_set_style_bg_color(s_shutter_core, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
            lv_obj_set_style_radius(s_shutter_core, LV_RADIUS_CIRCLE, LV_PART_MAIN);
            lv_obj_set_size(s_shutter_core, 100, 100);
            lv_obj_center(s_shutter_core);
        }
    }
}

static void cam_open_cb(lv_event_t *e) {
    (void)e;
    ble_manager_send_cmd("CAM_OPEN");
}

static void cam_mode_photo_cb(lv_event_t *e) {
    (void)e;
    s_is_video_mode = false;
    ble_manager_send_cmd("CAM_MODE|PHOTO");
    cam_apply_state_ui();
}

static void cam_mode_video_cb(lv_event_t *e) {
    (void)e;
    s_is_video_mode = true;
    ble_manager_send_cmd("CAM_MODE|VIDEO");
    cam_apply_state_ui();
}

static void cam_shutter_cb(lv_event_t *e) {
    (void)e;
    ui_camera_trigger_shutter();
}

static void cam_zoom_out_cb(lv_event_t *e) {
    (void)e;
    ble_manager_send_cmd("CAM_ZOOM_OUT");
}

static void cam_zoom_in_cb(lv_event_t *e) {
    (void)e;
    ble_manager_send_cmd("CAM_ZOOM_IN");
}

static void cam_snap_flash_cb(lv_timer_t *t) {
    (void)t;
    s_snap_flash_timer = NULL;
    s_snap_flashing = false;
    cam_apply_state_ui();
}

static void cam_del_cb(lv_event_t *e) {
    (void)e;
    s_camera_active = false;
    s_snap_flashing = false;
    if (s_snap_flash_timer) {
        lv_timer_del(s_snap_flash_timer);
        s_snap_flash_timer = NULL;
    }
    s_status_badge = NULL;
    s_status_lbl   = NULL;
    s_pill_photo   = NULL;
    s_pill_video   = NULL;
    s_shutter_ring = NULL;
    s_shutter_core = NULL;
    pwr_keep_awake_set(PWR_KA_CAMERA, false);
}

void ui_camera_build_app(lv_obj_t *scr) {
    s_camera_active = true;
    pwr_keep_awake_set(PWR_KA_CAMERA, true);
    lv_obj_add_event_cb(scr, cam_del_cb, LV_EVENT_DELETE, NULL);

    // Header: Title + Status Badge + Open Camera button
    ui_mk_label(scr, 24, 18, 140, 34, "Camera", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);

    s_status_badge = ui_mk_rect(scr, 166, 20, 114, 34, 0x0B2E16, 17, false);
    s_status_lbl = ui_mk_label(s_status_badge, 0, 5, 114, 24, "READY", &ui_font_inter_sb_22, 0x30D158, LV_TEXT_ALIGN_CENTER);

    lv_obj_t *open_btn = ui_mk_btn(scr, 290, 16, 102, 42, "OPEN", 0x1E1E22, 0xFFFFFF, &ui_font_inter_sb_22, 14);
    lv_obj_set_style_bg_color(open_btn, lv_color_hex(0x323238), LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_add_event_cb(open_btn, cam_open_cb, LV_EVENT_CLICKED, NULL);

    // Segmented Photo / Video Pill
    lv_obj_t *seg_bg = ui_mk_rect(scr, 55, 78, 300, 58, 0x141416, 29, false);
    (void)seg_bg;
    s_pill_photo = ui_mk_btn(scr, 61, 84, 142, 46, "PHOTO", 0xFF4F00, 0xFFFFFF, &ui_font_inter_sb_22, 23);
    lv_obj_add_event_cb(s_pill_photo, cam_mode_photo_cb, LV_EVENT_CLICKED, NULL);
    s_pill_video = ui_mk_btn(scr, 207, 84, 142, 46, "VIDEO", 0x1E1E22, 0x8E8E93, &ui_font_inter_sb_22, 23);
    lv_obj_add_event_cb(s_pill_video, cam_mode_video_cb, LV_EVENT_CLICKED, NULL);

    // Large Tactile Shutter Button (Center)
    s_shutter_ring = lv_obj_create(scr);
    lv_obj_remove_style_all(s_shutter_ring);
    lv_obj_set_pos(s_shutter_ring, 137, 174);
    lv_obj_set_size(s_shutter_ring, 136, 136);
    lv_obj_set_style_bg_opa(s_shutter_ring, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_color(s_shutter_ring, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_color(s_shutter_ring, lv_color_hex(0xFF9F0A), LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_set_style_border_width(s_shutter_ring, 5, LV_PART_MAIN);
    lv_obj_set_style_radius(s_shutter_ring, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_clear_flag(s_shutter_ring, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(s_shutter_ring, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(s_shutter_ring, cam_shutter_cb, LV_EVENT_CLICKED, NULL);

    s_shutter_core = lv_obj_create(s_shutter_ring);
    lv_obj_remove_style_all(s_shutter_core);
    lv_obj_set_size(s_shutter_core, 100, 100);
    lv_obj_set_style_bg_color(s_shutter_core, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s_shutter_core, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(s_shutter_core, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_center(s_shutter_core);
    lv_obj_clear_flag(s_shutter_core, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(s_shutter_core, LV_OBJ_FLAG_EVENT_BUBBLE);

    // Zoom Controls (- / +)
    lv_obj_t *z_out = ui_mk_btn(scr, 36, 356, 154, 76, "-  ZOOM", 0x141416, 0xFFFFFF, &ui_font_inter_sb_22, 18);
    lv_obj_set_style_bg_color(z_out, lv_color_hex(0x2C2C32), LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_add_event_cb(z_out, cam_zoom_out_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *z_in = ui_mk_btn(scr, 220, 356, 154, 76, "+  ZOOM", 0x141416, 0xFFFFFF, &ui_font_inter_sb_22, 18);
    lv_obj_set_style_bg_color(z_in, lv_color_hex(0x2C2C32), LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_add_event_cb(z_in, cam_zoom_in_cb, LV_EVENT_CLICKED, NULL);

    ui_mk_label(scr, 24, 444, 362, 24, "BTN7: SHUTTER  |  SWIPE: EXIT", &ui_font_inter_med_22, 0x636366, LV_TEXT_ALIGN_CENTER);

    cam_apply_state_ui();
}

void ui_camera_refresh(void) {
    cam_apply_state_ui();
}

void ui_camera_on_ble_state(const char *state_str) {
    if (!state_str) return;
    if (strncmp(state_str, "NO_PERM", 7) == 0) {
        s_cam_state = CAM_UI_NO_PERM;
    } else if (strncmp(state_str, "RECORDING", 9) == 0) {
        s_cam_state = CAM_UI_RECORDING;
    } else {
        s_cam_state = CAM_UI_READY;
    }
    ui_request_camera_refresh();
}

bool ui_camera_is_active(void) {
    return s_camera_active;
}

void ui_camera_trigger_shutter(void) {
    ble_manager_send_cmd("CAM_SHUTTER");
    if (s_camera_active) {
        s_snap_flashing = true;
        if (s_snap_flash_timer) {
            lv_timer_del(s_snap_flash_timer);
            s_snap_flash_timer = NULL;
        }
        s_snap_flash_timer = lv_timer_create(cam_snap_flash_cb, 220, NULL);
        if (s_snap_flash_timer) lv_timer_set_repeat_count(s_snap_flash_timer, 1);
        cam_apply_state_ui();
    }
}
