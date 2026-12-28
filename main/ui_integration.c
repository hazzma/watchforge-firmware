#include <math.h>
#include "ui_integration.h"
#include "display_co5300.h"
#include "wf_frame_trace.h"
#include "wf_slide.h"
#include "wf_swipe_arb.h"
#include "wf_gfx_adapter.h"
#include "wf_row_bright.h"
#include "wf_scroll_guard.h"
#include "wf_launcher_cache.h"
#include "wf_launcher_direct.h"
#include "touch_cst9217.h"
#include "wifi_manager.h"
#include "pwr_manager.h"
#include "ui/ui.h"
#include "ui/ui_core.h"
#include "ui/ui_notif.h"
#include "ui/ui_aod.h"
#include "ui/ui_gesture.h"
#include "ui/ui_music.h"
#include "ui/ui_camera.h"
#include "ui/ui_call.h"
#include "ui/ui_helpers.h"
#include "data_model.h"
#include "ble_manager.h"
#include "max30103.h"
#include "lsm6dso.h"
#include "driver/gpio.h"
#include "lvgl.h"
#include "esp_log.h"
#include "esp_attr.h"
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "esp_system.h"
#include "esp_sleep.h"
#include "diag_cli.h"
#include "driver/rtc_io.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static const char *TAG = "UI_INT";

#define LVGL_BUF_LINES 80

// Compile-Time Validations (Zero-Overhead Static Assertions)
_Static_assert(sizeof(lv_color_t) == 2, "LVGL Color depth must be 16-bit RGB565!");
// 100 lines double buffer (82 KB each in Internal DMA RAM, 5 slices per full-frame)

static lv_disp_draw_buf_t draw_buf;
static lv_disp_drv_t      disp_drv;
static lv_color_t        *buf1 = NULL;
static lv_color_t        *buf2 = NULL;
static volatile bool      lvgl_ready = false;
static volatile bool      s_display_sleeping = false;
static uint32_t           s_cur_steps = 8420;
static uint16_t           s_cur_bpm = 74;
static uint8_t            s_cur_batt = 88;

SemaphoreHandle_t lvgl_mutex = NULL;
static lv_obj_t *fps_label = NULL;
static esp_timer_handle_t s_tick_timer = NULL;
typedef enum { PANEL_SLEEP = 13, PANEL_AOD_SHOW, PANEL_AOD_UPDATE, PANEL_WAKE } panel_op_t;
typedef struct {
    panel_op_t op;
    uint8_t hour, minute, soc, brightness;
    bool shift, reset;
    char date[32];
} panel_request_t;

static QueueHandle_t s_panel_requests, s_panel_replies;
static TaskHandle_t s_display_task;
static volatile bool s_shutdown_requested;
static bool s_showing_aod;
static volatile uint32_t s_lvgl_hb_ms;
static uint32_t ui_now_ms(void) { return (uint32_t)(esp_timer_get_time() / 1000); }

static volatile uint8_t s_wdt_arb_mode = 0, s_wdt_arb_state = 0, s_wdt_arb_orig = 0, s_wdt_arb_tgt = 0;
static volatile uint8_t s_lvgl_stage = 0, s_wdt_band_idx = 0;
static volatile int16_t s_wdt_disp_px = 0;
static esp_timer_handle_t s_lvgl_wdt_timer = NULL;

#define WF_WDT_PM_MAGIC 0x57464845UL
#define WF_LVGL_FREEZE_TIMEOUT_MS 10000
typedef struct {
    uint32_t magic;
    uint32_t count;
    uint32_t age_ms;
    uint8_t  mode;
    uint8_t  state;
    uint8_t  origin;
    uint8_t  target;
    uint8_t  lvgl_stage;
    uint8_t  spi_stage;
    uint8_t  spi_opcode;
    uint8_t  spi_chunk;
    int32_t  spi_ret;
    uint8_t  band_idx;
    int16_t  disp_px;
    display_tx_postmortem_t pm;
} wf_wdt_pm_t;
RTC_NOINIT_ATTR static wf_wdt_pm_t s_wdt_pm;

static void record_display_stall(uint32_t age_ms) {
    // The periodic watchdog and the synchronous caller can expire together.
    static uint32_t restarting;
    if (__atomic_exchange_n(&restarting, 1, __ATOMIC_SEQ_CST)) return;
    display_tx_postmortem_t pm;
    display_get_tx_postmortem(&pm);
    uint8_t sst = display_get_spi_stage(), sop = 0, schk = 0;
    int32_t sret = 0;
    display_get_spi_debug(&sop, &schk, &sret);
    if (s_wdt_pm.magic != WF_WDT_PM_MAGIC) {
        memset(&s_wdt_pm, 0, sizeof(s_wdt_pm));
        s_wdt_pm.magic = WF_WDT_PM_MAGIC;
    }
    s_wdt_pm.count++;
    s_wdt_pm.age_ms = (uint32_t)age_ms;
    s_wdt_pm.mode = s_wdt_arb_mode;
    s_wdt_pm.state = s_wdt_arb_state;
    s_wdt_pm.origin = s_wdt_arb_orig;
    s_wdt_pm.target = s_wdt_arb_tgt;
    s_wdt_pm.lvgl_stage = s_lvgl_stage;
    s_wdt_pm.spi_stage = sst;
    s_wdt_pm.spi_opcode = sop;
    s_wdt_pm.spi_chunk = schk;
    s_wdt_pm.spi_ret = sret;
    s_wdt_pm.band_idx = s_wdt_band_idx;
    s_wdt_pm.disp_px = s_wdt_disp_px;
    s_wdt_pm.pm = pm;
    diag_rtc_trace(249);
    // Never wait for a USB console lock from the timer task.
    esp_restart();
}

static void lvgl_wdt_cb(void *arg) {
    (void)arg;
    if (!lvgl_ready || s_display_sleeping) return;
    // A single 32-bit load on S3, including across millisecond wrap.
    uint32_t hb = s_lvgl_hb_ms;
    uint32_t age = ui_now_ms() - hb;
    if (age >= WF_LVGL_FREEZE_TIMEOUT_MS && hb == s_lvgl_hb_ms && !s_display_sleeping)
        record_display_stall(age);
}
static volatile bool s_refresh_live_pending = false;
static volatile bool s_music_refresh_pending = false;
static volatile bool s_camera_refresh_pending = false;
static volatile bool s_home_pending = false;
static volatile bool s_call_popup_pending = false;
static volatile bool s_call_popup_show = false;
static char s_call_popup_app[32] = "Phone";
static char s_call_popup_caller[64] = "Unknown";

void ui_request_refresh_live(void) {
    s_refresh_live_pending = true;
}

void ui_request_music_refresh(void) {
    s_music_refresh_pending = true;
}

void ui_request_camera_refresh(void) {
    s_camera_refresh_pending = true;
}

void ui_request_call_popup(const char *app, const char *caller, bool show) {
    if (show) {
        snprintf(s_call_popup_app, sizeof(s_call_popup_app), "%s", (app && app[0]) ? app : "Phone");
        snprintf(s_call_popup_caller, sizeof(s_call_popup_caller), "%s", (caller && caller[0]) ? caller : "Unknown");
    }
    s_call_popup_show = show;
    s_call_popup_pending = true;
}

// Navigation tile mapping (Watch OS v2: 5-tile around Home):
// Launcher is (0, 1), Home Watchface is (1, 1), Widgets is (2, 1)
// Notifications is (1, 0), Control Center is (1, 2)
static int cur_h_tile_idx = 1; // (1, 1) is Watchface Home
static const struct { uint8_t col; uint8_t row; } h_tiles[] = {
    {0, 1}, // App Launcher
    {1, 1}, // Watchface (Home)
    {2, 1}  // Widgets
};
#define H_TILE_COUNT 3

static void lv_tick_task(void *arg) {
    lv_tick_inc(1);
}


// ---------------------------------------------------------------------------
// DEEP PERFORMANCE INVESTIGATION HARNESS
// ---------------------------------------------------------------------------
#define DIAG_SAMPLES 500

typedef struct {
    uint32_t total_us;
    uint32_t render_us;
    uint32_t te_wait_us;
    uint32_t dma_wait_us;
    uint32_t spi_cmd_us;
    uint32_t queue_block_us;
    uint32_t dma_transfer_us;
    uint8_t  tile_idx;
} frame_prof_t;

#define MAX_FLUSH_LOGS 32
typedef struct {
    int flush_id;
    int16_t x1, y1, x2, y2;
    int16_t w, h;
    uint32_t pixels;
    uint32_t spi_cmd_us;
    uint32_t queue_block_us;
    uint32_t te_wait_us;
    uint32_t buf_wait_us;
} flush_log_entry_t;

static volatile bool s_flush_log_enabled = false;
static flush_log_entry_t s_flush_log[MAX_FLUSH_LOGS];
static volatile int s_flush_log_count = 0;

static frame_prof_t s_prof_samples[DIAG_SAMPLES];
static int s_frame_idx = 0;
static bool s_diag_done = false;

// Per-frame live accumulators
static uint32_t s_cur_te_wait_us = 0;
static uint32_t s_cur_dma_wait_us = 0;
static uint32_t s_cur_spi_cmd_us = 0;
static uint32_t s_cur_queue_block_us = 0;
static uint32_t s_cur_dma_transfer_us = 0;

// Idle benchmark metrics (10 seconds)
static float s_idle_fps_samples[10];
static float s_idle_cpu_samples[10];
static int s_idle_idx = 0;

// Active swipe benchmark metrics (15 seconds)
static float s_swipe_fps_samples[15];
static float s_swipe_cpu_samples[15];
static int s_swipe_sec_idx = 0;

static void my_rounder_cb(lv_disp_drv_t *disp_drv, lv_area_t *area) {
    if (area->x1 < 0) area->x1 = 0;
    if (area->y1 < 0) area->y1 = 0;
    if (area->x1 & 1) area->x1--;
    if (!(area->x2 & 1)) area->x2++;
    if (area->x2 >= LCD_W) area->x2 = LCD_W - 1;
    if (area->y2 >= LCD_H) area->y2 = LCD_H - 1;
}

static volatile uint32_t s_full_rendered_frames = 0;
static int32_t s_last_flushed_area_w = 0;
static int32_t s_last_flushed_area_h = 0;
static int s_flushed_slice_count = 0;
static bool s_has_in_flight_slice = false;

#if WF_FRAME_TRACE
static void wf_trace_pre_handler(void);
static void wf_trace_post_handler(uint32_t frame_dt);
#endif

static bool s_wf_ownership_en = true;

static void wf_on_flush_ready(void) {
    if (s_wf_ownership_en) {
        lv_disp_flush_ready(&disp_drv);
    }
}

static void my_disp_wait_cb(lv_disp_drv_t *drv) {
    (void)drv;
    if (!display_wait_flush_done()) {
        vTaskDelay(pdMS_TO_TICKS(1));
    }
}

#if WF_FRAME_TRACE
static wf_trace_acct_t s_wf_acct;
static wf_refresh_rec_t *s_wf_rec_buf = NULL;
static uint32_t *s_wf_inter_buf = NULL;
static wf_band_rec_t *s_wf_band_buf = NULL;
static uint32_t s_wf_cur_refresh_id = 0;
static uint16_t s_wf_cur_band_idx = 0;
static int s_wf_actual_buf_lines = 0;
static bool s_wf_fresh_edge_en = false;
static uint32_t s_wf_prep_delay_us = 0;
static volatile wf_workload_t s_wf_req_wl = WF_WL_NONE;
static volatile bool s_wf_req_dump = false;
static volatile bool s_wf_req_bands = false;
static uint32_t s_wf_wl_start_ms = 0;
static uint32_t s_wf_wl_step = 0;
static uint32_t s_wf_wl_last_step_ms = 0;
static wf_trace_summary_t s_wf_last_summary[7];
static bool s_wf_has_summary[7] = {false};

static void wf_on_tx_result(uint32_t refresh_id, uint16_t band_idx, bool is_last_chunk, bool is_last_band,
                            bool ok, bool is_timeout, uint32_t done_us, uint32_t dma_dur_us) {
    wf_trace_on_tx_result(&s_wf_acct, refresh_id, band_idx, is_last_chunk, is_last_band, ok, is_timeout, done_us, dma_dur_us);
}

static void wf_render_start_cb(lv_disp_drv_t *drv) {
    (void)drv;
    s_wf_cur_refresh_id = wf_trace_on_render_start(&s_wf_acct, (uint32_t)esp_timer_get_time());
    s_wf_cur_band_idx = 0;
}
#endif

static void my_disp_flush(lv_disp_drv_t *drv, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t flush_buf_wait = 0;
    uint32_t flush_te_wait = 0;

    // FIX 5: Reset per-frame accumulators at the start of every new frame
    // (when y1==0 = first slice of a new LVGL frame). Previously accumulators
    // were only reset inside the diagnostic-phase block, so they overflowed
    // during normal operation (diag_phase == 3).
    if (area->y1 == 0) {
        s_cur_te_wait_us = 0;
        s_cur_dma_wait_us = 0;
        s_cur_spi_cmd_us = 0;
        s_cur_queue_block_us = 0;
        s_cur_dma_transfer_us = 0;
    }

    // 1. Buffer ownership wait
    int buf_id = display_buf_id_from_ptr(color_p);
    if (s_wf_ownership_en) {
        uint32_t t_w0 = esp_timer_get_time();
        (void)display_wait_flush_done();
        uint32_t t_w1 = esp_timer_get_time();
        flush_buf_wait = (t_w1 - t_w0);
        s_cur_dma_wait_us += flush_buf_wait;
        s_has_in_flight_slice = false;
    } else if (s_has_in_flight_slice) {
        uint32_t t_w0 = esp_timer_get_time();
        (void)display_wait_flush_done();
        uint32_t t_w1 = esp_timer_get_time();
        flush_buf_wait = (t_w1 - t_w0);
        s_cur_dma_wait_us += flush_buf_wait;
        s_has_in_flight_slice = false;
    }

    // Safely apply any pending brightness changes while SPI DMA is completely idle
    display_apply_pending_brightness();

    // 2. Hardware V-Sync: Smart TE V-Blank Window on first slice (or fresh-edge in trace mode)
    uint32_t t_te0 = esp_timer_get_time();
    bool te_ret = true;
    uint32_t te_seq_launch = 0, te_ts_launch = 0;
#if WF_FRAME_TRACE
    if (s_wf_fresh_edge_en && s_wf_acct.active && s_wf_cur_band_idx == 0) {
        te_ret = display_wait_fresh_te(&te_seq_launch, &te_ts_launch, 20);
    } else if (area->y1 == 0) {
        te_ret = display_wait_te_smart();
        display_get_te_snapshot(&te_seq_launch, &te_ts_launch);
    } else {
        display_get_te_snapshot(&te_seq_launch, &te_ts_launch);
    }
#else
    if (area->y1 == 0) {
        te_ret = display_wait_te_smart();
    }
#endif
    uint32_t t_te1 = esp_timer_get_time();
    flush_te_wait = (t_te1 - t_te0);
    s_cur_te_wait_us += flush_te_wait;

    if (area->y1 == 0) {
        s_full_rendered_frames++;
    }

    int32_t w = (area->x2 - area->x1 + 1);
    int32_t h = (area->y2 - area->y1 + 1);
    s_last_flushed_area_w = w;
    s_last_flushed_area_h = h;
    s_flushed_slice_count++;

    // 3. Queue slice
    bool is_last_band = lv_disp_flush_is_last(drv);
#if WF_FRAME_TRACE
    uint16_t b_idx = s_wf_cur_band_idx++;
    uint32_t rid = s_wf_cur_refresh_id;
    uint32_t tx_start_us = (uint32_t)esp_timer_get_time();
    bool tx_ok = display_draw_bitmap_async_tagged(area->x1, area->y1, (const uint16_t *)color_p, w, h,
                                                  rid, b_idx, is_last_band);
#else
    (void)buf_id;
    bool tx_ok = display_draw_bitmap_async_tagged(area->x1, area->y1, (const uint16_t *)color_p, w, h,
                                                  0, 0, is_last_band);
#endif
    uint32_t flush_spi_cmd = display_get_last_spi_cmd_time_us();
    uint32_t flush_q_block = display_get_last_queue_block_time_us();

#if WF_FRAME_TRACE
    wf_trace_on_band_submit(&s_wf_acct, rid, b_idx, (int8_t)buf_id,
                            area->x1, area->y1, area->x2, area->y2,
                            is_last_band, te_ret, flush_te_wait,
                            te_seq_launch, te_seq_launch, te_ts_launch,
                            flush_buf_wait, flush_spi_cmd + flush_q_block,
                            tx_start_us, (uint32_t)esp_timer_get_time());
#else
    (void)te_ret; (void)te_seq_launch; (void)te_ts_launch;
#endif

    s_cur_spi_cmd_us += flush_spi_cmd;
    s_cur_queue_block_us += flush_q_block;
    s_cur_dma_transfer_us += display_get_last_dma_time_us();
    s_has_in_flight_slice = tx_ok;

    if (s_flush_log_enabled && s_flush_log_count < MAX_FLUSH_LOGS) {
        flush_log_entry_t *e = &s_flush_log[s_flush_log_count++];
        e->flush_id = s_flush_log_count;
        e->x1 = area->x1; e->y1 = area->y1;
        e->x2 = area->x2; e->y2 = area->y2;
        e->w = w; e->h = h;
        e->pixels = (uint32_t)w * h;
        e->spi_cmd_us = flush_spi_cmd;
        e->queue_block_us = flush_q_block;
        e->te_wait_us = flush_te_wait;
        e->buf_wait_us = flush_buf_wait;
    }

    // 4. Release buffer to LVGL via single display_co5300 completion path when ownership enabled
    if (s_wf_ownership_en) {
        if (!tx_ok) {
            (void)display_wait_flush_done();
        }
    } else {
        lv_disp_flush_ready(drv);
    }
}

static lv_indev_t *s_touch_indev = NULL;
static wfs_arb_t s_wfs_arb;
static int s_wfs_buf_lines = 0;
static uint16_t *s_wfs_cache[WFS_TILE_COUNT] = {NULL};
static bool s_wfs_cache_valid[WFS_TILE_COUNT] = {false};
static uint32_t s_wfs_cache_gen[WFS_TILE_COUNT] = {0};
static uint32_t s_wfs_cache_rev[WFS_TILE_COUNT] = {0};
static uint16_t *s_wfs_patch_buf = NULL;
static lv_coord_t s_wfs_widgets_scroll_y = 0;
static lv_coord_t s_wfs_launcher_scroll_y = 0;
static lv_coord_t s_wfs_notif_scroll_y = 0;
static lv_coord_t s_wfs_cache_scroll_y[WFS_TILE_COUNT] = {0};
static volatile bool s_wfs_dirty[WFS_TILE_COUNT] = {true, true, true, true, true};
static const char *s_wfs_dirty_reason[WFS_TILE_COUNT] = {"cold", "cold", "cold", "cold", "cold"};
static uint32_t s_wfs_tile_dep_rev[WFS_TILE_COUNT] = {1, 1, 1, 1, 1};
static uint32_t s_wfs_tile_applied_rev[WFS_TILE_COUNT] = {0, 0, 0, 0, 0};
static volatile bool s_wfs_cc_bright_dirty = false;
static volatile bool s_wfs_cc_other_dirty = false;
static uint8_t s_wfs_last_cc_bri = 0;
static bool s_wfs_last_cc_dnd = false;
static bool s_wfs_last_cc_rtw = true;
static bool s_wfs_last_cc_ble = false;
static int s_wfs_last_cc_soc = -1;
static uint32_t s_wfs_last_home_steps = 0xFFFFFFFFU;
static uint16_t s_wfs_last_home_hr = 0xFFFFU;
static uint8_t  s_wfs_last_home_soc = 0xFFU;
static bool     s_wfs_last_home_ble = false;
static bool     s_wfs_home_deps_init = false;
static uint32_t s_wfs_last_w_steps = 0xFFFFFFFFU;
static uint32_t s_wfs_last_w_goal = 0xFFFFFFFFU;
static uint16_t s_wfs_last_w_hr = 0xFFFFU;
static uint32_t s_wfs_last_notif_gen = 0xFFFFFFFFU;
static wf_scroll_guard_t s_wf_sg;
static volatile bool s_wfs_no_warm = false;
static volatile bool s_wfs_req_diag = false;
static volatile int  s_wf_scroll_req = -1;
static wf_launcher_cache_t s_wf_lc;
static wf_ld_t             s_wf_ld;
static wf_sp_tracker_t     s_wf_lc_prof;
static wf_sp_tracker_t     s_wf_scr_prof[4];
static uint32_t            s_wf_lc_last_age_us = 0;
static uint32_t            s_wf_lc_sum_age_us = 0;
static uint32_t            s_wf_lc_age_cnt = 0;
static uint32_t            s_wf_lc_target_te_seq = 0;
static volatile int        s_wf_lc_req = -1; /* 0=status, 1=off, 2=on, 3=rebuild, 4=direct, 5=sweep */
static volatile uint32_t   s_wf_lc_ack_seq = 0;
static volatile uint32_t   s_wf_scr_ack_seq = 0;
static wf_ld_mode_t        s_wf_lc_mode = WF_LD_MODE_OFF;
static bool                s_wf_lc_visual_applied = false;
static bool                s_wf_lc_pending_fallback = false;
static bool                s_wf_lc_have_snap_spec = false;
static wf_lc_spec_t        s_wf_lc_snap_spec;
static uint32_t            s_wf_lc_content_rev = 1;
static uint32_t            s_wf_lc_layout_rev = 1;
static uint32_t            s_wf_lc_style_rev = 1;
static uint32_t            s_wf_lc_theme_rev = 1;
static int32_t             s_wf_lc_max_scroll_y = 452;

/* Independent opt-in Widgets / Health direct vertical scroll state (default off). */
static wf_launcher_cache_t s_wf_wc;
static wf_ld_t             s_wf_wd;
static wf_sp_tracker_t     s_wf_wc_prof;
static uint32_t            s_wf_wc_target_te_seq = 0;
static volatile int        s_wf_wc_req = -1; /* 0=status, 1=off, 2=direct, 3=rebuild, 4=sweep */
static volatile uint32_t   s_wf_wc_ack_seq = 0;
static wf_ld_mode_t        s_wf_wc_mode = WF_LD_MODE_OFF;
static int32_t             s_wf_wc_max_scroll_y = 452;
static uint32_t            s_wf_wc_last_age_us = 0;
static uint32_t            s_wf_wc_sum_age_us = 0;
static uint32_t            s_wf_wc_age_cnt = 0;

static bool wfwidgets_build_now(void);
static bool wfwidgets_cancel_direct_locked(bool sync_lvgl);
static void wfwidgets_run_sweep(void);
static bool wf_vscroll_render_direct_frame(wf_launcher_cache_t *cache, wf_ld_t *ld,
                                           int32_t max_scroll_y, uint32_t *target_te_seq,
                                           uint32_t *last_age_us, uint32_t *sum_age_us, uint32_t *age_cnt,
                                           int32_t scroll_y, uint32_t sample_ts_us, bool is_drag,
                                           uint32_t *out_done_us, uint32_t *out_f2l_us,
                                           uint32_t *out_te_us, uint32_t *out_ov_us, uint32_t *out_gap_us, bool *out_skip);

static void wflauncher_apply_visual_mode(bool cached);
static bool wflauncher_build_now(void);
static void wflauncher_draw_main_cb(lv_event_t *e);
static void wflauncher_delete_cb(lv_event_t *e);
static bool wflauncher_render_direct_frame(int32_t scroll_y, uint32_t sample_ts_us, bool is_drag,
                                           uint32_t *out_done_us, uint32_t *out_f2l_us,
                                           uint32_t *out_te_us, uint32_t *out_ov_us, uint32_t *out_gap_us, bool *out_skip);
static void wflauncher_run_sweep(void);
static bool wflauncher_cancel_direct_locked(bool sync_lvgl);
static void wflauncher_cancel_direct(bool sync_lvgl);
static const char *wflauncher_mode_name(wf_ld_mode_t m);

#define WFS_SNAP_LOG_CAP 16
typedef struct {
    uint32_t ts_us;
    const char *role;
    const char *reason;
    uint8_t  tile;
    bool     is_patch;
    int16_t  scroll_y;
    uint32_t model_rev;
    uint32_t dep_rev;
    uint32_t applied_rev;
    uint32_t dur_us;
    uint32_t lock_us;
    uint32_t drain_us;
    uint32_t frame_idx;
} wfs_snap_rec_t;
static wfs_snap_rec_t s_wfs_snap_log[WFS_SNAP_LOG_CAP];
static uint32_t s_wfs_snap_seq = 0;

/* Vertical scroll profiler (Widgets=0, Launcher=1, Notif=2, App=3) */
#define WFS_SCR_EV_CAP 64
#define WFS_SCR_STAT_CAP 64
typedef struct {
    uint32_t ts_us;
    uint8_t  owner;
    bool     is_drag;
    int16_t  y;
    int16_t  dy;
    uint32_t spacing_us;
    uint32_t handler_us;
    uint32_t te_wait_us;
    uint32_t age_us;
    uint32_t area_px;
} wf_scr_ev_t;
typedef struct {
    uint32_t count;
    uint32_t drag_cnt;
    uint32_t coast_cnt;
    uint32_t gt_25ms;
    uint32_t gt_33ms;
    uint32_t drag_sp[WFS_SCR_STAT_CAP];
    size_t   drag_sp_n;
    uint32_t coast_sp[WFS_SCR_STAT_CAP];
    size_t   coast_sp_n;
    int16_t  last_y;
    uint32_t last_ts_us;
    bool     has_last;
} wf_scr_owner_stat_t;
static wf_scr_owner_stat_t s_wf_scr_stat[4];
static wf_scr_ev_t s_wf_scr_ev[WFS_SCR_EV_CAP];
static uint32_t s_wf_scr_ev_seq = 0;
static uint32_t s_wf_scr_last_sample_ts = 0;
static bool s_wf_scr_was_pressed = false;
static uint32_t s_wfs_claim_sync_us = 0;
static uint32_t s_wfs_last_drag_frame_idx = 0;
static void wfs_scroll_print_ex(bool dump);
static volatile uint32_t s_wfs_model_rev = 0;
static volatile uint32_t s_wfs_widget_sync_us = 0;
static volatile uint32_t s_wfs_cache_sync_us = 0;
static uint32_t s_wfs_first_frame_rev = 0;
static uint32_t s_wfs_sync_failures = 0;
static uint32_t s_wfs_rendered_frames = 0;

#define WFS_HIST_CAP 8
typedef struct {
    uint32_t seq;
    uint8_t  mode;
    uint8_t  origin;
    uint8_t  target;
    uint8_t  fallback;
    bool     accepted;
    bool     sync_failed;
    int16_t  orig_scroll_y;
    int16_t  tgt_scroll_y;
    uint32_t model_rev;
    uint32_t cc_rev;
    uint32_t rendered_frames;
    uint32_t first_band_us;
    uint32_t done_us;
    uint32_t release_us;
} wfs_gesture_hist_t;
static wfs_gesture_hist_t s_wfs_hist[WFS_HIST_CAP];
static uint32_t s_wfs_hist_seq = 0;
static int s_wfs_hist_cur = -1;

typedef enum {
    WF_RENDER_LVGL = 0,
    WF_RENDER_CACHED = 1,
    WF_RENDER_NATIVE = 2,
    WF_RENDER_HYBRID = 3
} wf_render_mode_t;

static wf_render_mode_t s_wf_render_mode = WF_RENDER_CACHED;
static volatile int s_wf_req_render_mode = -1;
static volatile bool s_wf_req_render_status = false;
static volatile bool s_wf_req_render_bench = false;
static wf_font_t s_wf_font;
static wf_row_bright_cache_t s_wf_bright_cache;
static uint16_t *s_wf_bright_cache_buf = NULL;
static const char *s_wf_last_row_backend = "lvgl_patch";
static uint8_t s_wf_last_route_origin = 0;
static uint8_t s_wf_last_route_target = 0;

static const char *wf_render_mode_name(wf_render_mode_t m) {
    switch (m) {
        case WF_RENDER_LVGL:   return "lvgl";
        case WF_RENDER_CACHED: return "cached";
        case WF_RENDER_NATIVE: return "native";
        case WF_RENDER_HYBRID: return "hybrid";
        default:               return "unknown";
    }
}

static bool wfs_ensure_bright_cache_buf(void) {
    size_t bytes = (size_t)WF_BRIGHT_ROW_W * WF_BRIGHT_ROW_H * sizeof(uint16_t);
    if (!s_wf_bright_cache_buf) {
        s_wf_bright_cache_buf = (uint16_t *)heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM);
        if (s_wf_bright_cache_buf) {
            wf_row_bright_cache_init(&s_wf_bright_cache, s_wf_bright_cache_buf, bytes);
        }
    }
    return (s_wf_bright_cache_buf != NULL);
}
static volatile int s_wfs_req_mode = -1;
static volatile bool s_wfs_req_status = false;
static uint32_t s_wfs_target_seq = 0;
static uint32_t s_wfs_start_faults = 0;

#define WFS_STAT_CAP 128
typedef struct {
    bool active;
    bool is_cached;
    uint32_t first_motion_us;
    uint32_t first_band_us;
    uint32_t release_us;
    uint32_t settle_done_us;
    uint32_t last_update_us;
    uint32_t unique_updates;
    uint32_t stationary_holds;
    uint32_t skipped_targets;
    uint32_t last_sample_age_us;
    uint64_t sum_sample_age_us;
    uint32_t sample_age_cnt;
    uint32_t worst_gap_us;
    uint32_t pipe_frames;
    uint64_t sum_pre_band_us;
    uint64_t sum_te_wait_us;
    uint64_t sum_compose_us;
    uint64_t sum_prev_wait_us;
    uint64_t sum_overlap_us;
    uint64_t sum_dma_dur_us;
    uint32_t max_pre_band_us;
    uint32_t inter_us[WFS_STAT_CAP];
    size_t inter_cnt;
    uint32_t f2l_us[WFS_STAT_CAP];
    size_t f2l_cnt;
    int16_t live_last_scroll_x;
    int16_t live_last_scroll_y;
    bool live_was_pressed;
    bool live_saw_release;
} wfs_drag_stats_t;
static wfs_drag_stats_t s_wfs_stats;
static char s_wfs_last_report[320] = "none";
static char s_wfs_last_pipe[256] = "none";

static uint32_t wfs_pct(const uint32_t *arr, size_t n, int pct) {
    if (!arr || n == 0) return 0;
    uint32_t tmp[WFS_STAT_CAP];
    size_t m = (n > WFS_STAT_CAP) ? WFS_STAT_CAP : n;
    memcpy(tmp, arr, m * sizeof(uint32_t));
    for (size_t i = 1; i < m; i++) {
        uint32_t k = tmp[i];
        size_t j = i;
        while (j > 0 && tmp[j - 1] > k) { tmp[j] = tmp[j - 1]; j--; }
        tmp[j] = k;
    }
    size_t idx = (size_t)(((m - 1) * (size_t)pct) / 100U);
    return tmp[idx];
}

static void wfs_stats_begin(bool is_cached, uint32_t start_us) {
    memset(&s_wfs_stats, 0, sizeof(s_wfs_stats));
    s_wfs_stats.active = true;
    s_wfs_stats.is_cached = is_cached;
    s_wfs_stats.first_motion_us = start_us;
    s_wfs_stats.live_last_scroll_x = ui_main_tileview ? lv_obj_get_scroll_x(ui_main_tileview) : 0;
    s_wfs_stats.live_last_scroll_y = ui_main_tileview ? lv_obj_get_scroll_y(ui_main_tileview) : 0;
}

static void wfs_print_drag_report(const char *outcome) {
    if (!s_wfs_stats.active) return;
    s_wfs_stats.active = false;
    uint32_t ip50 = wfs_pct(s_wfs_stats.inter_us, s_wfs_stats.inter_cnt, 50);
    uint32_t ip95 = wfs_pct(s_wfs_stats.inter_us, s_wfs_stats.inter_cnt, 95);
    uint32_t ip99 = wfs_pct(s_wfs_stats.inter_us, s_wfs_stats.inter_cnt, 99);
    uint32_t fp50 = wfs_pct(s_wfs_stats.f2l_us, s_wfs_stats.f2l_cnt, 50);
    uint32_t fp95 = wfs_pct(s_wfs_stats.f2l_us, s_wfs_stats.f2l_cnt, 95);
    uint32_t fpmax = wfs_pct(s_wfs_stats.f2l_us, s_wfs_stats.f2l_cnt, 100);
    uint32_t mot_to_band = (s_wfs_stats.first_band_us >= s_wfs_stats.first_motion_us && s_wfs_stats.first_band_us > 0)
                           ? (s_wfs_stats.first_band_us - s_wfs_stats.first_motion_us) : 0;
    uint32_t rel_to_live = (s_wfs_stats.settle_done_us >= s_wfs_stats.release_us && s_wfs_stats.release_us > 0)
                           ? (s_wfs_stats.settle_done_us - s_wfs_stats.release_us) : 0;
    uint32_t avg_age = s_wfs_stats.sample_age_cnt ? (uint32_t)(s_wfs_stats.sum_sample_age_us / s_wfs_stats.sample_age_cnt) : 0;
    double dur_s = (s_wfs_stats.settle_done_us > s_wfs_stats.first_motion_us)
                   ? ((double)(s_wfs_stats.settle_done_us - s_wfs_stats.first_motion_us) / 1000000.0) : 0.0;
    double ups = (dur_s > 0.01) ? ((double)s_wfs_stats.unique_updates / dur_s) : 0.0;

    int own = s_wf_ownership_en ? 1 : 0, fresh = 0;
#if WF_FRAME_TRACE
    fresh = s_wf_fresh_edge_en ? 1 : 0;
#endif
    snprintf(s_wfs_last_report, sizeof(s_wfs_last_report),
             "path=%s(%s) own=%d te=%s hits=%lu miss=%lu fb=%s rev=%lu/%lu upd=%.1f/s(n=%lu,hold=%lu) inter=%lu/%lu/%luus f2l=%lu/%lu/%luus gap=%luus age=%luus mot2band=%luus rel2live=%luus skip=%lu",
             s_wfs_stats.is_cached ? "cached" : "live", outcome ? outcome : "done",
             own, s_wfs_stats.is_cached ? "fresh_te" : (fresh ? "fresh_active" : "smart6000"),
             (unsigned long)s_wfs_arb.cache_hits, (unsigned long)s_wfs_arb.cache_misses,
             wfs_fallback_str(s_wfs_arb.last_fallback),
             (unsigned long)dm_get_ui_rev(), (unsigned long)s_wfs_first_frame_rev,
             ups, (unsigned long)s_wfs_stats.unique_updates, (unsigned long)s_wfs_stats.stationary_holds,
             (unsigned long)ip50, (unsigned long)ip95, (unsigned long)ip99,
             (unsigned long)fp50, (unsigned long)fp95, (unsigned long)fpmax, (unsigned long)s_wfs_stats.worst_gap_us,
             (unsigned long)avg_age, (unsigned long)mot_to_band, (unsigned long)rel_to_live,
             (unsigned long)s_wfs_stats.skipped_targets);
    if (s_wfs_stats.pipe_frames > 0) {
        uint32_t pf = s_wfs_stats.pipe_frames;
        snprintf(s_wfs_last_pipe, sizeof(s_wfs_last_pipe),
                 "pf=%lu pre=%luus(max=%luus) te=%luus compose=%luus prev_wait=%luus overlap=%luus dma_dur=%luus true_gap_max=%luus",
                 (unsigned long)pf,
                 (unsigned long)(s_wfs_stats.sum_pre_band_us / pf),
                 (unsigned long)s_wfs_stats.max_pre_band_us,
                 (unsigned long)(s_wfs_stats.sum_te_wait_us / pf),
                 (unsigned long)(s_wfs_stats.sum_compose_us / pf),
                 (unsigned long)(s_wfs_stats.sum_prev_wait_us / pf),
                 (unsigned long)(s_wfs_stats.sum_overlap_us / pf),
                 (unsigned long)(s_wfs_stats.sum_dma_dur_us / pf),
                 (unsigned long)s_wfs_stats.worst_gap_us);
    }
    printf("[WFSWIPE][DRAG] %s\n", s_wfs_last_report);
    if (s_wfs_stats.pipe_frames > 0) {
        printf("[WFSWIPE][PIPE] %s\n", s_wfs_last_pipe);
    }
    fflush(stdout);
}

static bool wfs_ensure_caches(void) {
    size_t img_bytes = (size_t)LCD_W * LCD_H * sizeof(uint16_t);
    for (int i = 0; i < WFS_TILE_COUNT; i++) {
        if (!s_wfs_cache[i]) s_wfs_cache[i] = (uint16_t *)heap_caps_malloc(img_bytes, MALLOC_CAP_SPIRAM);
        if (!s_wfs_cache[i]) return false;
    }
    if (!s_wfs_patch_buf) {
        s_wfs_patch_buf = (uint16_t *)heap_caps_malloc((size_t)LCD_W * 60U * sizeof(uint16_t), MALLOC_CAP_SPIRAM);
    }
    return true;
}

static void wfs_free_caches(void) {
    for (int i = 0; i < WFS_TILE_COUNT; i++) {
        if (s_wfs_cache[i]) { free(s_wfs_cache[i]); s_wfs_cache[i] = NULL; }
        s_wfs_cache_valid[i] = false;
        s_wfs_cache_rev[i] = 0;
    }
    if (s_wfs_patch_buf) { free(s_wfs_patch_buf); s_wfs_patch_buf = NULL; }
}

static void wfs_mark_tile_dirty(wfs_tile_t t, const char *reason) {
    if (t >= WFS_TILE_COUNT) return;
    s_wfs_dirty[t] = true;
    s_wfs_dirty_reason[t] = reason ? reason : "dirty";
    s_wfs_tile_dep_rev[t]++;
}

static void wfs_record_snap(const char *role, wfs_tile_t tile, const char *reason,
                            bool is_patch, int16_t scroll_y, uint32_t model_rev,
                            uint32_t dep_rev, uint32_t applied_rev,
                            uint32_t dur_us, uint32_t lock_us, uint32_t drain_us,
                            uint32_t frame_idx) {
    uint32_t idx = s_wfs_snap_seq % WFS_SNAP_LOG_CAP;
    s_wfs_snap_seq++;
    wfs_snap_rec_t *r = &s_wfs_snap_log[idx];
    r->ts_us = (uint32_t)esp_timer_get_time();
    r->role = role ? role : "?";
    r->reason = reason ? reason : "?";
    r->tile = (uint8_t)tile;
    r->is_patch = is_patch;
    r->scroll_y = scroll_y;
    r->model_rev = model_rev;
    r->dep_rev = dep_rev;
    r->applied_rev = applied_rev;
    r->dur_us = dur_us;
    r->lock_us = lock_us;
    r->drain_us = drain_us;
    r->frame_idx = frame_idx;
}

void ui_swipe_on_model_refresh(uint32_t rev) {
    s_wfs_model_rev = rev;
    s_wfs_widget_sync_us = (uint32_t)esp_timer_get_time();

    uint32_t steps = dm_get_steps();
    uint32_t goal = dm_get_steps_goal();
    uint16_t hr = dm_get_hr_bpm();
    uint8_t  bri = dm_get_brightness_pct();
    bool     dnd = dm_get_dnd_en();
    bool     rtw = dm_get_raise_to_wake_en();
    bool     ble = dm_get_ble_connected();
    int      soc_s = (int)(dm_get_soc_pct() + 0.5f) * (dm_get_is_charging() ? 1 : -1);
    uint8_t  soc_u = (uint8_t)(dm_get_soc_pct() + 0.5f);
    uint32_t ngen = dm_notif_generation();

    if (!s_wfs_home_deps_init || steps != s_wfs_last_home_steps || hr != s_wfs_last_home_hr ||
        soc_u != s_wfs_last_home_soc || ble != s_wfs_last_home_ble) {
        s_wfs_home_deps_init = true;
        s_wfs_last_home_steps = steps;
        s_wfs_last_home_hr = hr;
        s_wfs_last_home_soc = soc_u;
        s_wfs_last_home_ble = ble;
        wfs_mark_tile_dirty(WFS_TILE_HOME, "home_dep");
    }
    if (steps != s_wfs_last_w_steps || goal != s_wfs_last_w_goal || hr != s_wfs_last_w_hr) {
        s_wfs_last_w_steps = steps;
        s_wfs_last_w_goal = goal;
        s_wfs_last_w_hr = hr;
        wfs_mark_tile_dirty(WFS_TILE_WIDGETS, "widget_dep");
    }
    if (ngen != s_wfs_last_notif_gen) {
        s_wfs_last_notif_gen = ngen;
        wfs_mark_tile_dirty(WFS_TILE_NOTIF, "notif_gen");
    }
    if (bri != s_wfs_last_cc_bri) {
        s_wfs_last_cc_bri = bri;
        s_wfs_cc_bright_dirty = true;
        wfs_mark_tile_dirty(WFS_TILE_CC, "cc_bri");
    }
    if (dnd != s_wfs_last_cc_dnd || rtw != s_wfs_last_cc_rtw || ble != s_wfs_last_cc_ble || soc_s != s_wfs_last_cc_soc) {
        s_wfs_last_cc_dnd = dnd;
        s_wfs_last_cc_rtw = rtw;
        s_wfs_last_cc_ble = ble;
        s_wfs_last_cc_soc = soc_s;
        s_wfs_cc_other_dirty = true;
        wfs_mark_tile_dirty(WFS_TILE_CC, "cc_other");
    }
}

static bool wfs_patch_cc_bright_row(void) {
    if (!ui_tile_cc_obj || !s_wfs_cache[WFS_TILE_CC] || !s_wfs_cache_valid[WFS_TILE_CC] || !s_wfs_patch_buf) {
        return false;
    }
    const int16_t row_y = 56;
    const int16_t row_h = 52;
    size_t row_bytes = (size_t)LCD_W * (size_t)row_h * sizeof(uint16_t);
    lv_obj_update_layout(ui_tile_cc_obj);
    lv_area_t obj_area;
    lv_obj_get_coords(ui_tile_cc_obj, &obj_area);
    lv_area_t patch_area = {
        .x1 = obj_area.x1,
        .y1 = (lv_coord_t)(obj_area.y1 + row_y),
        .x2 = (lv_coord_t)(obj_area.x1 + LCD_W - 1),
        .y2 = (lv_coord_t)(obj_area.y1 + row_y + row_h - 1)
    };
    memset(s_wfs_patch_buf, 0x00, row_bytes);

    lv_disp_t *obj_disp = lv_obj_get_disp(ui_tile_cc_obj);
    if (!obj_disp || !obj_disp->driver) return false;
    lv_disp_drv_t drv;
    lv_disp_drv_init(&drv);
    drv.hor_res = lv_disp_get_hor_res(obj_disp);
    drv.ver_res = lv_disp_get_ver_res(obj_disp);
    lv_disp_drv_use_generic_set_px_cb(&drv, LV_IMG_CF_TRUE_COLOR);

    lv_disp_t fake_disp;
    memset(&fake_disp, 0, sizeof(fake_disp));
    fake_disp.driver = &drv;

    lv_draw_ctx_t *draw_ctx = lv_mem_alloc(obj_disp->driver->draw_ctx_size);
    if (!draw_ctx) return false;
    obj_disp->driver->draw_ctx_init(fake_disp.driver, draw_ctx);
    fake_disp.driver->draw_ctx = draw_ctx;
    draw_ctx->clip_area = &patch_area;
    draw_ctx->buf_area = &patch_area;
    draw_ctx->buf = (void *)s_wfs_patch_buf;
    drv.draw_ctx = draw_ctx;

    lv_disp_t *refr_ori = _lv_refr_get_disp_refreshing();
    uint32_t rev_snap = dm_get_ui_rev();
    uint32_t dep_snap = s_wfs_tile_dep_rev[WFS_TILE_CC];
    _lv_refr_set_disp_refreshing(&fake_disp);
    lv_obj_redraw(draw_ctx, ui_tile_cc_obj);
    _lv_refr_set_disp_refreshing(refr_ori);

    obj_disp->driver->draw_ctx_deinit(fake_disp.driver, draw_ctx);
    lv_mem_free(draw_ctx);

    memcpy(s_wfs_cache[WFS_TILE_CC] + (size_t)row_y * LCD_W, s_wfs_patch_buf, row_bytes);
    s_wfs_cache_rev[WFS_TILE_CC] = rev_snap;
    s_wfs_tile_applied_rev[WFS_TILE_CC] = dep_snap;
    s_wfs_cache_gen[WFS_TILE_CC]++;
    s_wfs_cache_scroll_y[WFS_TILE_CC] = 0;
    s_wfs_cache_sync_us = (uint32_t)esp_timer_get_time();
    if (s_wfs_tile_dep_rev[WFS_TILE_CC] == dep_snap) {
        s_wfs_cc_bright_dirty = false;
        if (!s_wfs_cc_other_dirty) {
            s_wfs_dirty[WFS_TILE_CC] = false;
            s_wfs_dirty_reason[WFS_TILE_CC] = "clean";
        }
    }
    return true;
}

static lv_obj_t *wfs_tile_obj(wfs_tile_t t);

static lv_coord_t wfs_tile_scroll_y(wfs_tile_t tile) {
    switch (tile) {
        case WFS_TILE_WIDGETS:  return ui_tile_widgets_obj ? lv_obj_get_scroll_y(ui_tile_widgets_obj) : 0;
        case WFS_TILE_LAUNCHER: return ui_tile_launcher_obj ? lv_obj_get_scroll_y(ui_tile_launcher_obj) : 0;
        case WFS_TILE_NOTIF: {
            lv_obj_t *sc = ui_notif_get_scroll_obj();
            return sc ? lv_obj_get_scroll_y(sc) : 0;
        }
        default: return 0;
    }
}

static int wfs_sg_slot_for_tile(wfs_tile_t tile) {
    if (tile == WFS_TILE_WIDGETS) return 0;
    if (tile == WFS_TILE_LAUNCHER) return 1;
    if (tile == WFS_TILE_NOTIF) return 2;
    return -1;
}

static void wfs_tile_scroll_event_cb(lv_event_t *e) {
    wfs_tile_t tile = (wfs_tile_t)(uintptr_t)lv_event_get_user_data(e);
    if (tile >= WFS_TILE_COUNT) return;
    lv_event_code_t code = lv_event_get_code(e);
    int slot = wfs_sg_slot_for_tile(tile);
    uint32_t now_us = (uint32_t)esp_timer_get_time();
    if (code == LV_EVENT_DELETE) {
        if (slot >= 0) wf_sg_reset_slot(&s_wf_sg, slot);
        return;
    }
    lv_coord_t sy = wfs_tile_scroll_y(tile);
    if (code == LV_EVENT_SCROLL_BEGIN) {
        if (slot >= 0) wf_sg_on_scroll_begin(&s_wf_sg, slot, sy, now_us);
    } else if (code == LV_EVENT_SCROLL_END) {
        if (slot >= 0) wf_sg_on_scroll_end(&s_wf_sg, slot, sy, now_us);
    } else {
        if (slot >= 0) wf_sg_on_scroll(&s_wf_sg, slot, sy, now_us);
    }
    if (tile == WFS_TILE_WIDGETS) s_wfs_widgets_scroll_y = sy;
    else if (tile == WFS_TILE_LAUNCHER) s_wfs_launcher_scroll_y = sy;
    else if (tile == WFS_TILE_NOTIF) s_wfs_notif_scroll_y = sy;
    if (sy != s_wfs_cache_scroll_y[tile]) {
        wfs_mark_tile_dirty(tile, "scroll");
    }
}

static bool wfs_sync_tile_cache_ex(wfs_tile_t tile, const char *role, uint32_t lock_us, uint32_t frame_idx) {
    if (tile >= WFS_TILE_COUNT) return false;
    lv_obj_t *obj = wfs_tile_obj(tile);
    if (!obj || !s_wfs_cache[tile]) return false;

    uint32_t t0 = (uint32_t)esp_timer_get_time();
    uint32_t rev_snap = dm_get_ui_rev();
    uint32_t dep_snap = s_wfs_tile_dep_rev[tile];
    lv_coord_t sy_snap = wfs_tile_scroll_y(tile);
    const char *reason = s_wfs_cache_valid[tile] ? s_wfs_dirty_reason[tile] : "cold";

    if (tile == WFS_TILE_CC && s_wfs_cache_valid[tile] && s_wfs_cc_bright_dirty && !s_wfs_cc_other_dirty &&
        s_wfs_cache_scroll_y[tile] == 0) {
        if (wfs_patch_cc_bright_row()) {
            uint32_t dur = (uint32_t)esp_timer_get_time() - t0;
            wfs_record_snap(role, tile, "cc_bri", true, (int16_t)sy_snap, rev_snap,
                            dep_snap, s_wfs_tile_applied_rev[tile], dur, lock_us, 0, frame_idx);
            return true;
        }
    }

    size_t img_bytes = (size_t)LCD_W * LCD_H * sizeof(uint16_t);
    lv_img_dsc_t dsc;
    if (lv_snapshot_take_to_buf(obj, LV_IMG_CF_TRUE_COLOR, &dsc, s_wfs_cache[tile], img_bytes) == LV_RES_OK) {
        uint32_t dur = (uint32_t)esp_timer_get_time() - t0;
        s_wfs_cache_valid[tile] = true;
        s_wfs_cache_rev[tile] = rev_snap;
        s_wfs_tile_applied_rev[tile] = dep_snap;
        s_wfs_cache_gen[tile]++;
        s_wfs_cache_scroll_y[tile] = sy_snap;
        s_wfs_cache_sync_us = (uint32_t)esp_timer_get_time();
        if (s_wfs_tile_dep_rev[tile] == dep_snap && wfs_tile_scroll_y(tile) == sy_snap) {
            s_wfs_dirty[tile] = false;
            s_wfs_dirty_reason[tile] = "clean";
            if (tile == WFS_TILE_CC) {
                s_wfs_cc_bright_dirty = false;
                s_wfs_cc_other_dirty = false;
            }
        } else {
            s_wfs_dirty[tile] = true;
        }
        wfs_record_snap(role, tile, reason, false, (int16_t)sy_snap, rev_snap,
                        dep_snap, s_wfs_tile_applied_rev[tile], dur, lock_us, 0, frame_idx);
        return true;
    }
    return false;
}

static lv_obj_t *wfs_tile_obj(wfs_tile_t t) {
    switch (t) {
        case WFS_TILE_HOME:     return ui_tile_home_obj;
        case WFS_TILE_WIDGETS:  return ui_tile_widgets_obj;
        case WFS_TILE_LAUNCHER: return ui_tile_launcher_obj;
        case WFS_TILE_NOTIF:    return ui_tile_notif_obj;
        case WFS_TILE_CC:       return ui_tile_cc_obj;
        default:                return NULL;
    }
}

static wfs_tile_t wfs_active_tile(void) {
    if (!ui_main_tileview) return WFS_TILE_INVALID;
    lv_obj_t *act = lv_tileview_get_tile_act(ui_main_tileview);
    for (int i = 0; i < WFS_TILE_COUNT; i++) {
        if (act == wfs_tile_obj((wfs_tile_t)i)) return (wfs_tile_t)i;
    }
    return WFS_TILE_INVALID;
}

static uint8_t wfs_caches_mask(void) {
    uint8_t m = 0;
    for (int i = 0; i < WFS_TILE_COUNT; i++) {
        if (s_wfs_cache[i] && s_wfs_cache_valid[i]) m |= (uint8_t)(1U << i);
    }
    return m;
}

static bool wfs_is_screen_transition_active(void) {
    lv_disp_t *d = lv_disp_get_default();
    return (d && d->prev_scr != NULL);
}

static bool wfs_tile_needs_sync(wfs_tile_t t, uint32_t cur_rev, bool allow_native_cc_bri_only) {
    (void)cur_rev;
    if (t >= WFS_TILE_COUNT) return true;
    if (!s_wfs_cache[t] || !s_wfs_cache_valid[t]) return true;
    lv_coord_t sy = wfs_tile_scroll_y(t);
    if (sy != s_wfs_cache_scroll_y[t]) {
        wfs_mark_tile_dirty(t, "scroll");
        return true;
    }
    if (allow_native_cc_bri_only && t == WFS_TILE_CC && !s_wfs_cc_other_dirty) {
        return false;
    }
    return (s_wfs_dirty[t] || s_wfs_tile_applied_rev[t] != s_wfs_tile_dep_rev[t]);
}

static bool wfs_is_gesture_eligible(void) {
    if (s_display_sleeping || s_call_popup_show || ui_apps_is_open()) return false;
    if (!ui_scr_main || lv_scr_act() != ui_scr_main) return false;
    if (wfs_is_screen_transition_active()) return false;
    if (!ui_main_tileview || lv_obj_is_scrolling(ui_main_tileview)) return false;
    if (lv_anim_get(ui_main_tileview, NULL) != NULL) return false;
    lv_obj_t *act_obj = lv_indev_get_obj_act();
    if (act_obj && act_obj == ui_cc_bright_slider) return false;
    return true;
}

static void wfs_warm_caches_if_idle(void) {
    if (s_wfs_no_warm) return;
    if (s_wfs_arb.mode != WFS_MODE_CACHED || s_wfs_arb.state != WFS_IDLE) return;
    if (!lvgl_ready || s_display_sleeping || ui_apps_is_open() || !ui_scr_main || lv_scr_act() != ui_scr_main) return;
    if (wfs_is_screen_transition_active() || !ui_tile_home_obj || !ui_tile_widgets_obj) return;
    if (ui_main_tileview && (lv_obj_is_scrolling(ui_main_tileview) || lv_anim_get(ui_main_tileview, NULL) != NULL)) return;

    lv_obj_t *notif_sc = ui_notif_get_scroll_obj();
    bool child_scr = (ui_tile_widgets_obj && lv_obj_is_scrolling(ui_tile_widgets_obj)) ||
                     (ui_tile_launcher_obj && lv_obj_is_scrolling(ui_tile_launcher_obj)) ||
                     (notif_sc && lv_obj_is_scrolling(notif_sc));
    bool child_anim = (ui_tile_widgets_obj && lv_anim_get(ui_tile_widgets_obj, NULL) != NULL) ||
                      (ui_tile_launcher_obj && lv_anim_get(ui_tile_launcher_obj, NULL) != NULL) ||
                      (notif_sc && lv_anim_get(notif_sc, NULL) != NULL);
    if (!wf_sg_can_warm(&s_wf_sg, (uint32_t)esp_timer_get_time(), WF_SG_DEFAULT_SETTLE_US, child_scr, child_anim)) {
        return;
    }
    if (!wfs_ensure_caches()) return;

    wfs_tile_t act = wfs_active_tile();
    wfs_tile_t order[WFS_TILE_COUNT] = {
        WFS_TILE_HOME, WFS_TILE_WIDGETS, WFS_TILE_LAUNCHER, WFS_TILE_NOTIF, WFS_TILE_CC
    };
    if (act < WFS_TILE_COUNT && act != WFS_TILE_HOME) {
        order[0] = act;
        order[1] = WFS_TILE_HOME;
        int pos = 2;
        for (int i = 0; i < WFS_TILE_COUNT; i++) {
            if ((wfs_tile_t)i != act && (wfs_tile_t)i != WFS_TILE_HOME && pos < WFS_TILE_COUNT) {
                order[pos++] = (wfs_tile_t)i;
            }
        }
    }

    uint32_t cur_rev = dm_get_ui_rev();
    for (int i = 0; i < WFS_TILE_COUNT; i++) {
        wfs_tile_t t = order[i];
        lv_obj_t *obj = wfs_tile_obj(t);
        if (obj && wfs_tile_needs_sync(t, cur_rev, false)) {
            wfs_sync_tile_cache_ex(t, "warm", 0, 0);
            break; // Warm 1 tile per idle pass
        }
    }
}

static bool wfs_abort_cached_sync_fail(void) {
    s_wfs_sync_failures++;
    if (s_wfs_hist_cur >= 0) {
        s_wfs_hist[s_wfs_hist_cur].sync_failed = true;
        s_wfs_hist[s_wfs_hist_cur].fallback = WFS_FB_CACHE_NOT_READY;
    }
    wfs_tile_t restore_tile = WFS_TILE_HOME;
    uint8_t rc = 1, rr = 1;
    wfs_arb_abort(&s_wfs_arb, WFS_FB_CACHE_NOT_READY, &restore_tile);
    wfs_tile_col_row(restore_tile, &rc, &rr);
    display_wait_flush_done();
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        if (ui_main_tileview && !ui_apps_is_open()) {
            lv_obj_set_tile_id(ui_main_tileview, rc, rr, LV_ANIM_OFF);
            if (rr == 1) cur_h_tile_idx = rc;
        }
        if (ui_scr_main) lv_obj_invalidate(ui_scr_main);
        xSemaphoreGive(lvgl_mutex);
    }
    s_wfs_stats.settle_done_us = (uint32_t)esp_timer_get_time();
    wfs_print_drag_report("sync_fail");
    return false;
}

static void wfs_render_band_frame(int16_t disp_px, uint32_t sample_ts_us) {
    if (!buf1 || !buf2 || s_wfs_buf_lines <= 0) return;
    wfs_tile_t ot = s_wfs_arb.origin_tile;
    wfs_tile_t tt = s_wfs_arb.target_tile;
    if (ot >= WFS_TILE_COUNT || tt >= WFS_TILE_COUNT) return;
    s_wf_last_route_origin = (uint8_t)ot;
    s_wf_last_route_target = (uint8_t)tt;

    uint32_t t_pre0 = (uint32_t)esp_timer_get_time();
    s_wdt_disp_px = disp_px;
    s_lvgl_stage = 3;
    uint32_t cur_rev = dm_get_ui_rev();
    uint8_t frame_bri = dm_get_brightness_pct();
    bool use_native_row = ((s_wf_render_mode == WF_RENDER_NATIVE || s_wf_render_mode == WF_RENDER_HYBRID) &&
                           (ot == WFS_TILE_CC || tt == WFS_TILE_CC));

    bool need_ot = wfs_tile_needs_sync(ot, cur_rev, use_native_row);
    bool need_tt = wfs_tile_needs_sync(tt, cur_rev, use_native_row);
    if (need_ot || need_tt) {
        uint32_t t_lk0 = (uint32_t)esp_timer_get_time();
        if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(5)) != pdTRUE) {
            (void)wfs_abort_cached_sync_fail();
            return;
        }
        uint32_t lock_us = (uint32_t)esp_timer_get_time() - t_lk0;
        cur_rev = dm_get_ui_rev();
        frame_bri = dm_get_brightness_pct();
        bool ok = true;
        if (need_ot) ok = wfs_sync_tile_cache_ex(ot, "prep", lock_us, s_wfs_last_drag_frame_idx);
        if (ok && need_tt) ok = wfs_sync_tile_cache_ex(tt, "prep", lock_us, s_wfs_last_drag_frame_idx);
        xSemaphoreGive(lvgl_mutex);
        if (!ok) {
            (void)wfs_abort_cached_sync_fail();
            return;
        }
    }
    s_wfs_last_drag_frame_idx++;

    if (s_wfs_stats.first_band_us == 0) {
        s_wfs_first_frame_rev = use_native_row ? cur_rev : s_wfs_cache_rev[tt];
    }
    const uint16_t *src = s_wfs_cache[ot];
    const uint16_t *nxt = s_wfs_cache[tt];
    if (!src || !nxt) return;

    int16_t cc_ty = 0;
    if (use_native_row) {
        if (ot == WFS_TILE_HOME && tt == WFS_TILE_CC) cc_ty = (int16_t)(LCD_H - disp_px);
        else if (ot == WFS_TILE_CC && tt == WFS_TILE_HOME) cc_ty = (int16_t)disp_px;
        s_wf_last_row_backend = (s_wf_render_mode == WF_RENDER_HYBRID) ? "native_hybrid" : "native_live";
    } else {
        s_wf_last_row_backend = "lvgl_patch";
    }

    /* Drain any prior transfer before waiting for fresh TE */
    s_lvgl_stage = 4;
    if (!display_wait_flush_done()) {
        (void)wfs_abort_cached_sync_fail();
        return;
    }
    uint32_t pre_band_us = (uint32_t)esp_timer_get_time() - t_pre0;

    s_lvgl_stage = 5;
    uint32_t t_te0 = (uint32_t)esp_timer_get_time();
    uint32_t cur_seq = 0, cur_ts = 0;
    if (display_wait_fresh_te(&cur_seq, &cur_ts, 22)) {
        if (s_wfs_target_seq != 0 && (int32_t)(cur_seq - s_wfs_target_seq) > 0) {
            s_wfs_stats.skipped_targets += (uint32_t)(cur_seq - s_wfs_target_seq);
        }
        s_wfs_target_seq = cur_seq + 1U;
    }
    uint32_t te_wait_us = (uint32_t)esp_timer_get_time() - t_te0;

    wf_motion mot = (wf_motion)s_wfs_arb.dir;

    const int band_lines = s_wfs_buf_lines;
    const int num_bands = (LCD_H + band_lines - 1) / band_lines;
    uint32_t f_start = 0;
    uint32_t prev_submit_end_us = 0;
    uint32_t prev_spi_done_us = 0;
    uint32_t sum_compose_us = 0;
    uint32_t sum_prev_wait_us = 0;
    uint32_t sum_overlap_us = 0;
    uint32_t sum_dma_dur_us = 0;

    for (int b = 0; b < num_bands; b++) {
        s_wdt_band_idx = (uint8_t)b;
        s_lvgl_stage = 6;
        /* 1. Acquire an available DMA buffer */
        int buf_id = b & 1;
        uint16_t *dst = (uint16_t *)(buf_id == 0 ? buf1 : buf2);
        while (display_buf_get_state(buf_id) == DISP_BUF_QUEUED) {
            if (!display_wait_flush_done()) {
                (void)wfs_abort_cached_sync_fail();
                return;
            }
        }
        s_lvgl_stage = 7;
        /* 2. Compose current band into free buffer (overlaps DMA of band b-1) */
        uint32_t t_c0 = (uint32_t)esp_timer_get_time();
        int y = b * band_lines;
        int rows = (y + band_lines <= LCD_H) ? band_lines : (LCD_H - y);
        wf_slide_band(dst, (size_t)LCD_W * band_lines, src, nxt, mot, (unsigned)disp_px, (unsigned)y, (unsigned)rows);
        if (use_native_row) {
            wf_surface_t bsurf;
            if (wf_surface_init(&bsurf, dst, (size_t)LCD_W * band_lines * sizeof(uint16_t),
                                LCD_W, (int16_t)rows, LCD_W, WF_PX_RGB565_BE_SWAP, (int16_t)y)) {
                wf_row_bright_state_t rst = {
                    .brightness_pct = frame_bri,
                    .rev = cur_rev,
                    .translate_x = 0,
                    .translate_y = cc_ty
                };
                wf_row_bright_render(&bsurf, &s_wf_font, &rst, &s_wf_bright_cache,
                                     (s_wf_render_mode == WF_RENDER_HYBRID));
            }
        }
        uint32_t t_c1 = (uint32_t)esp_timer_get_time();
        sum_compose_us += (t_c1 - t_c0);

        /* 3. Reap previous transfer before issuing next panel window / SPI sequence */
        if (b > 0) {
            s_lvgl_stage = 8;
            uint32_t t_w0 = t_c1;
            if (!display_wait_flush_done()) {
                (void)wfs_abort_cached_sync_fail();
                return;
            }
            uint32_t t_w1 = (uint32_t)esp_timer_get_time();
            sum_prev_wait_us += (t_w1 - t_w0);
            uint32_t done_us = 0, dur_us = 0;
            if (display_get_last_tx_completion(&done_us, &dur_us)) {
                prev_spi_done_us = done_us;
                sum_dma_dur_us += dur_us;
                uint32_t ov_start = ((int32_t)(t_c0 - prev_submit_end_us) > 0) ? t_c0 : prev_submit_end_us;
                uint32_t ov_end = ((int32_t)(t_c1 - prev_spi_done_us) < 0) ? t_c1 : prev_spi_done_us;
                if ((int32_t)(ov_end - ov_start) > 0) {
                    sum_overlap_us += (ov_end - ov_start);
                }
            }
        }

        /* 4. Submit current band asynchronously (NO post-submit wait) */
        s_lvgl_stage = 9;
        uint32_t t_tx = (uint32_t)esp_timer_get_time();
        if (b == 0) {
            f_start = t_tx;
            if (s_wfs_stats.first_band_us == 0) s_wfs_stats.first_band_us = t_tx;
            if (sample_ts_us > 0 && (int32_t)(t_tx - sample_ts_us) >= 0) {
                uint32_t age = t_tx - sample_ts_us;
                s_wfs_stats.last_sample_age_us = age;
                s_wfs_stats.sum_sample_age_us += age;
                s_wfs_stats.sample_age_cnt++;
            }
        } else if (prev_spi_done_us > 0 && (int32_t)(t_tx - prev_spi_done_us) >= 0) {
            uint32_t gap = t_tx - prev_spi_done_us;
            if (gap > s_wfs_stats.worst_gap_us) s_wfs_stats.worst_gap_us = gap;
        }
        if (!display_draw_bitmap_async_tagged(0, (int16_t)y, dst, LCD_W, (int16_t)rows,
                                              WF_NON_LVGL_RID, (uint16_t)b, (b == num_bands - 1))) {
            (void)wfs_abort_cached_sync_fail();
            return;
        }
        prev_submit_end_us = (uint32_t)esp_timer_get_time();
        /* 5. Immediately begin composing next band into alternate free buffer */
    }

    /* 6. Drain final outstanding transfer after the loop */
    s_lvgl_stage = 10;
    if (!display_wait_flush_done()) {
        (void)wfs_abort_cached_sync_fail();
        return;
    }
    uint32_t last_done_us = 0, last_dur_us = 0;
    uint32_t f_done = (uint32_t)esp_timer_get_time();
    if (display_get_last_tx_completion(&last_done_us, &last_dur_us)) {
        f_done = last_done_us;
        sum_dma_dur_us += last_dur_us;
    }

    s_wfs_stats.pipe_frames++;
    s_wfs_stats.sum_pre_band_us += pre_band_us;
    if (pre_band_us > s_wfs_stats.max_pre_band_us) s_wfs_stats.max_pre_band_us = pre_band_us;
    s_wfs_stats.sum_te_wait_us += te_wait_us;
    s_wfs_stats.sum_compose_us += sum_compose_us;
    s_wfs_stats.sum_prev_wait_us += sum_prev_wait_us;
    s_wfs_stats.sum_overlap_us += sum_overlap_us;
    s_wfs_stats.sum_dma_dur_us += sum_dma_dur_us;

    s_wfs_rendered_frames++;
    if (s_wfs_hist_cur >= 0) {
        s_wfs_hist[s_wfs_hist_cur].rendered_frames++;
        if (s_wfs_hist[s_wfs_hist_cur].first_band_us == 0) s_wfs_hist[s_wfs_hist_cur].first_band_us = f_start;
        s_wfs_hist[s_wfs_hist_cur].done_us = f_done;
    }
    if (s_wfs_stats.f2l_cnt < WFS_STAT_CAP && f_start > 0 && (int32_t)(f_done - f_start) >= 0) {
        s_wfs_stats.f2l_us[s_wfs_stats.f2l_cnt++] = (f_done - f_start);
    }
    s_wfs_stats.unique_updates++;
    if (s_wfs_stats.last_update_us > 0 && s_wfs_stats.inter_cnt < WFS_STAT_CAP && (int32_t)(f_done - s_wfs_stats.last_update_us) >= 0) {
        s_wfs_stats.inter_us[s_wfs_stats.inter_cnt++] = (f_done - s_wfs_stats.last_update_us);
    }
    s_wfs_stats.last_update_us = f_done;
}

static void my_touch_read_cb(lv_indev_drv_t *indev_drv, lv_indev_data_t *data) {
    (void)indev_drv;
    uint16_t tx = 0, ty = 0;
    uint32_t sample_ts_us = 0;
    bool pressed = touch_read_ts(&tx, &ty, &sample_ts_us);
    wf_sg_on_touch(&s_wf_sg, pressed, sample_ts_us);
    s_wf_scr_was_pressed = pressed;
    s_wf_scr_last_sample_ts = sample_ts_us;
    if (!ui_scr_main || lv_scr_act() != ui_scr_main) {
        wf_sg_on_screen_change(&s_wf_sg);
    }
    data->point.x = (lv_coord_t)tx;
    data->point.y = (lv_coord_t)ty;
    if (ui_gesture_process_touch(pressed, (lv_coord_t)tx, (lv_coord_t)ty)) {
        wfs_arb_abort(&s_wfs_arb, WFS_FB_INELIGIBLE_SCREEN, NULL);
        data->state = LV_INDEV_STATE_REL;
        return;
    }

    if (s_wfs_arb.mode == WFS_MODE_CACHED) {
        bool was_p = s_wfs_arb.was_pressed;
        bool eligible = wfs_is_gesture_eligible();
        wfs_tile_t active_tile = wfs_active_tile();
        bool notif_bottom = ui_notif_at_bottom();
        uint8_t cmask = wfs_caches_mask();
        bool cancel_lvgl = false;
        if (!was_p && pressed) {
            int idx = (int)(s_wfs_hist_seq % WFS_HIST_CAP);
            s_wfs_hist_seq++;
            s_wfs_hist_cur = idx;
            memset(&s_wfs_hist[idx], 0, sizeof(s_wfs_hist[idx]));
            s_wfs_hist[idx].seq = s_wfs_hist_seq;
            s_wfs_hist[idx].mode = (uint8_t)s_wf_render_mode;
            s_wfs_hist[idx].origin = (uint8_t)active_tile;
            s_wfs_hist[idx].orig_scroll_y = (int16_t)wfs_tile_scroll_y(active_tile);
            s_wfs_hist[idx].model_rev = dm_get_ui_rev();
            s_wfs_hist[idx].cc_rev = s_wfs_cache_rev[WFS_TILE_CC];
        }
        bool claimed = wfs_arb_on_touch(&s_wfs_arb, pressed, (int16_t)tx, (int16_t)ty, sample_ts_us,
                                        eligible, active_tile, notif_bottom, cmask, &cancel_lvgl);
        if (s_wfs_hist_cur >= 0) {
            s_wfs_hist[s_wfs_hist_cur].fallback = (uint8_t)s_wfs_arb.last_fallback;
        }
        if (claimed) {
            if (cancel_lvgl) {
                uint32_t cur_rev = dm_get_ui_rev();
                bool use_native_row = ((s_wf_render_mode == WF_RENDER_NATIVE || s_wf_render_mode == WF_RENDER_HYBRID) &&
                                       (s_wfs_arb.origin_tile == WFS_TILE_CC || s_wfs_arb.target_tile == WFS_TILE_CC));
                bool pair_ok = true;
                uint32_t t_cl0 = (uint32_t)esp_timer_get_time();
                if (wfs_tile_needs_sync(s_wfs_arb.origin_tile, cur_rev, use_native_row)) {
                    pair_ok = wfs_sync_tile_cache_ex(s_wfs_arb.origin_tile, "claim", 0, 0);
                }
                if (pair_ok && wfs_tile_needs_sync(s_wfs_arb.target_tile, cur_rev, use_native_row)) {
                    pair_ok = wfs_sync_tile_cache_ex(s_wfs_arb.target_tile, "claim", 0, 0);
                }
                s_wfs_claim_sync_us = (uint32_t)esp_timer_get_time() - t_cl0;
                s_wfs_last_drag_frame_idx = 0;
                if (!pair_ok) {
                    s_wfs_sync_failures++;
                    if (s_wfs_hist_cur >= 0) {
                        s_wfs_hist[s_wfs_hist_cur].sync_failed = true;
                        s_wfs_hist[s_wfs_hist_cur].fallback = WFS_FB_CACHE_NOT_READY;
                    }
                    wfs_arb_abort(&s_wfs_arb, WFS_FB_CACHE_NOT_READY, NULL);
                    data->state = pressed ? LV_INDEV_STATE_PR : LV_INDEV_STATE_REL;
                    return;
                }
                if (ui_tile_widgets_obj) lv_anim_del(ui_tile_widgets_obj, NULL);
                if (ui_tile_launcher_obj) lv_anim_del(ui_tile_launcher_obj, NULL);
                if (ui_notif_get_scroll_obj()) lv_anim_del(ui_notif_get_scroll_obj(), NULL);
                if (s_touch_indev) lv_indev_reset(s_touch_indev, NULL);
                if (s_wfs_hist_cur >= 0) {
                    s_wfs_hist[s_wfs_hist_cur].accepted = true;
                    s_wfs_hist[s_wfs_hist_cur].target = (uint8_t)s_wfs_arb.target_tile;
                    s_wfs_hist[s_wfs_hist_cur].tgt_scroll_y = (int16_t)wfs_tile_scroll_y(s_wfs_arb.target_tile);
                }
                s_wfs_target_seq = 0;
                s_wfs_start_faults = display_get_tx_fault_count();
                wfs_stats_begin(true, sample_ts_us);
            }
            data->state = LV_INDEV_STATE_REL;
            return;
        }
    } else if (ui_main_tileview && !ui_apps_is_open() && ui_scr_main && lv_scr_act() == ui_scr_main) {
        if (!s_wfs_stats.live_was_pressed && pressed) {
            s_wfs_stats.live_was_pressed = true;
            s_wfs_stats.live_saw_release = false;
            wfs_stats_begin(false, sample_ts_us);
            s_wfs_stats.live_was_pressed = true;
        } else if (s_wfs_stats.live_was_pressed && !pressed) {
            s_wfs_stats.live_was_pressed = false;
            s_wfs_stats.live_saw_release = true;
            s_wfs_stats.release_us = sample_ts_us;
        }
    }

    data->state = pressed ? LV_INDEV_STATE_PR : LV_INDEV_STATE_REL;

    static bool s_was_pressed = false;
    if (pressed != s_was_pressed) {
        s_was_pressed = pressed;
        printf("[TOUCH] %s at (%d, %d)\n", pressed ? "PRESS" : "RELEASE", tx, ty);
    }
}

// ---------------------------------------------------------------------------
// Main LVGL Display Task (Pinned to Core 1, Priority 5)
// ---------------------------------------------------------------------------

static int compare_u32(const void *a, const void *b) {
    uint32_t val_a = *(const uint32_t *)a;
    uint32_t val_b = *(const uint32_t *)b;
    if (val_a < val_b) return -1;
    if (val_a > val_b) return 1;
    return 0;
}

static void print_diagnostics_report(void) {
    int count = (s_frame_idx > DIAG_SAMPLES) ? DIAG_SAMPLES : s_frame_idx;
    if (count == 0) count = 1;

    uint32_t *sorted_total = (uint32_t *)malloc(count * sizeof(uint32_t));
    uint32_t *deltas = (uint32_t *)malloc((count > 1 ? count - 1 : 1) * sizeof(uint32_t));

    uint64_t sum_total_us = 0, sum_render_us = 0, sum_te_us = 0, sum_dma_wait_us = 0, sum_spi_cmd_us = 0, sum_q_block_us = 0, sum_dma_xfer_us = 0;
    uint32_t min_total = 0xFFFFFFFF, max_total = 0;
    uint32_t min_render = 0xFFFFFFFF, max_render = 0;
    uint32_t min_te = 0xFFFFFFFF, max_te = 0;
    uint32_t min_dma_wait = 0xFFFFFFFF, max_dma_wait = 0;
    uint32_t min_spi_cmd = 0xFFFFFFFF, max_spi_cmd = 0;
    uint32_t min_q_block = 0xFFFFFFFF, max_q_block = 0;

    uint64_t tile_sum_total[4] = {0}, tile_sum_render[4] = {0}, tile_sum_te[4] = {0};
    uint32_t tile_counts[4] = {0};
    int hist[12] = {0};

    for (int i = 0; i < count; i++) {
        frame_prof_t *p = &s_prof_samples[i];
        sorted_total[i] = p->total_us;

        sum_total_us += p->total_us;
        sum_render_us += p->render_us;
        sum_te_us += p->te_wait_us;
        sum_dma_wait_us += p->dma_wait_us;
        sum_spi_cmd_us += p->spi_cmd_us;
        sum_q_block_us += p->queue_block_us;
        sum_dma_xfer_us += p->dma_transfer_us;

        if (p->total_us < min_total) min_total = p->total_us;
        if (p->total_us > max_total) max_total = p->total_us;

        if (p->render_us < min_render) min_render = p->render_us;
        if (p->render_us > max_render) max_render = p->render_us;

        if (p->te_wait_us < min_te) min_te = p->te_wait_us;
        if (p->te_wait_us > max_te) max_te = p->te_wait_us;

        if (p->dma_wait_us < min_dma_wait) min_dma_wait = p->dma_wait_us;
        if (p->dma_wait_us > max_dma_wait) max_dma_wait = p->dma_wait_us;

        if (p->spi_cmd_us < min_spi_cmd) min_spi_cmd = p->spi_cmd_us;
        if (p->spi_cmd_us > max_spi_cmd) max_spi_cmd = p->spi_cmd_us;

        if (p->queue_block_us < min_q_block) min_q_block = p->queue_block_us;
        if (p->queue_block_us > max_q_block) max_q_block = p->queue_block_us;

        if (p->tile_idx < 4) {
            tile_counts[p->tile_idx]++;
            tile_sum_total[p->tile_idx] += p->total_us;
            tile_sum_render[p->tile_idx] += p->render_us;
            tile_sum_te[p->tile_idx] += p->te_wait_us;
        }

        double ms = p->total_us / 1000.0;
        if (ms < 16.67) hist[0]++;
        else if (ms < 20.0) hist[1]++;
        else if (ms < 25.0) hist[2]++;
        else if (ms < 30.0) hist[3]++;
        else if (ms < 35.0) hist[4]++;
        else if (ms < 40.0) hist[5]++;
        else if (ms < 45.0) hist[6]++;
        else if (ms < 50.0) hist[7]++;
        else if (ms < 55.0) hist[8]++;
        else if (ms < 60.0) hist[9]++;
        else if (ms < 65.0) hist[10]++;
        else hist[11]++;

        if (i > 0) {
            int32_t d = (int32_t)p->total_us - (int32_t)s_prof_samples[i-1].total_us;
            deltas[i - 1] = (d < 0) ? -d : d;
        }
    }

    double avg_total = (double)sum_total_us / count;
    double avg_render = (double)sum_render_us / count;
    double avg_te = (double)sum_te_us / count;
    double avg_dma_wait = (double)sum_dma_wait_us / count;
    double avg_spi_cmd = (double)sum_spi_cmd_us / count;
    double avg_q_block = (double)sum_q_block_us / count;
    double avg_dma_xfer = (double)sum_dma_xfer_us / count;

    double sum_sq_total = 0, sum_sq_render = 0, sum_sq_te = 0;
    double sum_cov_total_te = 0, sum_cov_total_render = 0;

    for (int i = 0; i < count; i++) {
        double d_tot = (double)s_prof_samples[i].total_us - avg_total;
        double d_ren = (double)s_prof_samples[i].render_us - avg_render;
        double d_te  = (double)s_prof_samples[i].te_wait_us - avg_te;

        sum_sq_total += d_tot * d_tot;
        sum_sq_render += d_ren * d_ren;
        sum_sq_te += d_te * d_te;

        sum_cov_total_te += d_tot * d_te;
        sum_cov_total_render += d_tot * d_ren;
    }

    double std_total = sqrt(sum_sq_total / count);
    double std_render = sqrt(sum_sq_render / count);
    double std_te = sqrt(sum_sq_te / count);
    double cv_total = (std_total / avg_total) * 100.0;

    double r_total_te = (std_total > 0 && std_te > 0) ? (sum_cov_total_te / (count * std_total * std_te)) : 0.0;
    double r_total_render = (std_total > 0 && std_render > 0) ? (sum_cov_total_render / (count * std_total * std_render)) : 0.0;

    qsort(sorted_total, count, sizeof(uint32_t), compare_u32);
    uint32_t p50 = sorted_total[(int)(count * 0.50)];
    uint32_t p75 = sorted_total[(int)(count * 0.75)];
    uint32_t p90 = sorted_total[(int)(count * 0.90)];
    uint32_t p95 = sorted_total[(int)(count * 0.95)];
    uint32_t p99 = sorted_total[(int)(count * 0.99)];
    uint32_t p99_5 = sorted_total[(int)(count * 0.995)];

    int delta_count = count > 1 ? count - 1 : 1;
    uint64_t sum_delta = 0;
    uint32_t max_delta = 0;
    for (int i = 0; i < delta_count; i++) {
        sum_delta += deltas[i];
        if (deltas[i] > max_delta) max_delta = deltas[i];
    }
    qsort(deltas, delta_count, sizeof(uint32_t), compare_u32);
    double avg_delta = (double)sum_delta / delta_count;
    uint32_t p90_delta = deltas[(int)(delta_count * 0.90)];
    uint32_t p95_delta = deltas[(int)(delta_count * 0.95)];

    float idle_fps_sum = 0, idle_cpu_sum = 0;
    int idle_cnt = s_idle_idx > 0 ? s_idle_idx : 1;
    for (int i = 0; i < s_idle_idx; i++) {
        idle_fps_sum += s_idle_fps_samples[i];
        idle_cpu_sum += s_idle_cpu_samples[i];
    }
    float swipe_fps_sum = 0, swipe_cpu_sum = 0;
    int swipe_cnt = s_swipe_sec_idx > 0 ? s_swipe_sec_idx : 1;
    for (int i = 0; i < s_swipe_sec_idx; i++) {
        swipe_fps_sum += s_swipe_fps_samples[i];
        swipe_cpu_sum += s_swipe_cpu_samples[i];
    }

    printf("\n\n====================================================================\n");
    printf("        WATCHFORGE x ESP32-S3 DEEP PERFORMANCE INVESTIGATION        \n");
    printf("====================================================================\n\n");

    printf("--- SECTION 1: MACRO BENCHMARKS ---\n");
    printf("- Baseline Idle CPU: %.1f%% | Idle Refresh FPS: %.1f\n", idle_cpu_sum / idle_cnt, idle_fps_sum / idle_cnt);
    printf("- Active Swipe Wall-Clock Throughput: %.1f FPS (Real frames pushed per sec)\n", swipe_fps_sum / swipe_cnt);
    printf("- Active Swipe Instantaneous FPS: %.1f FPS (1000 / avg_frame_ms)\n", 1000.0 / (avg_total / 1000.0));
    printf("- Active Swipe CPU Occupancy: %.1f%%\n\n", swipe_cpu_sum / swipe_cnt);

    printf("--- SECTION 2: DISJOINT TIMELINE BUDGET (N = %d frames) ---\n", count);
    printf("TIMELINE (Wall-Clock):\n");
    printf("FRAME START\n");
    printf("    |\n");
    printf("    +-- LVGL handler / render CPU     : %8.2f ms (%5.1f%%) [min: %.2f, max: %.2f, std: %.2f]\n",
           avg_render / 1000.0, (avg_render / avg_total) * 100.0, min_render / 1000.0, max_render / 1000.0, std_render / 1000.0);
    printf("    |\n");
    printf("    +-- Flush submission / cmd setup   : %8.2f ms (%5.1f%%) [min: %.2f, max: %.2f] (0x2A, 0x2B, 0x2C window cmds)\n",
           avg_spi_cmd / 1000.0, (avg_spi_cmd / avg_total) * 100.0, min_spi_cmd / 1000.0, max_spi_cmd / 1000.0);
    printf("    |\n");
    printf("    +-- Queue blocking / wait space    : %8.2f ms (%5.1f%%) [min: %.2f, max: %.2f] (spi_device_queue_trans wait)\n",
           avg_q_block / 1000.0, (avg_q_block / avg_total) * 100.0, min_q_block / 1000.0, max_q_block / 1000.0);
    printf("    |\n");
    printf("    +-- Hardware TE sync wait          : %8.2f ms (%5.1f%%) [min: %.2f, max: %.2f, std: %.2f]\n",
           avg_te / 1000.0, (avg_te / avg_total) * 100.0, min_te / 1000.0, max_te / 1000.0, std_te / 1000.0);
    printf("    |\n");
    printf("    +-- Buffer ownership wait          : %8.2f ms (%5.1f%%) [min: %.2f, max: %.2f] (previous slice drain)\n",
           avg_dma_wait / 1000.0, (avg_dma_wait / avg_total) * 100.0, min_dma_wait / 1000.0, max_dma_wait / 1000.0);
    printf("    |\n");
    double budget_sum = (avg_render + avg_spi_cmd + avg_q_block + avg_te + avg_dma_wait) / 1000.0;
    printf("FRAME END (RECONCILED TOTAL)           : %8.2f ms (100.0%%) [Check sum: %.2f ms]\n\n",
           avg_total / 1000.0, budget_sum);
    printf("[ASYNCHRONOUS OVERLAPPING PIPELINE AUDIT]\n");
    printf("Concurrent Hardware QSPI DMA Transfer : %8.2f ms full frame (~%.2f ms per 100-line slice)\n",
           avg_dma_xfer / 1000.0, (avg_dma_xfer / 1000.0) / 5.0);
    printf("Theoretical QSPI 80 MHz Transfer Time  : 10.29 ms full frame (2.05 ms per slice)\n");
    printf("Bus Transmission Efficiency            : %.1f%% of theoretical physical line rate\n",
           (10.29 / (avg_dma_xfer / 1000.0)) * 100.0);
    printf("Free Internal SRAM / DMA Heap          : %zu KB / %zu KB\n\n",
           heap_caps_get_free_size(MALLOC_CAP_INTERNAL) / 1024,
           heap_caps_get_free_size(MALLOC_CAP_DMA) / 1024);

    printf("--- SECTION 3: JITTER & PERCENTILE DISTRIBUTION ---\n");
    printf("- Mean Frame Time       : %.2f ms\n", avg_total / 1000.0);
    printf("- Std Deviation (sigma) : %.2f ms\n", std_total / 1000.0);
    printf("- Coeff of Variation CV : %.2f%%\n", cv_total);
    printf("- Percentiles:\n");
    printf("  * p50 (Median)        : %.2f ms\n", p50 / 1000.0);
    printf("  * p75                 : %.2f ms\n", p75 / 1000.0);
    printf("  * p90                 : %.2f ms\n", p90 / 1000.0);
    printf("  * p95                 : %.2f ms\n", p95 / 1000.0);
    printf("  * p99                 : %.2f ms\n", p99 / 1000.0);
    printf("  * p99.5               : %.2f ms\n", p99_5 / 1000.0);
    printf("- Frame-to-Frame Delta (delta[n] = |frame[n] - frame[n-1]|):\n");
    printf("  * Mean Delta          : %.2f ms\n", avg_delta / 1000.0);
    printf("  * p90 Delta           : %.2f ms\n", p90_delta / 1000.0);
    printf("  * p95 Delta           : %.2f ms\n", p95_delta / 1000.0);
    printf("  * Max Delta           : %.2f ms\n\n", max_delta / 1000.0);

    printf("--- SECTION 4: FRAME TIME HISTOGRAM (N = %d) ---\n", count);
    printf("< 16.7 ms (60 FPS+) : %3d (%4.1f%%)\n", hist[0], (hist[0] * 100.0) / count);
    printf("16.7 - 20.0 ms      : %3d (%4.1f%%)\n", hist[1], (hist[1] * 100.0) / count);
    printf("20.0 - 25.0 ms      : %3d (%4.1f%%)\n", hist[2], (hist[2] * 100.0) / count);
    printf("25.0 - 30.0 ms      : %3d (%4.1f%%)\n", hist[3], (hist[3] * 100.0) / count);
    printf("30.0 - 35.0 ms      : %3d (%4.1f%%)\n", hist[4], (hist[4] * 100.0) / count);
    printf("35.0 - 40.0 ms      : %3d (%4.1f%%)\n", hist[5], (hist[5] * 100.0) / count);
    printf("40.0 - 45.0 ms      : %3d (%4.1f%%)\n", hist[6], (hist[6] * 100.0) / count);
    printf("45.0 - 50.0 ms      : %3d (%4.1f%%)\n", hist[7], (hist[7] * 100.0) / count);
    printf("50.0 - 55.0 ms      : %3d (%4.1f%%)\n", hist[8], (hist[8] * 100.0) / count);
    printf("55.0 - 60.0 ms      : %3d (%4.1f%%)\n", hist[9], (hist[9] * 100.0) / count);
    printf("60.0 - 65.0 ms      : %3d (%4.1f%%)\n", hist[10], (hist[10] * 100.0) / count);
    printf("> 65.0 ms           : %3d (%4.1f%%)\n\n", hist[11], (hist[11] * 100.0) / count);

    printf("--- SECTION 5: JITTER CORRELATION ANALYSIS ---\n");
    printf("- Pearson r (Total Frame Time vs TE Wait) : %+.4f (%s)\n",
           r_total_te, fabs(r_total_te) < 0.2 ? "NO CORRELATION" : (r_total_te > 0.5 ? "STRONG POSITIVE" : "MODERATE"));
    printf("- Pearson r (Total Frame Time vs CPU Render): %+.4f (%s)\n",
           r_total_render, r_total_render > 0.8 ? "DOMINANT DRIVER" : "MODERATE");
    printf("- Diagnosis: Residual jitter is %s\n\n",
           (r_total_render > 0.7) ? "DOMINATED BY CPU SOFTWARE RENDER TIME VARIATION (Tile Complexity)" : "DRIVEN BY TE/DMA BUS TIMING");

    printf("--- SECTION 6: PER-TILE BREAKDOWN ---\n");
    const char *tile_names[4] = {"Activity Rings (0,1)", "Watchface Home (1,1)", "Music Player (2,1)", "Health / HR (3,1)"};
    for (int i = 0; i < 4; i++) {
        if (tile_counts[i] > 0) {
            double t_tot = (double)tile_sum_total[i] / tile_counts[i] / 1000.0;
            double t_ren = (double)tile_sum_render[i] / tile_counts[i] / 1000.0;
            double t_te  = (double)tile_sum_te[i] / tile_counts[i] / 1000.0;
            printf("- %-24s: Frames=%3d | Total=%5.2f ms (%4.1f FPS) | Render=%5.2f ms | TE=%4.2f ms\n",
                   tile_names[i], (int)tile_counts[i], t_tot, 1000.0 / t_tot, t_ren, t_te);
        }
    }

    printf("\n====================================================================\n\n");
    fflush(stdout);
    free(sorted_total);
    free(deltas);
}



static void run_attribution_audit(void) {
    // Hardware audit completed in Experiment 5. Clean runtime for production.
}


static void wfs_run_row_benchmark(void);

// Executed exclusively by lvgl_task between complete frames. Never run
// LVGL rendering on the smaller power or button task stacks.
static bool panel_drain(void) {
    if (!display_wait_flush_done() || display_has_lvgl_ack_pending()) return false;
    s_has_in_flight_slice = false;
    return true;
}

static bool panel_redraw(void) {
    if (!lv_scr_act()) return false;
    lv_obj_invalidate(lv_scr_act());
    lv_refr_now(NULL);
    if (!panel_drain() || display_consume_partial_abort()) return false;
    display_apply_pending_brightness();
    return panel_drain();
}

static void panel_set_parked(bool parked) {
    if (parked == s_display_sleeping) return;
    if (parked) {
        s_display_sleeping = true;
        ui_gesture_set_enabled(false);
        lv_timer_enable(false);
        esp_timer_stop(s_tick_timer);
        if (s_lvgl_wdt_timer) esp_timer_stop(s_lvgl_wdt_timer);
    } else {
        lv_timer_enable(true);
        ui_gesture_set_enabled(true);
        s_lvgl_hb_ms = ui_now_ms();
        s_display_sleeping = false;
        esp_timer_start_periodic(s_tick_timer, 1000);
        if (s_lvgl_wdt_timer) esp_timer_start_periodic(s_lvgl_wdt_timer, 2000000ULL);
    }
}

static bool panel_execute(const panel_request_t *r) {
    s_lvgl_stage = (uint8_t)r->op;
    if (!panel_drain()) return false;
    if (r->op == PANEL_AOD_UPDATE && (!s_display_sleeping || !s_showing_aod)) return false;

    if (!s_display_sleeping && r->op != PANEL_WAKE) {
        (void)wflauncher_cancel_direct_locked(true);
        (void)wfwidgets_cancel_direct_locked(true);
        bool busy = wfs_arb_is_busy(&s_wfs_arb);
        wfs_tile_t restore = WFS_TILE_HOME;
        wfs_arb_abort(&s_wfs_arb, WFS_FB_ABORTED_SLEEP, &restore);
        if (busy && ui_main_tileview && !ui_apps_is_open()) {
            uint8_t col, row;
            wfs_tile_col_row(restore, &col, &row);
            lv_obj_set_tile_id(ui_main_tileview, col, row, LV_ANIM_OFF);
            if (row == 1) cur_h_tile_idx = col;
        }
        s_wfs_stats.active = false;
        wf_sg_on_screen_change(&s_wf_sg);
        if (s_touch_indev) lv_indev_reset(s_touch_indev, NULL);
    }

    if (r->op == PANEL_SLEEP) {
        if (!display_sleep_enter()) return false;
        if (s_showing_aod) ui_aod_hide();
        s_showing_aod = false;
        panel_set_parked(true);
        return true;
    }

    bool was_off = display_is_sleeping();
    // The shared CST9217/CO5300 reset pin must only move after draining.
    // A retry following a partial wake must also restore panel registers.
    bool reset = r->reset || (was_off && r->op == PANEL_AOD_SHOW && !dm_get_double_tap_wake_en());
    if (reset) main_panel_reset(r->op == PANEL_WAKE);
    if ((reset || was_off) && !display_wake_prepare()) return false;
    if (r->op == PANEL_WAKE) {
        if (s_showing_aod) ui_aod_hide();
        s_showing_aod = false;
        if (!panel_redraw() || !display_wake_display_on(r->brightness)) return false;
        // No other task should take the TE semaphore while rendering resumes.
        if (!display_wait_te(40)) diag_rtc_trace(217);
        panel_set_parked(false);
        return true;
    }

    display_set_brightness(r->brightness);
    if (r->op == PANEL_AOD_SHOW) {
        ui_aod_show(r->hour, r->minute, r->date, r->soc, true);
        s_showing_aod = true;
    } else {
        ui_aod_update(r->hour, r->minute, r->date, r->soc, r->shift);
    }
    if (!panel_redraw()) return false;
    if (was_off && !display_wake_display_on(r->brightness)) return false;
    panel_set_parked(true);
    return true;
}

static bool service_panel_request(void) {
    panel_request_t req;
    // No idle polling while parked. The waiting caller covers the watchdog
    // deadline during OFF/AOD operations even when periodic timers are stopped.
    if (xQueueReceive(s_panel_requests, &req, s_display_sleeping ? portMAX_DELAY : 0) != pdTRUE)
        return false;
    bool ok = false;
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(250)) == pdTRUE) {
        ok = panel_execute(&req);
        xSemaphoreGive(lvgl_mutex);
    }
    if (!ok) diag_rtc_trace((uint8_t)(200 + req.op));
    xQueueSend(s_panel_replies, &ok, 0);
    return true;
}

static void lvgl_display_task(void *pvParameters) {
    ESP_LOGI(TAG, "LVGL Display Task started on Core %d (Full-Frame PSRAM @ 60 FPS)", xPortGetCoreID());
    int64_t fps_last_time = esp_timer_get_time();
    // fps_str

    if (xSemaphoreTake(lvgl_mutex, portMAX_DELAY) == pdTRUE) {
        if (lv_scr_act()) {
            lv_obj_invalidate(lv_scr_act());
        }
        xSemaphoreGive(lvgl_mutex);
    }

    int64_t diag_start_time = esp_timer_get_time();
    int diag_phase = 3; // Interactive mode (0->1->2->3 runs 1-shot idle + auto-swipe benchmark)
    int swipe_step = 0;
    int64_t last_swipe_anim_time = 0;
    int current_tile_test = 1;

    // FPS overlay disabled for clean watch UI

    while (1) {
        if (service_panel_request()) continue;
        if (s_display_sleeping) continue;
        // Polling an unrecovered descriptor is not display progress. Never
        // let the heartbeat hide a permanent stall or start another frame.
        if (display_is_tx_faulted() && !panel_drain()) {
            vTaskDelay(pdMS_TO_TICKS(1));
            continue;
        }
        s_lvgl_hb_ms = ui_now_ms();
        if (s_shutdown_requested) {
            s_shutdown_requested = false;
            ui_power_off_now();
        }
        s_lvgl_stage = 1;
        s_wdt_arb_mode = (uint8_t)s_wfs_arb.mode;
        s_wdt_arb_state = (uint8_t)s_wfs_arb.state;
        s_wdt_arb_orig = (uint8_t)s_wfs_arb.origin_tile;
        s_wdt_arb_tgt = (uint8_t)s_wfs_arb.target_tile;

        if (s_wfs_req_status) {
            s_wfs_req_status = false;
            ui_wf_swipe_print_status();
        }
        if (s_wfs_req_diag) {
            s_wfs_req_diag = false;
            ui_wf_swipe_print_status();
        }
        if (s_wf_scroll_req >= 0) {
            int sreq = s_wf_scroll_req;
            s_wf_scroll_req = -1;
            if (sreq == 1) {
                memset(s_wf_scr_stat, 0, sizeof(s_wf_scr_stat));
                s_wf_scr_ev_seq = 0;
                wf_sp_reset(&s_wf_lc_prof);
                wf_sp_reset(&s_wf_wc_prof);
                for (int i = 0; i < 4; i++) wf_sp_reset(&s_wf_scr_prof[i]);
                s_wf_scr_ack_seq++;
                printf("[WFSCROLL] ack seq=%lu reset (nowarm=%d)\n",
                       (unsigned long)s_wf_scr_ack_seq, s_wfs_no_warm ? 1 : 0);
                fflush(stdout);
            } else {
                wfs_scroll_print_ex(sreq == 2);
            }
        }
        if (s_wf_lc_pending_fallback && !wfs_arb_is_busy(&s_wfs_arb)) {
            s_wf_lc_pending_fallback = false;
            if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                wflauncher_apply_visual_mode(false);
                xSemaphoreGive(lvgl_mutex);
            }
        }
        if (s_wf_lc_req >= 0 && !wfs_arb_is_busy(&s_wfs_arb)) {
            int lreq = s_wf_lc_req;
            s_wf_lc_req = -1;
            if (lreq == 0) {
                ui_wf_launcher_print_status();
            } else if (lreq == 5) {
                wflauncher_run_sweep();
            } else if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                if (!wflauncher_cancel_direct_locked(true)) {
                    /* Drain failed: preserve pending request & retry safely without acking. */
                    s_wf_lc_req = lreq;
                    xSemaphoreGive(lvgl_mutex);
                } else {
                    if (lreq == 1) {
                        s_wf_lc_mode = WF_LD_MODE_OFF;
                        wf_lc_set_enabled(&s_wf_lc, false);
                        wflauncher_apply_visual_mode(false);
                    } else if (lreq == 2) {
                        s_wf_lc_mode = WF_LD_MODE_HOSTED;
                        wf_lc_set_enabled(&s_wf_lc, true);
                        if (!s_wf_lc.ready) (void)wflauncher_build_now();
                        wflauncher_apply_visual_mode(s_wf_lc.ready);
                    } else if (lreq == 4) {
                        s_wf_lc_mode = WF_LD_MODE_DIRECT;
                        wf_lc_set_enabled(&s_wf_lc, true);
                        wflauncher_apply_visual_mode(false); /* Direct mode keeps LVGL visuals intact when idle */
                        if (!s_wf_lc.ready) (void)wflauncher_build_now();
                        wf_ld_set_max_scroll(&s_wf_ld, s_wf_lc_max_scroll_y);
                    } else if (lreq == 3) {
                        wf_lc_invalidate(&s_wf_lc, "manual_rebuild");
                        (void)wflauncher_build_now();
                        wflauncher_apply_visual_mode(s_wf_lc_mode == WF_LD_MODE_HOSTED && s_wf_lc.ready);
                    }
                    s_wf_lc_ack_seq++;
                    printf("[WFLAUNCHER] ack seq=%lu req=%s eff=%s\n",
                           (unsigned long)s_wf_lc_ack_seq,
                           wflauncher_mode_name(s_wf_lc_mode),
                           wflauncher_mode_name((s_wf_lc_mode == WF_LD_MODE_OFF || !s_wf_lc.ready) ? WF_LD_MODE_OFF : s_wf_lc_mode));
                    ui_wf_launcher_print_status();
                    xSemaphoreGive(lvgl_mutex);
                }
            } else {
                s_wf_lc_req = lreq;
            }
        }
        if (s_wf_wc_req >= 0 && !wfs_arb_is_busy(&s_wfs_arb)) {
            int wreq = s_wf_wc_req;
            s_wf_wc_req = -1;
            if (wreq == 0) {
                ui_wf_widgets_print_status();
            } else if (wreq == 4) {
                wfwidgets_run_sweep();
            } else if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                if (!wfwidgets_cancel_direct_locked(true)) {
                    s_wf_wc_req = wreq;
                    xSemaphoreGive(lvgl_mutex);
                } else {
                    if (wreq == 1) {
                        s_wf_wc_mode = WF_LD_MODE_OFF;
                        wf_lc_set_enabled(&s_wf_wc, false);
                    } else if (wreq == 2) {
                        s_wf_wc_mode = WF_LD_MODE_DIRECT;
                        wf_lc_set_enabled(&s_wf_wc, true);
                        if (!s_wf_wc.ready || s_wf_wc.spec.content_rev != s_wfs_tile_dep_rev[WFS_TILE_WIDGETS]) {
                            (void)wfwidgets_build_now();
                        }
                        wf_ld_set_max_scroll(&s_wf_wd, s_wf_wc_max_scroll_y);
                    } else if (wreq == 3) {
                        wf_lc_invalidate(&s_wf_wc, "manual_rebuild");
                        (void)wfwidgets_build_now();
                    }
                    s_wf_wc_ack_seq++;
                    printf("[WFWIDGETS] ack seq=%lu req=%s eff=%s\n",
                           (unsigned long)s_wf_wc_ack_seq,
                           wflauncher_mode_name(s_wf_wc_mode),
                           wflauncher_mode_name((s_wf_wc_mode == WF_LD_MODE_OFF || !s_wf_wc.ready) ? WF_LD_MODE_OFF : s_wf_wc_mode));
                    ui_wf_widgets_print_status();
                    xSemaphoreGive(lvgl_mutex);
                }
            } else {
                s_wf_wc_req = wreq;
            }
        }
        if (s_wf_req_render_status) {
            s_wf_req_render_status = false;
            ui_wf_render_print_status();
        }
        if (s_wf_req_render_bench && !wfs_arb_is_busy(&s_wfs_arb)) {
            s_wf_req_render_bench = false;
            wfs_run_row_benchmark();
        }
        int req_rmode = (s_wf_req_render_mode >= 0) ? s_wf_req_render_mode : s_wfs_req_mode;
        if (req_rmode >= 0 && !wfs_arb_is_busy(&s_wfs_arb)) {
            s_wf_req_render_mode = -1;
            s_wfs_req_mode = -1;
            if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                s_wf_render_mode = (wf_render_mode_t)req_rmode;
                if (req_rmode == WF_RENDER_LVGL) {
                    wfs_arb_set_mode(&s_wfs_arb, WFS_MODE_LIVE);
                    wfs_free_caches();
                    if (s_wf_bright_cache_buf) { free(s_wf_bright_cache_buf); s_wf_bright_cache_buf = NULL; }
                    wf_row_bright_cache_init(&s_wf_bright_cache, NULL, 0);
                    s_wf_last_row_backend = "lvgl_live";
                } else {
                    wfs_arb_set_mode(&s_wfs_arb, WFS_MODE_CACHED);
                    if (req_rmode == WF_RENDER_HYBRID) wfs_ensure_bright_cache_buf();
                    for (int i = 0; i < WFS_TILE_COUNT; i++) s_wfs_dirty[i] = true;
                    wfs_warm_caches_if_idle();
                    s_wf_last_row_backend = (req_rmode == WF_RENDER_HYBRID) ? "native_hybrid" :
                                            ((req_rmode == WF_RENDER_NATIVE) ? "native_live" : "lvgl_patch");
                }
                xSemaphoreGive(lvgl_mutex);
                printf("[WFRENDER] Mode set to %s (mask=0x%02X, hybrid_buf=%d)\n",
                       wf_render_mode_name(s_wf_render_mode), wfs_caches_mask(),
                       s_wf_bright_cache_buf ? 1 : 0);
                fflush(stdout);
            }
        }

        if (s_wf_lc_mode == WF_LD_MODE_DIRECT && !wfs_arb_is_busy(&s_wfs_arb)) {
            bool elig = (!s_display_sleeping && !s_home_pending && !s_call_popup_show &&
                         !ui_apps_is_open() && ui_scr_main && lv_scr_act() == ui_scr_main &&
                         wfs_active_tile() == WFS_TILE_LAUNCHER && s_wf_lc.ready && s_wf_lc.buf);
            if (!elig) {
                if (wf_ld_is_active(&s_wf_ld)) {
                    wflauncher_cancel_direct(true);
                }
            } else {
                uint16_t tx = 0, ty = 0;
                uint32_t ts_us = 0;
                bool pressed = touch_read_ts(&tx, &ty, &ts_us);
                uint32_t now_us = (uint32_t)esp_timer_get_time();
                int32_t lv_sy = ui_tile_launcher_obj ? (int32_t)lv_obj_get_scroll_y(ui_tile_launcher_obj) : 0;
                int32_t target_y = lv_sy;
                wf_ld_action_t act = wf_ld_touch(&s_wf_ld, pressed, (int32_t)tx, (int32_t)ty, lv_sy, ts_us ? ts_us : now_us, &target_y);
                if (act == WF_LD_ACT_NONE && s_wf_ld.state == WF_LD_COASTING) {
                    act = wf_ld_step(&s_wf_ld, now_us, &target_y);
                }
                if (act == WF_LD_ACT_CLAIM_DRAG || act == WF_LD_ACT_STOP_COAST) {
                    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                        if (s_touch_indev) lv_indev_reset(s_touch_indev, NULL);
                        xSemaphoreGive(lvgl_mutex);
                    }
                    wf_sp_break_pair(&s_wf_lc_prof);
                    uint32_t done_us = 0, f2l = 0, te_us = 0, ov_us = 0, gap_us = 0;
                    bool skip = false;
                    if (wflauncher_render_direct_frame(target_y, ts_us, true, &done_us, &f2l, &te_us, &ov_us, &gap_us, &skip)) {
                        wf_sp_record(&s_wf_lc_prof, 1, target_y, done_us, ++s_wf_ld.frames, done_us != 0, true);
                    }
                    vTaskDelay(pdMS_TO_TICKS(1));
                    continue;
                } else if (act == WF_LD_ACT_RENDER) {
                    bool is_drag = (s_wf_ld.state == WF_LD_DRAGGING);
                    uint32_t done_us = 0, f2l = 0, te_us = 0, ov_us = 0, gap_us = 0;
                    bool skip = false;
                    if (wflauncher_render_direct_frame(target_y, ts_us, is_drag, &done_us, &f2l, &te_us, &ov_us, &gap_us, &skip)) {
                        wf_sp_record(&s_wf_lc_prof, 1, target_y, done_us, s_wf_ld.frames, done_us != 0, is_drag);
                    }
                    vTaskDelay(pdMS_TO_TICKS(1));
                    continue;
                } else if (act == WF_LD_ACT_SETTLE_HANDOFF) {
                    (void)display_wait_flush_done();
                    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                        if (ui_tile_launcher_obj) {
                            lv_obj_scroll_to_y(ui_tile_launcher_obj, (lv_coord_t)target_y, LV_ANIM_OFF);
                            s_wfs_launcher_scroll_y = (lv_coord_t)target_y;
                            wfs_mark_tile_dirty(WFS_TILE_LAUNCHER, "scroll");
                            if (s_touch_indev) lv_indev_reset(s_touch_indev, NULL);
                        }
                        xSemaphoreGive(lvgl_mutex);
                    }
                    wf_sp_break_pair(&s_wf_lc_prof);
                    vTaskDelay(pdMS_TO_TICKS(1));
                    continue;
                } else if (wf_ld_is_active(&s_wf_ld)) {
                    vTaskDelay(pdMS_TO_TICKS(2));
                    continue;
                }
            }
        }

        if (s_wf_wc_mode == WF_LD_MODE_DIRECT && !wfs_arb_is_busy(&s_wfs_arb)) {
            bool on_widgets = (!s_display_sleeping && !s_home_pending && !s_call_popup_show &&
                               !ui_apps_is_open() && ui_scr_main && lv_scr_act() == ui_scr_main &&
                               wfs_active_tile() == WFS_TILE_WIDGETS);
            /* Refresh stale Widgets cache ONLY outside active motion. */
            if (on_widgets && !wf_ld_is_active(&s_wf_wd) &&
                (!s_wf_wc.ready || s_wf_wc.spec.content_rev != s_wfs_tile_dep_rev[WFS_TILE_WIDGETS])) {
                wf_lc_invalidate(&s_wf_wc, "content_rev");
                if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                    if (ui_tile_widgets_obj && !lv_obj_is_scrolling(ui_tile_widgets_obj) &&
                        lv_anim_get(ui_tile_widgets_obj, NULL) == NULL) {
                        (void)wfwidgets_build_now();
                    }
                    xSemaphoreGive(lvgl_mutex);
                }
            }
            bool elig_w = on_widgets && s_wf_wc.ready && s_wf_wc.buf &&
                          (s_wf_wc.spec.content_rev == s_wfs_tile_dep_rev[WFS_TILE_WIDGETS]);
            if (!elig_w) {
                if (wf_ld_is_active(&s_wf_wd)) {
                    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                        (void)wfwidgets_cancel_direct_locked(true);
                        xSemaphoreGive(lvgl_mutex);
                    } else {
                        (void)display_wait_flush_done();
                        (void)wf_ld_cancel(&s_wf_wd);
                        s_wf_wc_target_te_seq = 0;
                        wf_sp_break_pair(&s_wf_wc_prof);
                    }
                }
            } else {
                uint16_t tx = 0, ty = 0;
                uint32_t ts_us = 0;
                bool pressed = touch_read_ts(&tx, &ty, &ts_us);
                uint32_t now_us = (uint32_t)esp_timer_get_time();
                int32_t lv_sy = ui_tile_widgets_obj ? (int32_t)lv_obj_get_scroll_y(ui_tile_widgets_obj) : 0;
                int32_t target_y = lv_sy;
                wf_ld_action_t act = wf_ld_touch(&s_wf_wd, pressed, (int32_t)tx, (int32_t)ty, lv_sy, ts_us ? ts_us : now_us, &target_y);
                if (act == WF_LD_ACT_NONE && s_wf_wd.state == WF_LD_COASTING) {
                    act = wf_ld_step(&s_wf_wd, now_us, &target_y);
                }
                if (act == WF_LD_ACT_CLAIM_DRAG || act == WF_LD_ACT_STOP_COAST) {
                    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                        if (s_touch_indev) lv_indev_reset(s_touch_indev, NULL);
                        xSemaphoreGive(lvgl_mutex);
                    }
                    wf_sp_break_pair(&s_wf_wc_prof);
                    uint32_t done_us = 0, f2l = 0, te_us = 0, ov_us = 0, gap_us = 0;
                    bool skip = false;
                    if (wf_vscroll_render_direct_frame(&s_wf_wc, &s_wf_wd, s_wf_wc_max_scroll_y, &s_wf_wc_target_te_seq,
                                                       &s_wf_wc_last_age_us, &s_wf_wc_sum_age_us, &s_wf_wc_age_cnt,
                                                       target_y, ts_us, true, &done_us, &f2l, &te_us, &ov_us, &gap_us, &skip)) {
                        wf_sp_record(&s_wf_wc_prof, 0, target_y, done_us, ++s_wf_wd.frames, done_us != 0, true);
                    }
                    vTaskDelay(pdMS_TO_TICKS(1));
                    continue;
                } else if (act == WF_LD_ACT_RENDER) {
                    bool is_drag = (s_wf_wd.state == WF_LD_DRAGGING);
                    uint32_t done_us = 0, f2l = 0, te_us = 0, ov_us = 0, gap_us = 0;
                    bool skip = false;
                    if (wf_vscroll_render_direct_frame(&s_wf_wc, &s_wf_wd, s_wf_wc_max_scroll_y, &s_wf_wc_target_te_seq,
                                                       &s_wf_wc_last_age_us, &s_wf_wc_sum_age_us, &s_wf_wc_age_cnt,
                                                       target_y, ts_us, is_drag, &done_us, &f2l, &te_us, &ov_us, &gap_us, &skip)) {
                        wf_sp_record(&s_wf_wc_prof, 0, target_y, done_us, s_wf_wd.frames, done_us != 0, is_drag);
                    }
                    vTaskDelay(pdMS_TO_TICKS(1));
                    continue;
                } else if (act == WF_LD_ACT_SETTLE_HANDOFF) {
                    (void)display_wait_flush_done();
                    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                        if (ui_tile_widgets_obj) {
                            lv_obj_scroll_to_y(ui_tile_widgets_obj, (lv_coord_t)target_y, LV_ANIM_OFF);
                            s_wfs_widgets_scroll_y = (lv_coord_t)target_y;
                            wfs_mark_tile_dirty(WFS_TILE_WIDGETS, "scroll");
                            if (s_touch_indev) lv_indev_reset(s_touch_indev, NULL);
                        }
                        xSemaphoreGive(lvgl_mutex);
                    }
                    wf_sp_break_pair(&s_wf_wc_prof);
                    vTaskDelay(pdMS_TO_TICKS(1));
                    continue;
                } else if (wf_ld_is_active(&s_wf_wd)) {
                    vTaskDelay(pdMS_TO_TICKS(2));
                    continue;
                }
            }
        }

        if (wfs_arb_is_busy(&s_wfs_arb)) {
            s_lvgl_stage = 2;
            wfs_fallback_t abort_fb = WFS_FB_NONE;
            if (s_display_sleeping || s_home_pending) abort_fb = WFS_FB_ABORTED_SLEEP;
            else if (s_call_popup_show) abort_fb = WFS_FB_ABORTED_CALL;
            else if (display_get_tx_fault_count() > s_wfs_start_faults) abort_fb = WFS_FB_ABORTED_FAULT;
            else if (ui_apps_is_open() || !ui_scr_main || lv_scr_act() != ui_scr_main) abort_fb = WFS_FB_INELIGIBLE_SCREEN;

            if (abort_fb != WFS_FB_NONE) {
                wfs_tile_t restore_tile = WFS_TILE_HOME;
                uint8_t rc = 1, rr = 1;
                wfs_arb_abort(&s_wfs_arb, abort_fb, &restore_tile);
                wfs_tile_col_row(restore_tile, &rc, &rr);
                bool drained = display_wait_flush_done();
                if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                    if (ui_main_tileview && !ui_apps_is_open()) {
                        lv_obj_set_tile_id(ui_main_tileview, rc, rr, LV_ANIM_OFF);
                        if (rr == 1) cur_h_tile_idx = rc;
                    }
                    if (drained && ui_scr_main) lv_obj_invalidate(ui_scr_main);
                    xSemaphoreGive(lvgl_mutex);
                }
                s_wfs_stats.settle_done_us = (uint32_t)esp_timer_get_time();
                wfs_print_drag_report("aborted");
                continue;
            }

            uint16_t tx = 0, ty = 0;
            uint32_t ts_us = 0;
            bool pressed = touch_read_ts(&tx, &ty, &ts_us);
            bool prev_drag = (s_wfs_arb.state == WFS_DRAGGING);
            wfs_arb_on_touch(&s_wfs_arb, pressed, (int16_t)tx, (int16_t)ty, ts_us,
                             true, s_wfs_arb.origin_tile, true, 0x1F, NULL);
            if (prev_drag && s_wfs_arb.state == WFS_SETTLING) {
                s_wfs_stats.release_us = (uint32_t)esp_timer_get_time();
                if (s_wfs_hist_cur >= 0) {
                    s_wfs_hist[s_wfs_hist_cur].release_us = s_wfs_stats.release_us;
                }
            }

            uint32_t drag_rev = dm_get_ui_rev();
            bool use_native_row = ((s_wf_render_mode == WF_RENDER_NATIVE || s_wf_render_mode == WF_RENDER_HYBRID) &&
                                   (s_wfs_arb.origin_tile == WFS_TILE_CC || s_wfs_arb.target_tile == WFS_TILE_CC));
            bool held_model_dirty = (s_wfs_arb.state == WFS_DRAGGING) &&
                                    (wfs_tile_needs_sync(s_wfs_arb.origin_tile, drag_rev, use_native_row) ||
                                     wfs_tile_needs_sync(s_wfs_arb.target_tile, drag_rev, use_native_row) ||
                                     (use_native_row && s_wfs_cc_bright_dirty));
            int16_t disp_px = 0;
            bool finished = false;
            wfs_tile_t final_tile = WFS_TILE_HOME;
            if (wfs_arb_step_frame_ex(&s_wfs_arb, (uint32_t)esp_timer_get_time(), held_model_dirty,
                                      &disp_px, &finished, &final_tile)) {
                wfs_render_band_frame(disp_px, ts_us);
            } else if (!finished) {
                if (s_wfs_arb.state == WFS_DRAGGING) s_wfs_stats.stationary_holds++;
                vTaskDelay(pdMS_TO_TICKS(2));
            }

            if (finished) {
                s_lvgl_stage = 11;
                uint8_t fc = 1, fr = 1;
                wfs_tile_col_row(final_tile, &fc, &fr);
                bool drained = display_wait_flush_done();
                if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(20)) == pdTRUE) {
                    if (ui_main_tileview) {
                        lv_obj_set_tile_id(ui_main_tileview, fc, fr, LV_ANIM_OFF);
                        if (fr == 1) cur_h_tile_idx = fc;
                    }
                    if (drained) {
                        lv_obj_invalidate(lv_scr_act());
                        lv_refr_now(NULL);
                    }
                    xSemaphoreGive(lvgl_mutex);
                }
                s_wfs_stats.settle_done_us = (uint32_t)esp_timer_get_time();
                wfs_print_drag_report(s_wfs_arb.settle_commit ? "commit" : "cancel");
            }
            continue;
        }

        if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
            s_lvgl_stage = 12;
            if (s_refresh_live_pending) {
                s_refresh_live_pending = false;
                ui_core_refresh_live();
            }
            if (s_music_refresh_pending) {
                s_music_refresh_pending = false;
                ui_music_refresh_all();
            }
            if (s_camera_refresh_pending) {
                s_camera_refresh_pending = false;
                ui_camera_refresh();
            }
            if (s_home_pending) {
                s_home_pending = false;
                cur_h_tile_idx = 1;
                ui_apps_close_to_home();
            }
            if (s_call_popup_pending) {
                s_call_popup_pending = false;
                if (s_call_popup_show) {
                    ui_call_show(s_call_popup_app, s_call_popup_caller);
                } else {
                    ui_call_hide();
                }
            }
#if WF_FRAME_TRACE
            wf_trace_pre_handler();
#endif
            int64_t t0 = esp_timer_get_time();
            uint32_t delay_ms = lv_timer_handler();
            int64_t t1 = esp_timer_get_time();
            uint32_t frame_dt = (uint32_t)(t1 - t0);
            if (display_consume_partial_abort() && lv_scr_act()) {
                lv_obj_invalidate(lv_scr_act());
            }
            /* Vertical scroll profiler (Widgets=0, Launcher=1, Notif=2, App=3) */
            if (!wfs_arb_is_busy(&s_wfs_arb)) {
                int s_owner = -1;
                lv_coord_t s_y = 0;
                if (ui_apps_is_open() && lv_scr_act() && lv_scr_act() != ui_scr_main) {
                    s_owner = 3;
                    s_y = lv_obj_get_scroll_y(lv_scr_act());
                } else if (ui_scr_main && lv_scr_act() == ui_scr_main) {
                    wfs_tile_t act_t = wfs_active_tile();
                    if (act_t == WFS_TILE_WIDGETS) { s_owner = 0; s_y = wfs_tile_scroll_y(WFS_TILE_WIDGETS); }
                    else if (act_t == WFS_TILE_LAUNCHER) { s_owner = 1; s_y = wfs_tile_scroll_y(WFS_TILE_LAUNCHER); }
                    else if (act_t == WFS_TILE_NOTIF) { s_owner = 2; s_y = wfs_tile_scroll_y(WFS_TILE_NOTIF); }
                }
                if (s_owner >= 0) {
                    wf_scr_owner_stat_t *st = &s_wf_scr_stat[s_owner];
                    uint32_t fin_rid = 0, fin_done = 0, fin_dur = 0;
                    bool has_final = display_get_last_final_completion(&fin_rid, &fin_done, &fin_dur) && (fin_done != 0);
                    uint32_t now_us = has_final ? fin_done : 0;
                    wf_sp_record(&s_wf_scr_prof[s_owner], s_owner, (int32_t)s_y, fin_done, fin_rid, has_final, s_wf_scr_was_pressed);
                    if (st->has_last && s_y != st->last_y && has_final) {
                        uint32_t sp = (uint32_t)(now_us - st->last_ts_us);
                        if (sp <= 250000U) {
                            st->count++;
                            if (sp > 25000U) st->gt_25ms++;
                            if (sp > 33000U) st->gt_33ms++;
                            if (s_wf_scr_was_pressed) {
                                st->drag_cnt++;
                                if (st->drag_sp_n < WFS_SCR_STAT_CAP) st->drag_sp[st->drag_sp_n++] = sp;
                            } else {
                                st->coast_cnt++;
                                if (st->coast_sp_n < WFS_SCR_STAT_CAP) st->coast_sp[st->coast_sp_n++] = sp;
                            }
                            wf_scr_ev_t *ev = &s_wf_scr_ev[s_wf_scr_ev_seq % WFS_SCR_EV_CAP];
                            s_wf_scr_ev_seq++;
                            ev->ts_us = now_us;
                            ev->owner = (uint8_t)s_owner;
                            ev->is_drag = s_wf_scr_was_pressed;
                            ev->y = (int16_t)s_y;
                            ev->dy = (int16_t)(s_y - st->last_y);
                            ev->spacing_us = sp;
                            ev->handler_us = frame_dt;
                            ev->te_wait_us = s_cur_te_wait_us;
                            ev->age_us = (s_wf_scr_was_pressed && s_wf_scr_last_sample_ts > 0) ? (uint32_t)(t1 - s_wf_scr_last_sample_ts) : 0;
                            ev->area_px = (uint32_t)(s_last_flushed_area_w * s_last_flushed_area_h);
                        }
                        st->last_ts_us = now_us;
                    } else if (!st->has_last) {
                        st->has_last = true;
                        st->last_ts_us = now_us;
                    }
                    st->last_y = (int16_t)s_y;
                }
            }
#if WF_FRAME_TRACE
            wf_trace_post_handler(frame_dt);
#endif
            if (s_wfs_stats.active && !s_wfs_stats.is_cached && ui_main_tileview) {
                int16_t sx = lv_obj_get_scroll_x(ui_main_tileview);
                int16_t sy = lv_obj_get_scroll_y(ui_main_tileview);
                uint32_t now_us = (uint32_t)t1;
                if (sx != s_wfs_stats.live_last_scroll_x || sy != s_wfs_stats.live_last_scroll_y) {
                    s_wfs_stats.live_last_scroll_x = sx;
                    s_wfs_stats.live_last_scroll_y = sy;
                    if (s_wfs_stats.first_band_us == 0) s_wfs_stats.first_band_us = now_us;
                    s_wfs_stats.unique_updates++;
                    if (s_wfs_stats.last_update_us > 0 && s_wfs_stats.inter_cnt < WFS_STAT_CAP) {
                        s_wfs_stats.inter_us[s_wfs_stats.inter_cnt++] = (now_us - s_wfs_stats.last_update_us);
                    }
                    s_wfs_stats.last_update_us = now_us;
                } else if (s_wfs_stats.live_was_pressed) {
                    s_wfs_stats.stationary_holds++;
                }
                if (s_wfs_stats.live_saw_release && lv_anim_count_running() == 0) {
                    s_wfs_stats.settle_done_us = now_us;
                    if (s_wfs_stats.unique_updates > 0) {
                        wfs_print_drag_report("native");
                    } else {
                        s_wfs_stats.active = false;
                    }
                }
            }
            if (s_wfs_arb.mode == WFS_MODE_CACHED && delay_ms > 0) {
                wfs_warm_caches_if_idle();
            }

            int64_t now = esp_timer_get_time();

            // Collect deep profiler samples during active swipe whenever work was done
            if (diag_phase == 2 && (delay_ms == 0 || frame_dt > 1000)) {
                if (s_frame_idx < DIAG_SAMPLES) {
                    frame_prof_t *p = &s_prof_samples[s_frame_idx++];
                    p->total_us = frame_dt;
                    p->te_wait_us = s_cur_te_wait_us;
                    p->dma_wait_us = s_cur_dma_wait_us;
                    p->spi_cmd_us = s_cur_spi_cmd_us;
                    p->queue_block_us = s_cur_queue_block_us;
                    p->dma_transfer_us = s_cur_dma_transfer_us;
                    p->tile_idx = (uint8_t)current_tile_test;

                    uint32_t overhead = s_cur_te_wait_us + s_cur_dma_wait_us + s_cur_spi_cmd_us + s_cur_queue_block_us;
                    p->render_us = (frame_dt > overhead) ? (frame_dt - overhead) : 0;
                }
                // Reset per-frame accumulators
                s_cur_te_wait_us = 0;
                s_cur_dma_wait_us = 0;
                s_cur_spi_cmd_us = 0;
                s_cur_queue_block_us = 0;
                s_cur_dma_transfer_us = 0;
            }

            // Diagnostic Phase State Machine
            if (diag_phase == 0) {
                if (now - diag_start_time >= 3000000ULL) {
                    diag_phase = 1;
                    diag_start_time = now;
                    fps_last_time = now;
                    s_full_rendered_frames = 0;
                    ESP_LOGI(TAG, ">>> [DIAGNOSTIC] Starting Phase 1: PURE IDLE Benchmark (10s, overlays off)...");
                }
            } else if (diag_phase == 1) {
                if (now - fps_last_time >= 1000000ULL) {
                    // Real FPS = actual rendered frames presented to panel per second
                    float real_fps = (float)s_full_rendered_frames * 1000000.0f / (float)(now - fps_last_time);
                    s_full_rendered_frames = 0;
                    fps_last_time = now;
                    uint32_t cpu = 100 - lv_timer_get_idle();
                    if (s_idle_idx < 10) {
                        s_idle_fps_samples[s_idle_idx] = real_fps;
                        s_idle_cpu_samples[s_idle_idx] = (float)cpu;
                        s_idle_idx++;
                        printf("[DIAG IDLE %d/10] Real FPS: %.1f, Pure Idle CPU: %u%%\n", s_idle_idx, real_fps, (unsigned)cpu);
                        fflush(stdout);
                    }
                    if (s_idle_idx >= 10) {
                        diag_phase = 2;
                        diag_start_time = now;
                        fps_last_time = now;
                        s_full_rendered_frames = 0;
                        last_swipe_anim_time = now;
                        ESP_LOGI(TAG, ">>> [DIAGNOSTIC] Starting Phase 2: ACTIVE SWIPE Benchmark (Async DMA + TE Pipeline, 500 samples)...\n");
                    }
                }
            } else if (diag_phase == 2) {
                if (now - last_swipe_anim_time >= 750000ULL) {
                    last_swipe_anim_time = now;
                    swipe_step = (swipe_step + 1) % 6;
                    uint8_t target_col = 1;
                    switch (swipe_step) {
                        case 0: target_col = 1; current_tile_test = 1; break;
                        case 1: target_col = 2; current_tile_test = 2; break;
                        case 2: target_col = 1; current_tile_test = 1; break;
                        case 3: target_col = 0; current_tile_test = 0; break;
                        case 4: target_col = 1; current_tile_test = 1; break;
                        case 5: target_col = 2; current_tile_test = 2; break;
                    }
                    if (ui_main_tileview) {
                        lv_obj_set_tile_id(ui_main_tileview, target_col, 1, LV_ANIM_ON);
                    }
                }

                if (now - fps_last_time >= 1000000ULL) {
                    float real_fps = (float)s_full_rendered_frames * 1000000.0f / (float)(now - fps_last_time);
                    s_full_rendered_frames = 0;
                    fps_last_time = now;
                    uint32_t cpu = 100 - lv_timer_get_idle();
                    if (s_swipe_sec_idx < 15) {
                        s_swipe_fps_samples[s_swipe_sec_idx] = real_fps;
                        s_swipe_cpu_samples[s_swipe_sec_idx] = (float)cpu;
                        s_swipe_sec_idx++;
                        printf("[DIAG SWIPE %d] Samples: %d/500 | Real Flush FPS: %.1f, CPU: %u%%\n",
                               s_swipe_sec_idx, s_frame_idx, real_fps, (unsigned)cpu);
                        fflush(stdout);
                    }
                }

                if (s_frame_idx >= DIAG_SAMPLES && !s_diag_done) {
                    s_diag_done = true;
                    diag_phase = 3;
                    print_diagnostics_report();
                    run_attribution_audit();
                }
            } else {
                if (now - fps_last_time >= 1000000ULL) {
                    s_full_rendered_frames = 0;
                    fps_last_time = now;
                }
            }

        // Apply any pending brightness changes while LVGL mutex is held and pipeline is clean
        display_apply_pending_brightness();

        xSemaphoreGive(lvgl_mutex);

        if (delay_ms == 0) {
            taskYIELD();
        } else {
            if (delay_ms > 5) delay_ms = 5;
            vTaskDelay(pdMS_TO_TICKS(delay_ms));
        }
    } else {
        taskYIELD();
    }
}
}

static void bright_slider_event_cb(lv_event_t *e) {
    lv_obj_t *slider = lv_event_get_target(e);
    if (slider) {
        int32_t val = lv_slider_get_value(slider);
        if (val < 10) val = 10;
        if (val > 100) val = 100;
        if (val == (int32_t)dm_get_brightness_pct()) return;

        uint8_t d_bright = dm_bright_pct_to_hw((uint8_t)val);
        display_set_brightness(d_bright);
        dm_set_brightness_pct((uint8_t)val);
        pwr_set_active_brightness(d_bright);
        ui_core_refresh_live();
        ESP_LOGD(TAG, "AMOLED Brightness adjusted: %ld%% (raw 0x%02X)", (long)val, d_bright);
    }
}

static void pwr_mode_btn_event_cb(lv_event_t *e) {
    pwr_mode_t mode = (pwr_mode_t)(uintptr_t)lv_event_get_user_data(e);
    pwr_manager_set_mode(mode);
}

static void abt_reboot_event_cb(lv_event_t *e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        ESP_LOGW(TAG, "User requested reboot from About screen");
        esp_restart();
    }
}

static void wifi_add_net_event_cb(lv_event_t *e) {
    ESP_LOGI(TAG, "User clicked Wi-Fi scan, starting fast Wi-Fi scan...");
    wifi_manager_start_scan();
}

// ---------------------------------------------------------------------------
// UI Integration Initializer
// ---------------------------------------------------------------------------
void ui_integration_init(void) {
    ESP_LOGI(TAG, "Initializing LVGL v8 Core & PSRAM Full-Screen Double Buffers...");

    if (!lvgl_mutex) {
        lvgl_mutex = xSemaphoreCreateMutex();
    }

    // 1. Initialize Hardware CO5300 Display Driver @ 80MHz
    ESP_ERROR_CHECK(display_co5300_init());

    // 2. Initialize LVGL Core
    lv_init();

    s_panel_requests = xQueueCreate(1, sizeof(panel_request_t));
    s_panel_replies = xQueueCreate(1, sizeof(bool));
    ESP_ERROR_CHECK(lvgl_mutex && s_panel_requests && s_panel_replies ? ESP_OK : ESP_ERR_NO_MEM);

    // High-Resolution 1ms Periodic Tick Timer for LVGL
    const esp_timer_create_args_t tick_timer_args = {
        .callback = &lv_tick_task,
        .name = "lv_tick_timer"
    };
    ESP_ERROR_CHECK(esp_timer_create(&tick_timer_args, &s_tick_timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(s_tick_timer, 1000)); // 1ms

    // 3. Allocate Double Buffers strictly in Internal DMA RAM for ultra-low latency & zero-copy QSPI DMA
    int lines = LVGL_BUF_LINES;
    size_t buf_pixels = LCD_W * lines;
    size_t buf_bytes  = buf_pixels * sizeof(lv_color_t);

    buf1 = (lv_color_t *)heap_caps_malloc(buf_bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA);
    buf2 = (lv_color_t *)heap_caps_malloc(buf_bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA);

    while ((!buf1 || !buf2 || heap_caps_get_free_size(MALLOC_CAP_INTERNAL) < (40 * 1024)) && lines > 20) {
        if (buf1) { free(buf1); buf1 = NULL; }
        if (buf2) { free(buf2); buf2 = NULL; }
        lines -= 4;
        buf_pixels = LCD_W * lines;
        buf_bytes  = buf_pixels * sizeof(lv_color_t);
        buf1 = (lv_color_t *)heap_caps_malloc(buf_bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA);
        buf2 = (lv_color_t *)heap_caps_malloc(buf_bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA);
    }

    ESP_LOGI(TAG, "Allocated LVGL double buffers in Internal DMA SRAM (%d lines, %zu bytes each)", lines, buf_bytes);

    ESP_ERROR_CHECK(buf1 && buf2 ? ESP_OK : ESP_ERR_NO_MEM);
    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, buf_pixels);

    // 4. Register Display Driver with Hardware Coordinate Rounder
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = LCD_W;
    disp_drv.ver_res = LCD_H;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.rounder_cb = my_rounder_cb; // Force 2-pixel aligned dirty areas
    s_wfs_buf_lines = lines;
    display_buf_register(0, buf1);
    display_buf_register(1, buf2);
    wfs_arb_init(&s_wfs_arb);
    wfs_arb_set_mode(&s_wfs_arb, WFS_MODE_CACHED);
    s_wf_render_mode = WF_RENDER_CACHED;
    display_set_flush_ready_cb(wf_on_flush_ready);
    disp_drv.wait_cb = my_disp_wait_cb;
#if WF_FRAME_TRACE
    s_wf_actual_buf_lines = lines;
    disp_drv.render_start_cb = wf_render_start_cb;
    s_wf_rec_buf = (wf_refresh_rec_t *)heap_caps_malloc(WF_TRACE_MAX_RECORDS * sizeof(wf_refresh_rec_t), MALLOC_CAP_SPIRAM);
    s_wf_inter_buf = (uint32_t *)heap_caps_malloc(WF_TRACE_MAX_RECORDS * sizeof(uint32_t), MALLOC_CAP_SPIRAM);
    s_wf_band_buf = (wf_band_rec_t *)heap_caps_malloc(WF_BAND_TRACE_CAP * sizeof(wf_band_rec_t), MALLOC_CAP_SPIRAM);
    wf_trace_acct_init(&s_wf_acct, s_wf_rec_buf, s_wf_inter_buf,
                       (s_wf_rec_buf && s_wf_inter_buf) ? WF_TRACE_MAX_RECORDS : 0,
                       s_wf_band_buf, s_wf_band_buf ? WF_BAND_TRACE_CAP : 0);
    display_set_tx_result_cb(wf_on_tx_result);
#endif
    disp_drv.draw_buf = &draw_buf;
    disp_drv.full_refresh = 0;
    disp_drv.direct_mode = 0;
    disp_drv.sw_rotate = 0;
    lv_disp_drv_register(&disp_drv);

    // 5. Register Touch Driver (800ms long press for Galaxy Watch picker)
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touch_read_cb;
    indev_drv.long_press_time = 800;
    s_touch_indev = lv_indev_drv_register(&indev_drv);

    // 6. Initialize Watch OS v2 UI (6 Watchfaces + 5-Tile Core + Lazy Sub-Apps)
    ui_init();
    ui_aod_init();
    wf_adapter_init_font_inter_med_28(&s_wf_font);
    wf_sg_init(&s_wf_sg);
    wf_lc_init(&s_wf_lc);
    wf_ld_init(&s_wf_ld);
    wf_sp_reset(&s_wf_lc_prof);
    wf_lc_init(&s_wf_wc);
    wf_ld_init(&s_wf_wd);
    wf_sp_reset(&s_wf_wc_prof);
    for (int i = 0; i < 4; i++) wf_sp_reset(&s_wf_scr_prof[i]);
    if (ui_tile_widgets_obj) {
        lv_obj_add_event_cb(ui_tile_widgets_obj, wfs_tile_scroll_event_cb, LV_EVENT_SCROLL_BEGIN, (void *)(uintptr_t)WFS_TILE_WIDGETS);
        lv_obj_add_event_cb(ui_tile_widgets_obj, wfs_tile_scroll_event_cb, LV_EVENT_SCROLL, (void *)(uintptr_t)WFS_TILE_WIDGETS);
        lv_obj_add_event_cb(ui_tile_widgets_obj, wfs_tile_scroll_event_cb, LV_EVENT_SCROLL_END, (void *)(uintptr_t)WFS_TILE_WIDGETS);
        lv_obj_add_event_cb(ui_tile_widgets_obj, wfs_tile_scroll_event_cb, LV_EVENT_DELETE, (void *)(uintptr_t)WFS_TILE_WIDGETS);
    }
    if (ui_tile_launcher_obj) {
        lv_obj_add_event_cb(ui_tile_launcher_obj, wfs_tile_scroll_event_cb, LV_EVENT_SCROLL_BEGIN, (void *)(uintptr_t)WFS_TILE_LAUNCHER);
        lv_obj_add_event_cb(ui_tile_launcher_obj, wfs_tile_scroll_event_cb, LV_EVENT_SCROLL, (void *)(uintptr_t)WFS_TILE_LAUNCHER);
        lv_obj_add_event_cb(ui_tile_launcher_obj, wfs_tile_scroll_event_cb, LV_EVENT_SCROLL_END, (void *)(uintptr_t)WFS_TILE_LAUNCHER);
        lv_obj_add_event_cb(ui_tile_launcher_obj, wfs_tile_scroll_event_cb, LV_EVENT_DELETE, (void *)(uintptr_t)WFS_TILE_LAUNCHER);
        lv_obj_add_event_cb(ui_tile_launcher_obj, wflauncher_draw_main_cb, LV_EVENT_DRAW_MAIN, NULL);
        lv_obj_add_event_cb(ui_tile_launcher_obj, wflauncher_delete_cb, LV_EVENT_DELETE, NULL);
    }
    if (ui_notif_get_scroll_obj()) {
        lv_obj_add_event_cb(ui_notif_get_scroll_obj(), wfs_tile_scroll_event_cb, LV_EVENT_SCROLL_BEGIN, (void *)(uintptr_t)WFS_TILE_NOTIF);
        lv_obj_add_event_cb(ui_notif_get_scroll_obj(), wfs_tile_scroll_event_cb, LV_EVENT_SCROLL, (void *)(uintptr_t)WFS_TILE_NOTIF);
        lv_obj_add_event_cb(ui_notif_get_scroll_obj(), wfs_tile_scroll_event_cb, LV_EVENT_SCROLL_END, (void *)(uintptr_t)WFS_TILE_NOTIF);
        lv_obj_add_event_cb(ui_notif_get_scroll_obj(), wfs_tile_scroll_event_cb, LV_EVENT_DELETE, (void *)(uintptr_t)WFS_TILE_NOTIF);
    }

    // 7. Bind Control Center Brightness Slider (ui_cc_bright_slider)
    if (ui_cc_bright_slider) {
        uint8_t boot_bri = dm_get_brightness_pct();
        uint8_t boot_hw = dm_bright_pct_to_hw(boot_bri);
        lv_slider_set_range(ui_cc_bright_slider, 10, 100);
        lv_slider_set_value(ui_cc_bright_slider, boot_bri, LV_ANIM_OFF);
        lv_obj_add_event_cb(ui_cc_bright_slider, bright_slider_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
        display_set_brightness(boot_hw);
        pwr_set_active_brightness(boot_hw);
    }

    // 9. Floating FPS Counter removed for clean production UI
    (void)fps_label;

    // 10. Unused legacy handler silencers
    (void)abt_reboot_event_cb;
    (void)pwr_mode_btn_event_cb;
    (void)wifi_add_net_event_cb;

    lvgl_ready = true;
    s_lvgl_hb_ms = ui_now_ms();
    if (!s_lvgl_wdt_timer) {
        const esp_timer_create_args_t wdt_args = {
            .callback = lvgl_wdt_cb,
            .name = "lvgl_wdt",
            .skip_unhandled_events = true,
        };
        ESP_ERROR_CHECK(esp_timer_create(&wdt_args, &s_lvgl_wdt_timer));
        ESP_ERROR_CHECK(esp_timer_start_periodic(s_lvgl_wdt_timer, 2000000ULL));
    }

    // 8. Spawn LVGL Display Task on Core 1 (Priority 5)
    BaseType_t task_ok = xTaskCreatePinnedToCore(lvgl_display_task, "lvgl_task", 12288,
        NULL,
        5,
        &s_display_task,
        1 // Pinned to Core 1
    );
    if (task_ok != pdPASS) {
        lvgl_ready = false;
        ESP_LOGE(TAG, "CRITICAL: Failed to create lvgl_task! Free internal SRAM: %zu",
                 heap_caps_get_free_size(MALLOC_CAP_INTERNAL));
    }

    ESP_ERROR_CHECK(task_ok == pdPASS ? ESP_OK : ESP_ERR_NO_MEM);
    ESP_LOGI(TAG, "LVGL Integration initialized successfully on Core 1 (CMF Watch Pro @ 80MHz)");
}


// ---------------------------------------------------------------------------
// Interactive Screen Navigation Handlers
// ---------------------------------------------------------------------------
void ui_event_back_to_settings(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        ui_apps_open("settings_main");
    }
}

void ui_event_back_to_home(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        ui_apps_close_to_home();
    }
}

static bool wfs_patch_home_area(const lv_area_t *area) {
    if (!ui_tile_home_obj || !s_wfs_cache[WFS_TILE_HOME] || !s_wfs_cache_valid[WFS_TILE_HOME] || !s_wfs_patch_buf || !area) {
        return false;
    }
    lv_area_t obj_area;
    lv_obj_get_coords(ui_tile_home_obj, &obj_area);
    lv_coord_t y1 = (lv_coord_t)(area->y1 - obj_area.y1);
    lv_coord_t y2 = (lv_coord_t)(area->y2 - obj_area.y1);
    if (y1 < 0) y1 = 0;
    if (y2 >= LCD_H) y2 = LCD_H - 1;
    if (y2 < y1 || (y2 - y1 + 1) > 52) return false;

    int16_t row_h = (int16_t)(y2 - y1 + 1);
    size_t row_bytes = (size_t)LCD_W * (size_t)row_h * sizeof(uint16_t);
    lv_area_t patch_area = {
        .x1 = obj_area.x1,
        .y1 = (lv_coord_t)(obj_area.y1 + y1),
        .x2 = (lv_coord_t)(obj_area.x1 + LCD_W - 1),
        .y2 = (lv_coord_t)(obj_area.y1 + y2)
    };
    memset(s_wfs_patch_buf, 0x00, row_bytes);

    lv_disp_t *obj_disp = lv_obj_get_disp(ui_tile_home_obj);
    if (!obj_disp || !obj_disp->driver) return false;
    lv_disp_drv_t drv;
    lv_disp_drv_init(&drv);
    drv.hor_res = lv_disp_get_hor_res(obj_disp);
    drv.ver_res = lv_disp_get_ver_res(obj_disp);
    lv_disp_drv_use_generic_set_px_cb(&drv, LV_IMG_CF_TRUE_COLOR);

    lv_disp_t fake_disp;
    memset(&fake_disp, 0, sizeof(fake_disp));
    fake_disp.driver = &drv;

    lv_draw_ctx_t *draw_ctx = lv_mem_alloc(obj_disp->driver->draw_ctx_size);
    if (!draw_ctx) return false;
    obj_disp->driver->draw_ctx_init(fake_disp.driver, draw_ctx);
    fake_disp.driver->draw_ctx = draw_ctx;
    draw_ctx->clip_area = &patch_area;
    draw_ctx->buf_area = &patch_area;
    draw_ctx->buf = (void *)s_wfs_patch_buf;
    drv.draw_ctx = draw_ctx;

    lv_disp_t *refr_ori = _lv_refr_get_disp_refreshing();
    _lv_refr_set_disp_refreshing(&fake_disp);
    lv_obj_redraw(draw_ctx, ui_tile_home_obj);
    _lv_refr_set_disp_refreshing(refr_ori);

    obj_disp->driver->draw_ctx_deinit(fake_disp.driver, draw_ctx);
    lv_mem_free(draw_ctx);

    memcpy(s_wfs_cache[WFS_TILE_HOME] + (size_t)y1 * LCD_W, s_wfs_patch_buf, row_bytes);
    s_wfs_cache_gen[WFS_TILE_HOME]++;
    s_wfs_cache_sync_us = (uint32_t)esp_timer_get_time();
    return true;
}

void ui_update_time(uint8_t hour, uint8_t min, uint8_t sec, const char *date_str) {
    if (!lvgl_ready || s_display_sleeping) return;
    if (!ui_lvgl_lock()) return;
    if (s_display_sleeping || !ui_is_on_home()) { ui_lvgl_unlock(); return; }

    static int s_last_h = -1, s_last_m = -1, s_last_s = -1, s_last_wf = -1;
    static char s_last_date[32] = "";
    uint8_t active_wf = ui_wf_get_active();
    bool date_chg = false;
    if (date_str && strncmp(s_last_date, date_str, sizeof(s_last_date) - 1) != 0) {
        strncpy(s_last_date, date_str, sizeof(s_last_date) - 1);
        s_last_date[sizeof(s_last_date) - 1] = '\0';
        date_chg = true;
    }
    bool full_chg = (hour != s_last_h || min != s_last_m || date_chg || active_wf != s_last_wf);
    bool sec_chg  = (sec != s_last_s);

    if (full_chg || (sec_chg && ui_wf_shows_seconds())) {
        lv_area_t old_sec = {0}, new_sec = {0};
        bool have_old = (!full_chg) && ui_wf_get_sec_bounds(&old_sec);
        s_last_h = hour;
        s_last_m = min;
        s_last_s = sec;
        s_last_wf = active_wf;
        ui_wf_update_time(hour, min, sec, s_last_date);
        if (full_chg) {
            wfs_mark_tile_dirty(WFS_TILE_HOME, "time");
        } else if (!wfs_arb_is_busy(&s_wfs_arb) && ui_wf_get_sec_bounds(&new_sec)) {
            bool patched = true;
            if (have_old) patched = wfs_patch_home_area(&old_sec) && patched;
            patched = wfs_patch_home_area(&new_sec) && patched;
            if (!patched) {
                wfs_mark_tile_dirty(WFS_TILE_HOME, "sec");
            }
        }
    } else if (sec_chg) {
        /* Active watchface hides seconds: skip widget churn and full Home snapshot. */
        s_last_s = sec;
    }

    ui_lvgl_unlock();
}

void ui_update_battery(float voltage, float percentage, bool is_charging) {
    (void)voltage;
    (void)is_charging;
    if (!lvgl_ready || s_display_sleeping) return;
    if (percentage > 100.0f) percentage = 100.0f;
    if (percentage < 0.0f) percentage = 0.0f;

    uint8_t pct_i = (uint8_t)(percentage + 0.5f);
    if (!ui_lvgl_lock()) return;
    bool batt_chg = (pct_i != s_cur_batt);
    s_cur_batt = pct_i;
    ui_wf_update_metrics(s_cur_steps, s_cur_bpm, s_cur_batt, ble_manager_is_connected());
    ui_core_refresh_live();
    if (batt_chg) wfs_mark_tile_dirty(WFS_TILE_HOME, "batt");
    ui_lvgl_unlock();
}

void ui_update_health(uint32_t steps, uint16_t bpm, uint8_t spo2, uint16_t co2) {
    (void)spo2;
    (void)co2;
    if (!lvgl_ready || s_display_sleeping) return;
    if (!ui_lvgl_lock()) return;
    bool h_chg = (steps != s_cur_steps || bpm != s_cur_bpm);
    s_cur_steps = steps;
    s_cur_bpm = bpm;
    ui_wf_update_metrics(s_cur_steps, s_cur_bpm, s_cur_batt, ble_manager_is_connected());
    ui_core_refresh_live();
    if (h_chg) {
        wfs_mark_tile_dirty(WFS_TILE_HOME, "health");
        wfs_mark_tile_dirty(WFS_TILE_WIDGETS, "health");
    }
    ui_lvgl_unlock();
}

void ui_update_imu(float ax_g, float ay_g) {
    if (!lvgl_ready || !ui_lvgl_lock()) return;
    if (s_display_sleeping || !ui_is_on_home()) { ui_lvgl_unlock(); return; }
    ui_wf_update_imu_eyes(ax_g, ay_g);
    ui_lvgl_unlock();
}

void ui_music_tick(void) {
}

bool ui_is_display_sleeping(void) {
    return s_display_sleeping;
}

bool ui_is_on_home(void) {
    if (!ui_scr_main || lv_scr_act() != ui_scr_main) return false;
    if (!ui_main_tileview || !ui_tile_home_obj) return true;
    return lv_tileview_get_tile_act(ui_main_tileview) == ui_tile_home_obj;
}

// Exactly one caller at a time (power transition gate). Commands are copied,
// never pointers into an event task stack. A timeout cannot be followed by
// another request that might accidentally consume the late reply.
static bool panel_call(panel_request_t req) {
    if (!lvgl_ready || !s_display_task || xTaskGetCurrentTaskHandle() == s_display_task)
        return false;
    bool ok = false;
    uint32_t start = ui_now_ms();
    if (xQueueSend(s_panel_requests, &req, 0) != pdTRUE) return false;
    if (xQueueReceive(s_panel_replies, &ok, pdMS_TO_TICKS(WF_LVGL_FREEZE_TIMEOUT_MS)) != pdTRUE) {
        record_display_stall(ui_now_ms() - start);
        return false;
    }
    return ok;
}

bool ui_panel_sleep(void) {
    return panel_call((panel_request_t){.op=PANEL_SLEEP});
}
bool ui_panel_wake(uint8_t brightness, bool reset) {
    return panel_call((panel_request_t){.op=PANEL_WAKE, .brightness=brightness, .reset=reset});
}

static bool panel_clock(panel_op_t op, uint8_t h, uint8_t m, const char *date,
                        uint8_t soc, bool shift, uint8_t brightness) {
    panel_request_t req = {.op=op, .hour=h, .minute=m, .soc=soc,
                           .brightness=brightness, .shift=shift};
    snprintf(req.date, sizeof(req.date), "%s", date ? date : "--");
    return panel_call(req);
}

bool ui_aod_enter_and_render(uint8_t h, uint8_t m, const char *date, uint8_t soc, uint8_t brightness) {
    return panel_clock(PANEL_AOD_SHOW, h, m, date, soc, false, brightness);
}

bool ui_aod_render_tick(uint8_t h, uint8_t m, const char *date, uint8_t soc, bool shift, uint8_t brightness) {
    return panel_clock(PANEL_AOD_UPDATE, h, m, date, soc, shift, brightness);
}

void ui_sleep_screen(void) {
    pwr_state_request_off("ui");
}

void ui_wake_screen(void) {
    pwr_state_request_on("ui");
}

void ui_open_power_confirm(void) {
    if (!lvgl_ready) return;
    if (!ui_lvgl_lock()) return;
    ui_apps_open("sys_confirm");
    ui_lvgl_unlock();
}

void ui_power_off_now(void) {
    if (xTaskGetCurrentTaskHandle() != s_display_task) {
        s_shutdown_requested = true;
        pwr_state_request_on("shutdown");
        return;
    }
    main_persist_rtc_now();
    dm_flush_nvs();

    // Wait up to 2s for BTN_7 (GPIO 7) release BEFORE shutting down display/touch
    for (int i = 0; i < 100 && gpio_get_level(GPIO_NUM_7) == 0; i++) {
        vTaskDelay(pdMS_TO_TICKS(20));
    }
    if (gpio_get_level(GPIO_NUM_7) == 0) {
        printf("[PWR] BTN_7 stuck LOW! Aborting deep sleep to prevent wake loop.\n");
        fflush(stdout);
        ui_apps_close_to_home();
        return;
    }

    if (!display_sleep_enter()) return;
    s_display_sleeping = true;
    max30103_shutdown();
    touch_cst9217_sleep();
    lsm6dso_set_tilt_wake_enabled(false);
    lsm6dso_clear_tilt_int();
    gpio_hold_dis(LCD_EN_PIN);
    gpio_set_level(LCD_EN_PIN, 0);
    gpio_set_level(GPIO_NUM_41, 0);
    gpio_set_level(GPIO_NUM_38, 0);
    gpio_intr_disable(GPIO_NUM_5);
    gpio_intr_disable(GPIO_NUM_7);
    gpio_intr_disable(GPIO_NUM_15);
    gpio_intr_disable(GPIO_NUM_16);
    vTaskDelay(pdMS_TO_TICKS(100));

    printf("[PWR] Entering DEEP SLEEP (wake: BTN_7 GPIO7 LOW)...\n");
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(30));

    esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_ALL);
    esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON);
    rtc_gpio_init(GPIO_NUM_7);
    rtc_gpio_set_direction(GPIO_NUM_7, RTC_GPIO_MODE_INPUT_ONLY);
    rtc_gpio_pullup_en(GPIO_NUM_7);
    rtc_gpio_pulldown_dis(GPIO_NUM_7);
    esp_sleep_enable_ext1_wakeup_io((1ULL << GPIO_NUM_7), ESP_EXT1_WAKEUP_ANY_LOW);
    esp_deep_sleep_start();
}

void ui_tile_home(void) {
    if (!lvgl_ready) return;
    s_home_pending = true;
}

void ui_tile_control_center(void) {
    if (!lvgl_ready) return;
    if (!ui_lvgl_lock()) return;

    if (lv_scr_act() != ui_scr_main && ui_scr_main != NULL) {
        ui_return_home_screen();
    }

    if (ui_main_tileview) {
        ESP_LOGI(TAG, "Navigating to Control Center (1, 2)...");
        lv_obj_set_tile_id(ui_main_tileview, 1, 2, LV_ANIM_ON);
    }

    ui_lvgl_unlock();
}

void ui_tile_next(void) {
    if (!lvgl_ready || !ui_main_tileview) return;
    if (!ui_lvgl_lock()) return;

    if (lv_scr_act() != ui_scr_main && ui_scr_main != NULL) {
        ui_return_home_screen();
    }

    cur_h_tile_idx = (cur_h_tile_idx + 1) % H_TILE_COUNT;
    lv_obj_set_tile_id(ui_main_tileview, h_tiles[cur_h_tile_idx].col, h_tiles[cur_h_tile_idx].row, LV_ANIM_ON);

    ui_lvgl_unlock();
}

void ui_tile_prev(void) {
    if (!lvgl_ready || !ui_main_tileview) return;
    if (!ui_lvgl_lock()) return;

    if (lv_scr_act() != ui_scr_main && ui_scr_main != NULL) {
        ui_return_home_screen();
    }

    cur_h_tile_idx = (cur_h_tile_idx + H_TILE_COUNT - 1) % H_TILE_COUNT;
    lv_obj_set_tile_id(ui_main_tileview, h_tiles[cur_h_tile_idx].col, h_tiles[cur_h_tile_idx].row, LV_ANIM_ON);

    ui_lvgl_unlock();
}

static lv_obj_t *s_vol_hud = NULL;
static lv_obj_t *s_vol_slider = NULL;
static lv_obj_t *s_vol_pct_lbl = NULL;
static lv_timer_t *s_vol_hide_timer = NULL;

static void vol_hide_timer_cb(lv_timer_t *t) {
    (void)t;
    if (s_vol_hud) lv_obj_add_flag(s_vol_hud, LV_OBJ_FLAG_HIDDEN);
    if (s_vol_hide_timer) {
        lv_timer_del(s_vol_hide_timer);
        s_vol_hide_timer = NULL;
    }
}

static void vol_hud_slider_cb(lv_event_t *e) {
    lv_obj_t *sl = lv_event_get_target(e);
    if (!sl) return;
    int32_t v = lv_slider_get_value(sl);
    if (s_vol_pct_lbl) {
        char b[8];
        snprintf(b, sizeof(b), "%ld%%", (long)v);
        lv_label_set_text(s_vol_pct_lbl, b);
    }
    char cmd[20];
    snprintf(cmd, sizeof(cmd), "CMD|VOL|%ld", (long)v);
    ble_manager_send_cmd(cmd);
    if (s_vol_hide_timer) lv_timer_reset(s_vol_hide_timer);
}

void ui_show_volume_hud(uint8_t vol_pct) {
    if (!lvgl_ready || s_display_sleeping) return;
    if (vol_pct > 100) vol_pct = 100;
    if (!ui_lvgl_lock()) return;

    if (!s_vol_hud) {
        lv_obj_t *top = lv_layer_top();
        s_vol_hud = lv_obj_create(top);
        lv_obj_remove_style_all(s_vol_hud);
        lv_obj_set_pos(s_vol_hud, 35, 22);
        lv_obj_set_size(s_vol_hud, 340, 102);
        lv_obj_set_style_bg_color(s_vol_hud, lv_color_hex(0x141416), LV_PART_MAIN);
        lv_obj_set_style_bg_opa(s_vol_hud, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_radius(s_vol_hud, 24, LV_PART_MAIN);
        lv_obj_set_style_border_width(s_vol_hud, 1, LV_PART_MAIN);
        lv_obj_set_style_border_color(s_vol_hud, lv_color_hex(0x2C2C30), LV_PART_MAIN);
        lv_obj_clear_flag(s_vol_hud, LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_t *ico = lv_img_create(s_vol_hud);
        lv_img_set_src(ico, &ui_ic_play);
        lv_obj_set_pos(ico, 18, 12);
        lv_obj_set_style_img_recolor(ico, lv_color_hex(0xFF4F00), LV_PART_MAIN);
        lv_obj_set_style_img_recolor_opa(ico, LV_OPA_COVER, LV_PART_MAIN);

        lv_obj_t *title = lv_label_create(s_vol_hud);
        lv_label_set_text(title, "VOLUME");
        lv_obj_set_pos(title, 62, 16);
        lv_obj_set_style_text_font(title, &ui_font_inter_sb_22, LV_PART_MAIN);
        lv_obj_set_style_text_color(title, lv_color_hex(0x8E8E93), LV_PART_MAIN);

        s_vol_pct_lbl = lv_label_create(s_vol_hud);
        lv_obj_set_pos(s_vol_pct_lbl, 232, 16);
        lv_obj_set_size(s_vol_pct_lbl, 88, 26);
        lv_obj_set_style_text_align(s_vol_pct_lbl, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
        lv_obj_set_style_text_font(s_vol_pct_lbl, &ui_font_inter_sb_22, LV_PART_MAIN);
        lv_obj_set_style_text_color(s_vol_pct_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);

        s_vol_slider = lv_slider_create(s_vol_hud);
        lv_obj_set_pos(s_vol_slider, 22, 60);
        lv_obj_set_size(s_vol_slider, 296, 16);
        lv_slider_set_range(s_vol_slider, 0, 100);
        lv_obj_set_ext_click_area(s_vol_slider, 20);
        lv_obj_set_style_bg_color(s_vol_slider, lv_color_hex(0x2C2C30), LV_PART_MAIN);
        lv_obj_set_style_bg_opa(s_vol_slider, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_radius(s_vol_slider, 8, LV_PART_MAIN);
        lv_obj_set_style_bg_color(s_vol_slider, lv_color_hex(0xFF4F00), LV_PART_INDICATOR);
        lv_obj_set_style_bg_opa(s_vol_slider, LV_OPA_COVER, LV_PART_INDICATOR);
        lv_obj_set_style_radius(s_vol_slider, 8, LV_PART_INDICATOR);
        lv_obj_set_style_bg_color(s_vol_slider, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
        lv_obj_set_style_bg_opa(s_vol_slider, LV_OPA_COVER, LV_PART_KNOB);
        lv_obj_set_style_pad_all(s_vol_slider, 5, LV_PART_KNOB);
        lv_obj_add_event_cb(s_vol_slider, vol_hud_slider_cb, LV_EVENT_VALUE_CHANGED, NULL);
    }

    char buf[8];
    snprintf(buf, sizeof(buf), "%u%%", (unsigned)vol_pct);
    if (s_vol_pct_lbl) lv_label_set_text(s_vol_pct_lbl, buf);
    if (s_vol_slider) lv_slider_set_value(s_vol_slider, vol_pct, LV_ANIM_OFF);
    lv_obj_clear_flag(s_vol_hud, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(s_vol_hud);

    if (s_vol_hide_timer) {
        lv_timer_reset(s_vol_hide_timer);
    } else {
        s_vol_hide_timer = lv_timer_create(vol_hide_timer_cb, 2500, NULL);
    }
    ui_lvgl_unlock();
}

void ui_update_wifi_scan_results(uint16_t count, const void *ap_list_ptr) {
    (void)count;
    (void)ap_list_ptr;
}

#if WF_FRAME_TRACE
static void wf_print_summary(const wf_trace_summary_t *s) {
    printf("[WFTRACE][%s][own=%d fresh=%d] dur=%.1fms start=%lu sub=%lu done=%lu fail=%lu full=%lu part=%lu y0=%lu bands=%lu px=%llu\n",
           wf_workload_name(s->workload), s_wf_ownership_en ? 1 : 0, s_wf_fresh_edge_en ? 1 : 0,
           s->active_duration_us / 1000.0,
           (unsigned long)s->started_refreshes, (unsigned long)s->submitted_refreshes,
           (unsigned long)s->completed_refreshes, (unsigned long)s->failed_refreshes,
           (unsigned long)s->full_refreshes, (unsigned long)s->partial_refreshes,
           (unsigned long)s->y0_flush_count, (unsigned long)s->total_bands,
           (unsigned long long)s->total_pixels);
    printf("  FPS=%.2f TE(n=%lu avg=%luus min=%lu max=%lu gaps=%lu wake=%lu) misses=%lu drop=%lu b_trunc=%lu tmo=%lu faults=%lu\n",
           s->tagged_fps, (unsigned long)s->te_samples, (unsigned long)s->te_avg_us,
           (unsigned long)s->te_min_us, (unsigned long)s->te_max_us,
           (unsigned long)s->te_gaps, (unsigned long)s->te_wake_gaps,
           (unsigned long)s->target_misses, (unsigned long)s->dropped_records,
           (unsigned long)s->band_truncated, (unsigned long)s->timeout_count,
           (unsigned long)display_get_tx_fault_count());
    printf("  inter(us) p50=%lu p95=%lu p99=%lu max=%lu | r2d(us) p50=%lu p95=%lu p99=%lu max=%lu\n",
           (unsigned long)s->inter_p50_us, (unsigned long)s->inter_p95_us,
           (unsigned long)s->inter_p99_us, (unsigned long)s->inter_max_us,
           (unsigned long)s->r2d_p50_us, (unsigned long)s->r2d_p95_us,
           (unsigned long)s->r2d_p99_us, (unsigned long)s->r2d_max_us);
    printf("  f2l(us) p50=%lu p95=%lu max=%lu | worst_gap=%luus | phase=[%lu..%lu]us\n",
           (unsigned long)s->f2l_p50_us, (unsigned long)s->f2l_p95_us, (unsigned long)s->f2l_max_us,
           (unsigned long)s->worst_gap_us, (unsigned long)s->phase_min_us, (unsigned long)s->phase_max_us);
    printf("  sums(us): te_wait=%lu queue=%lu dma_sum=%lu buf_wait=%lu | est_handler_res_avg=%luus\n",
           (unsigned long)s->te_wait_sum_us, (unsigned long)s->queue_sum_us,
           (unsigned long)s->dma_span_sum_us, (unsigned long)s->buf_wait_sum_us,
           (unsigned long)s->handler_res_avg_us);
    fflush(stdout);
}

static void wf_print_bands(void) {
    printf("=== WFTRACE BAND LOG (%zu / %zu, truncated=%lu) ===\n",
           s_wf_acct.band_cnt, s_wf_acct.band_cap, (unsigned long)s_wf_acct.band_truncated);
    size_t limit = (s_wf_acct.band_cnt > 42) ? 42 : s_wf_acct.band_cnt;
    for (size_t i = 0; i < limit; i++) {
        const wf_band_rec_t *b = &s_wf_acct.bands[i];
        uint32_t dur = (b->tx_end_us >= b->tx_start_us) ? (b->tx_end_us - b->tx_start_us) : 0;
        uint32_t phase = (uint32_t)(b->tx_start_us - b->te_ts_at_launch);
        printf("  r=%lu b=%u buf=%d [%d,%d..%d,%d] te=%lu/%lu ph=%luus dur=%luus gap=%luus late=%d ret=%u\n",
               (unsigned long)b->refresh_id, (unsigned)b->band_idx, (int)b->buf_id,
               b->x1, b->y1, b->x2, b->y2,
               (unsigned long)b->te_seq_at_launch, (unsigned long)b->target_te_seq,
               (unsigned long)phase, (unsigned long)dur,
               (unsigned long)b->inter_band_gap_us, b->late_start ? 1 : 0, (unsigned)b->te_wait_ret);
    }
    fflush(stdout);
}

static void wf_print_dump(void) {
    printf("\n=== WFTRACE CONFIG & MEMORY AUDIT ===\n");
    printf("Res=%dx%d | LVGL=%d.%d.%d | 16_SWAP=%d | LV_MEM_CUSTOM=%d | SNAPSHOT=%d | BufLines=%d | SPI=%d kHz\n",
           LCD_W, LCD_H, LVGL_VERSION_MAJOR, LVGL_VERSION_MINOR, LVGL_VERSION_PATCH,
           LV_COLOR_16_SWAP, LV_MEM_CUSTOM,
#ifdef LV_USE_SNAPSHOT
           LV_USE_SNAPSHOT,
#else
           0,
#endif
           s_wf_actual_buf_lines, display_get_spi_freq_khz());
    printf("Mode: own=%d fresh=%d prep_delay=%luus | Faults=%lu\n",
           s_wf_ownership_en ? 1 : 0, s_wf_fresh_edge_en ? 1 : 0,
           (unsigned long)s_wf_prep_delay_us, (unsigned long)display_get_tx_fault_count());
    printf("Internal Free=%zu Min=%zu MaxBlk=%zu | DMA Free=%zu MaxBlk=%zu | PSRAM Free=%zu Min=%zu MaxBlk=%zu\n",
           heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
           heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL),
           heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL),
           heap_caps_get_free_size(MALLOC_CAP_DMA),
           heap_caps_get_largest_free_block(MALLOC_CAP_DMA),
           heap_caps_get_free_size(MALLOC_CAP_SPIRAM),
           heap_caps_get_minimum_free_size(MALLOC_CAP_SPIRAM),
           heap_caps_get_largest_free_block(MALLOC_CAP_SPIRAM));
    for (int i = 1; i <= 6; i++) {
        if (s_wf_has_summary[i]) wf_print_summary(&s_wf_last_summary[i]);
    }
    printf("=====================================\n");
    fflush(stdout);
}

static inline uint16_t wf_swap565(uint16_t c) {
    return (uint16_t)((c >> 8) | (c << 8));
}

static void wf_fill_prep_pattern(uint16_t *img, int bar_x) {
    const uint16_t bg = 0x0000;
    const uint16_t bar = wf_swap565(0xFFFF);
    const uint16_t diag = wf_swap565(0xFD20); // Orange
    const uint16_t mark = wf_swap565(0x07E0); // Green top/bottom markers
    for (int y = 0; y < LCD_H; y++) {
        uint16_t *row = img + y * LCD_W;
        for (int x = 0; x < LCD_W; x++) {
            uint16_t c = bg;
            if (x >= bar_x && x < bar_x + 28) c = bar;
            int dx = (y * LCD_W) / LCD_H;
            if (abs(x - dx) <= 2) c = diag;
            if ((y < 12 || y >= LCD_H - 12) && (x % 40 < 20)) c = mark;
            row[x] = c;
        }
    }
}

static void wf_run_prepared_test(bool is_60hz) {
    size_t img_bytes = (size_t)LCD_W * LCD_H * sizeof(uint16_t);
    uint16_t *prep_a = (uint16_t *)heap_caps_malloc(img_bytes, MALLOC_CAP_SPIRAM);
    uint16_t *prep_b = (uint16_t *)heap_caps_malloc(img_bytes, MALLOC_CAP_SPIRAM);
    if (!prep_a || !prep_b || !buf1 || !buf2 || s_wf_actual_buf_lines <= 0) {
        printf("[WFTRACE] PREP alloc failed (PSRAM free=%zu)\n", heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
        if (prep_a) free(prep_a);
        if (prep_b) free(prep_b);
        return;
    }
    wf_fill_prep_pattern(prep_a, 80);
    wf_fill_prep_pattern(prep_b, 260);
    display_wait_flush_done();

    wf_workload_t wl = is_60hz ? WF_WL_PREP60 : WF_WL_PREP30;
    wf_trace_acct_begin(&s_wf_acct, wl, (uint32_t)esp_timer_get_time());
    uint32_t te_step = is_60hz ? 1U : 2U;
    uint32_t target_seq = 0, te_ts = 0;
    display_get_te_snapshot(&target_seq, &te_ts);
    target_seq += te_step;

    const int num_frames = is_60hz ? 120 : 60;
    const int band_lines = s_wf_actual_buf_lines;
    const int num_bands = (LCD_H + band_lines - 1) / band_lines;

    for (int f = 0; f < num_frames; f++) {
        uint32_t cur_seq = 0, cur_ts = 0;
        bool te_ok = display_wait_fresh_te(&cur_seq, &cur_ts, 35);
        while (te_ok && (int32_t)(cur_seq - target_seq) < 0) {
            te_ok = display_wait_fresh_te(&cur_seq, &cur_ts, 25);
        }
        if ((int32_t)(cur_seq - target_seq) > 0) {
            s_wf_acct.target_misses += (uint32_t)(cur_seq - target_seq);
        }
        target_seq = cur_seq + te_step;
        if (s_wf_prep_delay_us > 0) {
            esp_rom_delay_us(s_wf_prep_delay_us);
        }
        wf_trace_on_te_sample(&s_wf_acct, cur_seq, cur_ts);

        uint32_t rid = wf_trace_on_render_start(&s_wf_acct, (uint32_t)esp_timer_get_time());
        unsigned progress = (unsigned)((f * 14) % WF_W);
        for (int b = 0; b < num_bands; b++) {
            int buf_id = b & 1;
            uint16_t *dst = (uint16_t *)(buf_id == 0 ? buf1 : buf2);
            uint32_t t_w0 = (uint32_t)esp_timer_get_time();
            while (display_buf_get_state(buf_id) == DISP_BUF_QUEUED) {
                display_wait_flush_done();
            }
            int y = b * band_lines;
            int rows = (y + band_lines <= LCD_H) ? band_lines : (LCD_H - y);
            wf_slide_band(dst, (size_t)LCD_W * band_lines, prep_a, prep_b, WF_LEFT, progress, (unsigned)y, (unsigned)rows);
            display_wait_flush_done();
            uint32_t buf_wait = (uint32_t)esp_timer_get_time() - t_w0;
            uint32_t tx_start = (uint32_t)esp_timer_get_time();
            bool is_last = (b == num_bands - 1);
            display_draw_bitmap_async_tagged(0, (int16_t)y, dst, LCD_W, (int16_t)rows,
                                             WF_NON_LVGL_RID, (uint16_t)b, is_last);
            wf_trace_on_band_submit(&s_wf_acct, rid, (uint16_t)b, (int8_t)buf_id,
                                    0, (int16_t)y, LCD_W - 1, (int16_t)(y + rows - 1),
                                    is_last, te_ok, 0, target_seq - te_step, cur_seq, cur_ts,
                                    buf_wait, display_get_last_spi_cmd_time_us() + display_get_last_queue_block_time_us(),
                                    tx_start, (uint32_t)esp_timer_get_time());
        }
        display_wait_flush_done();
        wf_trace_on_render_end(&s_wf_acct, rid, (uint32_t)esp_timer_get_time() - s_wf_acct.records[s_wf_acct.record_cnt - 1].render_start_us);
    }

    display_wait_flush_done();
    wf_trace_acct_end(&s_wf_acct, (uint32_t)esp_timer_get_time());
    free(prep_a);
    free(prep_b);
    lv_obj_invalidate(lv_scr_act());

    uint32_t *scr_r2d = (uint32_t *)heap_caps_malloc(WF_TRACE_MAX_RECORDS * sizeof(uint32_t), MALLOC_CAP_SPIRAM);
    uint32_t *scr_int = (uint32_t *)heap_caps_malloc(WF_TRACE_MAX_RECORDS * sizeof(uint32_t), MALLOC_CAP_SPIRAM);
    uint32_t *scr_f2l = (uint32_t *)heap_caps_malloc(WF_TRACE_MAX_RECORDS * sizeof(uint32_t), MALLOC_CAP_SPIRAM);
    wf_trace_summarize(&s_wf_acct, &s_wf_last_summary[wl], scr_r2d, scr_int, scr_f2l);
    s_wf_has_summary[wl] = true;
    if (scr_r2d) free(scr_r2d);
    if (scr_int) free(scr_int);
    if (scr_f2l) free(scr_f2l);
    wf_print_summary(&s_wf_last_summary[wl]);
}

static void wf_trace_pre_handler(void) {
    if (s_wf_req_dump) {
        s_wf_req_dump = false;
        wf_print_dump();
    }
    if (s_wf_req_bands) {
        s_wf_req_bands = false;
        wf_print_bands();
    }
    if (!s_wf_acct.active && s_wf_req_wl != WF_WL_NONE) {
        wf_workload_t wl = s_wf_req_wl;
        s_wf_req_wl = WF_WL_NONE;
        if (wl == WF_WL_PREP30 || wl == WF_WL_PREP60) {
            wf_run_prepared_test(wl == WF_WL_PREP60);
            return;
        }
        if (ui_main_tileview && wl == WF_WL_SWEEP) {
            lv_obj_set_tile_id(ui_main_tileview, 1, 1, LV_ANIM_OFF);
            lv_refr_now(NULL);
        }
        display_wait_flush_done();
        s_wf_wl_start_ms = (uint32_t)(esp_timer_get_time() / 1000);
        s_wf_wl_last_step_ms = s_wf_wl_start_ms;
        s_wf_wl_step = 0;
        wf_trace_acct_begin(&s_wf_acct, wl, (uint32_t)esp_timer_get_time());
        printf("[WFTRACE] Started workload: %s (own=%d fresh=%d)\n",
               wf_workload_name(wl), s_wf_ownership_en ? 1 : 0, s_wf_fresh_edge_en ? 1 : 0);
        fflush(stdout);
    }
    if (!s_wf_acct.active) return;

    uint32_t now_ms = (uint32_t)(esp_timer_get_time() / 1000);
    if (s_wf_acct.workload == WF_WL_SWEEP && ui_main_tileview) {
        if (lv_anim_count_running() == 0 && (now_ms - s_wf_wl_last_step_ms) >= 16) {
            s_wf_wl_last_step_ms = now_ms;
            s_wf_wl_step++;
            uint8_t col = (s_wf_wl_step & 1U) ? 2 : 1; // Home (1,1) <-> Widgets (2,1)
            lv_obj_set_tile_id(ui_main_tileview, col, 1, LV_ANIM_ON);
        }
    } else if (s_wf_acct.workload == WF_WL_LOWER && s_wf_wl_step < 60) {
        s_wf_wl_step++;
        lv_area_t a = {0, 360, LCD_W - 1, 440};
        _lv_inv_area(lv_disp_get_default(), &a);
    } else if (s_wf_acct.workload == WF_WL_MULTI && s_wf_wl_step < 60) {
        s_wf_wl_step++;
        lv_area_t a1 = {10, 40, 200, 90};
        lv_area_t a2 = {210, 380, 400, 430};
        _lv_inv_area(lv_disp_get_default(), &a1);
        _lv_inv_area(lv_disp_get_default(), &a2);
    }
}

static void wf_trace_post_handler(uint32_t frame_dt) {
    if (s_wf_ownership_en) {
        display_wait_flush_done(); // Final reap after refresh so lv_disp_flush_ready is always balanced
    }
    if (!s_wf_acct.active) return;
    if (s_wf_cur_refresh_id != 0) {
        wf_trace_on_render_end(&s_wf_acct, s_wf_cur_refresh_id, frame_dt);
        s_wf_cur_refresh_id = 0;
    }
    uint32_t seq = 0, ts = 0;
    display_get_te_snapshot(&seq, &ts);
    wf_trace_on_te_sample(&s_wf_acct, seq, ts);

    uint32_t now_ms = (uint32_t)(esp_timer_get_time() / 1000);
    bool done = false;
    if (s_wf_acct.workload == WF_WL_IDLE && (now_ms - s_wf_wl_start_ms) >= 3000) done = true;
    if (s_wf_acct.workload == WF_WL_SWEEP && (now_ms - s_wf_wl_start_ms) >= 4000) done = true;
    if ((s_wf_acct.workload == WF_WL_LOWER || s_wf_acct.workload == WF_WL_MULTI) && s_wf_wl_step >= 60) done = true;

    if (done) {
        display_wait_flush_done();
        wf_trace_acct_end(&s_wf_acct, (uint32_t)esp_timer_get_time());
        wf_workload_t wl = s_wf_acct.workload;
        uint32_t *scr_r2d = (uint32_t *)heap_caps_malloc(WF_TRACE_MAX_RECORDS * sizeof(uint32_t), MALLOC_CAP_SPIRAM);
        uint32_t *scr_int = (uint32_t *)heap_caps_malloc(WF_TRACE_MAX_RECORDS * sizeof(uint32_t), MALLOC_CAP_SPIRAM);
        uint32_t *scr_f2l = (uint32_t *)heap_caps_malloc(WF_TRACE_MAX_RECORDS * sizeof(uint32_t), MALLOC_CAP_SPIRAM);
        wf_trace_summarize(&s_wf_acct, &s_wf_last_summary[wl], scr_r2d, scr_int, scr_f2l);
        s_wf_has_summary[wl] = true;
        if (scr_r2d) free(scr_r2d);
        if (scr_int) free(scr_int);
        if (scr_f2l) free(scr_f2l);
        wf_print_summary(&s_wf_last_summary[wl]);
    }
}

bool ui_wf_trace_request(const char *cmd) {
    if (!cmd) return false;
    if (strcmp(cmd, "idle") == 0) s_wf_req_wl = WF_WL_IDLE;
    else if (strcmp(cmd, "sweep") == 0) s_wf_req_wl = WF_WL_SWEEP;
    else if (strcmp(cmd, "lower") == 0) s_wf_req_wl = WF_WL_LOWER;
    else if (strcmp(cmd, "multi") == 0) s_wf_req_wl = WF_WL_MULTI;
    else if (strcmp(cmd, "prep30") == 0) s_wf_req_wl = WF_WL_PREP30;
    else if (strcmp(cmd, "prep60") == 0) s_wf_req_wl = WF_WL_PREP60;
    else if (strncmp(cmd, "delay ", 6) == 0) { s_wf_prep_delay_us = (uint32_t)atoi(cmd + 6); }
    else if (strcmp(cmd, "mode orig") == 0) { s_wf_ownership_en = false; s_wf_fresh_edge_en = false; display_set_lvgl_ownership_enabled(false); }
    else if (strcmp(cmd, "mode own") == 0) { s_wf_ownership_en = true; s_wf_fresh_edge_en = false; display_set_lvgl_ownership_enabled(true); }
    else if (strcmp(cmd, "mode fresh") == 0) { s_wf_ownership_en = true; s_wf_fresh_edge_en = true; display_set_lvgl_ownership_enabled(true); }
    else if (strcmp(cmd, "bands") == 0) s_wf_req_bands = true;
    else if (strcmp(cmd, "dump") == 0) s_wf_req_dump = true;
    else if (strcmp(cmd, "status") == 0) ui_wf_trace_print_status();
    else return false;
    return true;
}

void ui_wf_trace_print_status(void) {
    printf("[WFTRACE] enabled=1 own=%d fresh=%d delay=%luus active=%d wl=%s records=%zu bands=%zu\n",
           s_wf_ownership_en ? 1 : 0, s_wf_fresh_edge_en ? 1 : 0, (unsigned long)s_wf_prep_delay_us,
           s_wf_acct.active ? 1 : 0, wf_workload_name(s_wf_acct.workload),
           s_wf_acct.record_cnt, s_wf_acct.band_cnt);
    fflush(stdout);
}
#else
bool ui_wf_trace_request(const char *cmd) { (void)cmd; return false; }
void ui_wf_trace_print_status(void) { printf("[WFTRACE] enabled=0\n"); fflush(stdout); }
#endif

static void wfs_run_row_benchmark(void) {
    wf_render_mode_t saved_mode = s_wf_render_mode;
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(50)) != pdTRUE) return;

    size_t row_bytes = (size_t)WF_BRIGHT_ROW_W * WF_BRIGHT_ROW_H * sizeof(uint16_t);
    uint16_t *scratch = (uint16_t *)heap_caps_malloc(row_bytes, MALLOC_CAP_SPIRAM);
    uint16_t *bench_backing = (uint16_t *)heap_caps_malloc(row_bytes, MALLOC_CAP_SPIRAM);
    if (!scratch || !bench_backing) {
        if (scratch) free(scratch);
        if (bench_backing) free(bench_backing);
        xSemaphoreGive(lvgl_mutex);
        printf("[WFRENDER][BENCH] PSRAM alloc failed\n");
        fflush(stdout);
        return;
    }
    wf_row_bright_cache_t bench_cache;
    wf_row_bright_cache_init(&bench_cache, bench_backing, row_bytes);

    /* 1. LVGL row redraw benchmark into scratch (never mutates production CC cache or flags) */
    uint32_t lvgl_first_us = 0, lvgl_sum_us = 0;
    if (ui_tile_cc_obj && s_wfs_patch_buf) {
        lv_obj_t *cc = ui_tile_cc_obj;
        lv_obj_update_layout(cc);
        lv_area_t obj_area;
        lv_obj_get_coords(cc, &obj_area);
        lv_area_t patch_area = {
            .x1 = obj_area.x1,
            .y1 = (lv_coord_t)(obj_area.y1 + WF_BRIGHT_ROW_Y),
            .x2 = (lv_coord_t)(obj_area.x1 + LCD_W - 1),
            .y2 = (lv_coord_t)(obj_area.y1 + WF_BRIGHT_ROW_Y + WF_BRIGHT_ROW_H - 1)
        };
        lv_disp_t *obj_disp = lv_obj_get_disp(cc);
        if (obj_disp && obj_disp->driver) {
            lv_disp_drv_t drv;
            lv_disp_drv_init(&drv);
            drv.hor_res = lv_disp_get_hor_res(obj_disp);
            drv.ver_res = lv_disp_get_ver_res(obj_disp);
            lv_disp_drv_use_generic_set_px_cb(&drv, LV_IMG_CF_TRUE_COLOR);
            lv_disp_t fake_disp;
            memset(&fake_disp, 0, sizeof(fake_disp));
            fake_disp.driver = &drv;
            lv_draw_ctx_t *draw_ctx = lv_mem_alloc(obj_disp->driver->draw_ctx_size);
            if (draw_ctx) {
                obj_disp->driver->draw_ctx_init(fake_disp.driver, draw_ctx);
                fake_disp.driver->draw_ctx = draw_ctx;
                draw_ctx->clip_area = &patch_area;
                draw_ctx->buf_area = &patch_area;
                draw_ctx->buf = (void *)scratch;
                drv.draw_ctx = draw_ctx;
                lv_disp_t *refr_ori = _lv_refr_get_disp_refreshing();
                uint32_t t0 = (uint32_t)esp_timer_get_time();
                _lv_refr_set_disp_refreshing(&fake_disp);
                lv_obj_redraw(draw_ctx, cc);
                _lv_refr_set_disp_refreshing(refr_ori);
                lvgl_first_us = (uint32_t)esp_timer_get_time() - t0;
                for (int i = 0; i < 20; i++) {
                    uint32_t ta = (uint32_t)esp_timer_get_time();
                    _lv_refr_set_disp_refreshing(&fake_disp);
                    lv_obj_redraw(draw_ctx, cc);
                    _lv_refr_set_disp_refreshing(refr_ori);
                    lvgl_sum_us += (uint32_t)esp_timer_get_time() - ta;
                }
                obj_disp->driver->draw_ctx_deinit(fake_disp.driver, draw_ctx);
                lv_mem_free(draw_ctx);
            }
        }
    }

    /* 2. Native uncached benchmark */
    wf_surface_t rs;
    wf_surface_init(&rs, scratch, row_bytes, WF_BRIGHT_ROW_W, WF_BRIGHT_ROW_H,
                    WF_BRIGHT_ROW_W, WF_PX_RGB565_BE_SWAP, WF_BRIGHT_ROW_Y);
    wf_row_bright_state_t st = { .brightness_pct = 66, .rev = 1, .translate_x = 0, .translate_y = 0 };
    uint32_t t0 = (uint32_t)esp_timer_get_time();
    wf_row_bright_render(&rs, &s_wf_font, &st, NULL, false);
    uint32_t nat_first_us = (uint32_t)esp_timer_get_time() - t0;
    uint32_t nat_unch_us = 0, nat_chg_us = 0;
    for (int i = 0; i < 20; i++) {
        uint32_t ta = (uint32_t)esp_timer_get_time();
        wf_row_bright_render(&rs, &s_wf_font, &st, NULL, false);
        nat_unch_us += (uint32_t)esp_timer_get_time() - ta;
    }
    const uint8_t seq[3] = { 100, 66, 80 };
    for (int i = 0; i < 20; i++) {
        st.brightness_pct = seq[i % 3];
        uint32_t ta = (uint32_t)esp_timer_get_time();
        wf_row_bright_render(&rs, &s_wf_font, &st, NULL, false);
        nat_chg_us += (uint32_t)esp_timer_get_time() - ta;
    }

    /* 3. Native hybrid benchmark (isolated scratch cache) */
    st.brightness_pct = 66;
    t0 = (uint32_t)esp_timer_get_time();
    wf_row_bright_render(&rs, &s_wf_font, &st, &bench_cache, true);
    uint32_t hyb_first_us = (uint32_t)esp_timer_get_time() - t0;
    uint32_t hyb_unch_us = 0, hyb_chg_us = 0;
    for (int i = 0; i < 20; i++) {
        uint32_t ta = (uint32_t)esp_timer_get_time();
        wf_row_bright_render(&rs, &s_wf_font, &st, &bench_cache, true);
        hyb_unch_us += (uint32_t)esp_timer_get_time() - ta;
    }
    for (int i = 0; i < 20; i++) {
        st.brightness_pct = seq[i % 3];
        uint32_t ta = (uint32_t)esp_timer_get_time();
        wf_row_bright_render(&rs, &s_wf_font, &st, &bench_cache, true);
        hyb_chg_us += (uint32_t)esp_timer_get_time() - ta;
    }
    uint32_t hyb_rebuilds = bench_cache.rebuilds;
    uint64_t hyb_bytes = bench_cache.bytes_copied;

    free(bench_backing);
    free(scratch);
    s_wf_render_mode = saved_mode;
    xSemaphoreGive(lvgl_mutex);

    printf("[WFRENDER][BENCH] Row 410x52 (20 iters each, entry=%s restored):\n", wf_render_mode_name(saved_mode));
    printf("  lvgl_patch   : first=%luus warm_avg=%luus\n",
           (unsigned long)lvgl_first_us, (unsigned long)(lvgl_sum_us / 20U));
    printf("  native_live  : first=%luus unch_avg=%luus chg_avg=%luus\n",
           (unsigned long)nat_first_us, (unsigned long)(nat_unch_us / 20U), (unsigned long)(nat_chg_us / 20U));
    printf("  native_hybrid: first=%luus unch_avg=%luus chg_avg=%luus rebuilds=%lu bytes_copied=%llu\n",
           (unsigned long)hyb_first_us, (unsigned long)(hyb_unch_us / 20U), (unsigned long)(hyb_chg_us / 20U),
           (unsigned long)hyb_rebuilds, (unsigned long long)hyb_bytes);
    fflush(stdout);
}

bool ui_wf_swipe_request(const char *cmd) {
    if (!cmd) return false;
    if (strcmp(cmd, "live") == 0) {
        if (wfs_arb_is_busy(&s_wfs_arb)) return false;
        s_wfs_req_mode = WF_RENDER_LVGL;
        return true;
    }
    if (strcmp(cmd, "cached") == 0) {
        if (wfs_arb_is_busy(&s_wfs_arb)) return false;
        s_wfs_req_mode = WF_RENDER_CACHED;
        return true;
    }
    if (strcmp(cmd, "status") == 0) {
        s_wfs_req_status = true;
        return true;
    }
    if (strcmp(cmd, "diag") == 0) {
        s_wfs_req_diag = true;
        return true;
    }
    return false;
}

bool ui_wf_render_request(const char *cmd) {
    if (!cmd) return false;
    if (strcmp(cmd, "lvgl") == 0) {
        if (wfs_arb_is_busy(&s_wfs_arb)) return false;
        s_wf_req_render_mode = WF_RENDER_LVGL;
        return true;
    }
    if (strcmp(cmd, "cached") == 0) {
        if (wfs_arb_is_busy(&s_wfs_arb)) return false;
        s_wf_req_render_mode = WF_RENDER_CACHED;
        return true;
    }
    if (strcmp(cmd, "native") == 0) {
        if (wfs_arb_is_busy(&s_wfs_arb)) return false;
        s_wf_req_render_mode = WF_RENDER_NATIVE;
        return true;
    }
    if (strcmp(cmd, "hybrid") == 0) {
        if (wfs_arb_is_busy(&s_wfs_arb)) return false;
        s_wf_req_render_mode = WF_RENDER_HYBRID;
        return true;
    }
    if (strcmp(cmd, "status") == 0) {
        s_wf_req_render_status = true;
        return true;
    }
    if (strcmp(cmd, "benchmark") == 0) {
        if (wfs_arb_is_busy(&s_wfs_arb)) return false;
        s_wf_req_render_bench = true;
        return true;
    }
    return false;
}

void ui_wf_render_print_status(void) {
    printf("[WFRENDER] selected=%s effective=%s route=%u->%u row_backend=%s cache_policy=%s\n",
           wf_render_mode_name(s_wf_render_mode),
           (s_wfs_arb.mode == WFS_MODE_CACHED) ? wf_render_mode_name(s_wf_render_mode) : "lvgl",
           (unsigned)s_wf_last_route_origin, (unsigned)s_wf_last_route_target,
           s_wf_last_row_backend,
           (s_wf_render_mode == WF_RENDER_HYBRID) ? "static_backing+dyn" :
           ((s_wf_render_mode == WF_RENDER_NATIVE) ? "uncached_live" : "lvgl_5tile"));
    printf("  revs: model=%lu cc_cache=%lu | native_cache: hits=%lu misses=%lu rebuilds=%lu bytes=%llu fb=%lu\n",
           (unsigned long)dm_get_ui_rev(), (unsigned long)s_wfs_cache_rev[WFS_TILE_CC],
           (unsigned long)s_wf_bright_cache.hits, (unsigned long)s_wf_bright_cache.misses,
           (unsigned long)s_wf_bright_cache.rebuilds, (unsigned long long)s_wf_bright_cache.bytes_copied,
           (unsigned long)s_wf_bright_cache.fallbacks);
    fflush(stdout);
}

void ui_wf_swipe_print_status(void) {
    int own = s_wf_ownership_en ? 1 : 0, fresh = 0, trace_act = 0;
#if WF_FRAME_TRACE
    fresh = s_wf_fresh_edge_en ? 1 : 0;
    trace_act = s_wf_acct.active ? 1 : 0;
#endif
    printf("[WFSWIPE] mode=%s state=%d own=%d te=%s trace_active=%d mask=0x%02X gens=[%lu,%lu,%lu,%lu,%lu] hits=%lu rendered=%lu miss=%lu sync_fail=%lu fb=%s\n",
           (s_wfs_arb.mode == WFS_MODE_CACHED) ? "cached" : "live",
           (int)s_wfs_arb.state, own,
           (s_wfs_arb.mode == WFS_MODE_CACHED) ? "fresh_te" : (fresh ? "fresh_active" : "smart6000"),
           trace_act, wfs_caches_mask(),
           (unsigned long)s_wfs_cache_gen[0], (unsigned long)s_wfs_cache_gen[1],
           (unsigned long)s_wfs_cache_gen[2], (unsigned long)s_wfs_cache_gen[3], (unsigned long)s_wfs_cache_gen[4],
           (unsigned long)s_wfs_arb.cache_hits, (unsigned long)s_wfs_rendered_frames,
           (unsigned long)s_wfs_arb.cache_misses, (unsigned long)s_wfs_sync_failures,
           wfs_fallback_str(s_wfs_arb.last_fallback));
    printf("  rev: model=%lu cc_cache=%lu dep=[%lu,%lu,%lu,%lu,%lu] app=[%lu,%lu,%lu,%lu,%lu] dirty=[%d,%d,%d,%d,%d] sy(w=%d,l=%d,n=%d) sync_us(widget=%lu,cache=%lu) claim_sync_us=%lu\n",
           (unsigned long)dm_get_ui_rev(), (unsigned long)s_wfs_cache_rev[WFS_TILE_CC],
           (unsigned long)s_wfs_tile_dep_rev[0], (unsigned long)s_wfs_tile_dep_rev[1],
           (unsigned long)s_wfs_tile_dep_rev[2], (unsigned long)s_wfs_tile_dep_rev[3],
           (unsigned long)s_wfs_tile_dep_rev[4],
           (unsigned long)s_wfs_tile_applied_rev[0], (unsigned long)s_wfs_tile_applied_rev[1],
           (unsigned long)s_wfs_tile_applied_rev[2], (unsigned long)s_wfs_tile_applied_rev[3],
           (unsigned long)s_wfs_tile_applied_rev[4],
           s_wfs_dirty[0] ? 1 : 0, s_wfs_dirty[1] ? 1 : 0, s_wfs_dirty[2] ? 1 : 0,
           s_wfs_dirty[3] ? 1 : 0, s_wfs_dirty[4] ? 1 : 0,
           (int)s_wfs_cache_scroll_y[WFS_TILE_WIDGETS], (int)s_wfs_cache_scroll_y[WFS_TILE_LAUNCHER],
           (int)s_wfs_cache_scroll_y[WFS_TILE_NOTIF],
           (unsigned long)s_wfs_widget_sync_us, (unsigned long)s_wfs_cache_sync_us,
           (unsigned long)s_wfs_claim_sync_us);
    printf("  sg: suppressed=%lu pending=%d nowarm=%d touch=%d\n",
           (unsigned long)s_wf_sg.suppressed_count,
           s_wf_sg.pending_warm ? 1 : 0,
           s_wfs_no_warm ? 1 : 0,
           s_wf_sg.touch_pressed ? 1 : 0);
    printf("  last_drag: %s\n", s_wfs_last_report);
    printf("  last_pipe: %s\n", s_wfs_last_pipe);
    uint32_t scnt = (s_wfs_snap_seq < WFS_SNAP_LOG_CAP) ? s_wfs_snap_seq : WFS_SNAP_LOG_CAP;
    printf("  snap (latest %lu):", (unsigned long)scnt);
    for (uint32_t k = 0; k < scnt; k++) {
        uint32_t idx = (s_wfs_snap_seq - scnt + k) % WFS_SNAP_LOG_CAP;
        const wfs_snap_rec_t *r = &s_wfs_snap_log[idx];
        printf(" [%s t=%u %s %s sy=%d m=%lu/d=%lu/a=%lu dur=%lu lk=%lu dr=%lu f=%lu]",
               r->role ? r->role : "?", (unsigned)r->tile, r->reason ? r->reason : "?",
               r->is_patch ? "P" : "F", (int)r->scroll_y,
               (unsigned long)r->model_rev, (unsigned long)r->dep_rev, (unsigned long)r->applied_rev,
               (unsigned long)r->dur_us, (unsigned long)r->lock_us,
               (unsigned long)r->drain_us, (unsigned long)r->frame_idx);
    }
    printf("\n");
    printf("  hist (latest %d):", (s_wfs_hist_seq < WFS_HIST_CAP) ? (int)s_wfs_hist_seq : WFS_HIST_CAP);
    uint32_t count = (s_wfs_hist_seq < WFS_HIST_CAP) ? s_wfs_hist_seq : WFS_HIST_CAP;
    for (uint32_t k = 0; k < count; k++) {
        uint32_t seq_i = s_wfs_hist_seq - count + k;
        const wfs_gesture_hist_t *h = &s_wfs_hist[seq_i % WFS_HIST_CAP];
        printf(" [#%lu m=%u %u->%u ok=%d sf=%d fb=%s rf=%lu sy=%d/%d rev=%lu/%lu]",
               (unsigned long)h->seq, (unsigned)h->mode, (unsigned)h->origin, (unsigned)h->target,
               h->accepted ? 1 : 0, h->sync_failed ? 1 : 0, wfs_fallback_str((wfs_fallback_t)h->fallback),
               (unsigned long)h->rendered_frames, (int)h->orig_scroll_y, (int)h->tgt_scroll_y,
               (unsigned long)h->model_rev, (unsigned long)h->cc_rev);
    }
    printf("\n");
    display_tx_postmortem_t pm;
    display_get_tx_postmortem(&pm);
    printf("  tx_pm: owner=%d q=%lu r=%lu in=%d ack=%d fault=%d part=%d cnt=%lu err=%ld fault_us=%lu prog_us=%lu sub_us=%lu done_us=%lu cs=%u cb=%lu\n",
           (int)pm.last_owner, (unsigned long)pm.queued_chunks, (unsigned long)pm.returned_chunks,
           pm.in_flight_chunks, pm.lvgl_ack_pending ? 1 : 0, pm.tx_faulted ? 1 : 0,
           pm.partial_abort_pending ? 1 : 0, (unsigned long)pm.fault_count, (long)pm.last_err,
           (unsigned long)pm.last_fault_us, (unsigned long)pm.last_progress_us,
           (unsigned long)pm.last_submit_us, (unsigned long)pm.last_done_us,
           (unsigned)pm.cs_level, (unsigned long)pm.ack_callbacks);
    ui_print_crash_status();
    printf("  mem: int_min=%zu dma_max=%zu psram_free=%zu\n",
           heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL),
           heap_caps_get_largest_free_block(MALLOC_CAP_DMA),
           heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
    fflush(stdout);
}

static void wfs_scroll_print_ex(bool dump) {
    static const char *const k_names[4] = { "Widgets", "Launcher", "Notif", "App" };
    printf("[WFSCROLL] nowarm=%d sg(suppressed=%lu,pending=%d,touch=%d)\n",
           s_wfs_no_warm ? 1 : 0,
           (unsigned long)s_wf_sg.suppressed_count,
           s_wf_sg.pending_warm ? 1 : 0,
           s_wf_sg.touch_pressed ? 1 : 0);
    for (int i = 0; i < 4; i++) {
        const wf_scr_owner_stat_t *st = &s_wf_scr_stat[i];
        const wf_sp_tracker_t *sp = &s_wf_scr_prof[i];
        printf("  %-8s n=%lu (drag=%lu,coast=%lu) >25ms=%lu >33ms=%lu >250ms=%lu drag=%lu/%lu/%lu/%luus coast=%lu/%lu/%lu/%luus unch=%lu miss=%lu y=%d\n",
               k_names[i], (unsigned long)(sp->drag.count + sp->coast.count),
               (unsigned long)sp->drag.count, (unsigned long)sp->coast.count,
               (unsigned long)(sp->drag.gt_25ms + sp->coast.gt_25ms),
               (unsigned long)(sp->drag.gt_33ms + sp->coast.gt_33ms),
               (unsigned long)(sp->drag.gt_250ms + sp->coast.gt_250ms),
               (unsigned long)wf_sp_pct_us(&sp->drag, 50),
               (unsigned long)wf_sp_pct_us(&sp->drag, 95),
               (unsigned long)wf_sp_pct_us(&sp->drag, 99),
               (unsigned long)sp->drag.max_us,
               (unsigned long)wf_sp_pct_us(&sp->coast, 50),
               (unsigned long)wf_sp_pct_us(&sp->coast, 95),
               (unsigned long)wf_sp_pct_us(&sp->coast, 99),
               (unsigned long)sp->coast.max_us,
               (unsigned long)sp->unchanged_cnt,
               (unsigned long)sp->missing_cnt,
               (int)st->last_y);
    }
    if (dump) {
        uint32_t ecnt = (s_wf_scr_ev_seq < WFS_SCR_EV_CAP) ? s_wf_scr_ev_seq : WFS_SCR_EV_CAP;
        printf("  events (latest %lu):\n", (unsigned long)ecnt);
        for (uint32_t k = 0; k < ecnt; k++) {
            uint32_t idx = (s_wf_scr_ev_seq - ecnt + k) % WFS_SCR_EV_CAP;
            const wf_scr_ev_t *ev = &s_wf_scr_ev[idx];
            printf("    [%lu] %-8s %s y=%d dy=%d sp=%luus h=%luus te=%luus age=%luus area=%lu\n",
                   (unsigned long)(s_wf_scr_ev_seq - ecnt + k),
                   (ev->owner < 4) ? k_names[ev->owner] : "?",
                   ev->is_drag ? "drag " : "coast",
                   (int)ev->y, (int)ev->dy,
                   (unsigned long)ev->spacing_us, (unsigned long)ev->handler_us,
                   (unsigned long)ev->te_wait_us, (unsigned long)ev->age_us,
                   (unsigned long)ev->area_px);
        }
    }
    fflush(stdout);
}

bool ui_wf_scroll_request(const char *cmd) {
    if (!cmd) return false;
    if (strcmp(cmd, "status") == 0) {
        s_wf_scroll_req = 0;
        return true;
    }
    if (strcmp(cmd, "reset") == 0) {
        s_wf_scroll_req = 1;
        return true;
    }
    if (strcmp(cmd, "dump") == 0) {
        s_wf_scroll_req = 2;
        return true;
    }
    if (strcmp(cmd, "nowarm 0") == 0) {
        s_wfs_no_warm = false;
        printf("[WFSCROLL] nowarm=0\n");
        fflush(stdout);
        return true;
    }
    if (strcmp(cmd, "nowarm 1") == 0) {
        s_wfs_no_warm = true;
        printf("[WFSCROLL] nowarm=1\n");
        fflush(stdout);
        return true;
    }
    return false;
}

void ui_wf_scroll_print_status(void) {
    wfs_scroll_print_ex(false);
}

static void *wflauncher_psram_alloc(size_t bytes, void *ctx) {
    (void)ctx;
    return heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
}

static void wflauncher_psram_free(void *ptr, void *ctx) {
    (void)ctx;
    heap_caps_free(ptr);
}

static bool wflauncher_measure_spec(wf_lc_spec_t *out) {
    if (!out || !ui_tile_launcher_obj) return false;
    lv_area_t ta;
    lv_obj_get_coords(ui_tile_launcher_obj, &ta);
    lv_coord_t sy = lv_obj_get_scroll_y(ui_tile_launcher_obj);
    int32_t w = LCD_W;
    int32_t max_y2 = LCD_H;
    uint32_t cnt = lv_obj_get_child_cnt(ui_tile_launcher_obj);
    if (cnt == 0) return false;

    for (uint32_t i = 0; i < cnt; i++) {
        lv_obj_t *c = lv_obj_get_child(ui_tile_launcher_obj, i);
        if (!c) continue;
        lv_area_t ca;
        lv_obj_get_coords(c, &ca);
        int32_t ly2 = (int32_t)(ca.y2 - (ta.y1 - sy)) + 1;
        if (ly2 > max_y2) max_y2 = ly2;
    }
    /* Match bottom padding (~24 px like top margin) */
    int32_t h = max_y2 + 24;
    if (h < LCD_H) h = LCD_H;
    out->content_w = w;
    out->content_h = h;
    out->stride_px = w;
    out->content_rev = s_wf_lc_content_rev;
    out->layout_rev = s_wf_lc_layout_rev;
    out->style_rev = s_wf_lc_style_rev;
    out->theme_rev = s_wf_lc_theme_rev;
    return true;
}

static const char *wflauncher_mode_name(wf_ld_mode_t m) {
    switch (m) {
        case WF_LD_MODE_OFF:    return "off";
        case WF_LD_MODE_HOSTED: return "hosted";
        case WF_LD_MODE_DIRECT: return "direct";
        default:                return "?";
    }
}

static inline uint16_t wf_rgb888_to_rgb565_swapped(uint32_t rgb) {
    uint16_t r = (uint16_t)((rgb >> 19) & 0x1F);
    uint16_t g = (uint16_t)((rgb >> 10) & 0x3F);
    uint16_t b = (uint16_t)((rgb >> 3) & 0x1F);
    uint16_t c = (uint16_t)((r << 11) | (g << 5) | b);
    return (uint16_t)((c >> 8) | (c << 8));
}

static void wflauncher_apply_visual_mode(bool cached) {
    if (!ui_tile_launcher_obj) return;
    if (s_wf_lc_visual_applied == cached) return;
    uint32_t cnt = lv_obj_get_child_cnt(ui_tile_launcher_obj);
    for (uint32_t i = 0; i < cnt; i++) {
        lv_obj_t *c = lv_obj_get_child(ui_tile_launcher_obj, i);
        if (!c) continue;
        if (lv_obj_has_flag(c, LV_OBJ_FLAG_CLICKABLE)) {
            if (cached) {
                /* Zero grey fill overlay during drag/coast: keep cards fully transparent. */
                lv_obj_set_style_bg_opa(c, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(c, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_PRESSED);
                lv_obj_set_style_border_width(c, 1, LV_PART_MAIN | LV_STATE_PRESSED);
                lv_obj_set_style_border_color(c, lv_color_hex(0xFFFFFF), LV_PART_MAIN | LV_STATE_PRESSED);
                lv_obj_set_style_border_opa(c, LV_OPA_20, LV_PART_MAIN | LV_STATE_PRESSED);
            } else {
                lv_obj_set_style_bg_opa(c, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_remove_local_style_prop(c, LV_STYLE_BG_COLOR, LV_PART_MAIN | LV_STATE_PRESSED);
                lv_obj_remove_local_style_prop(c, LV_STYLE_BG_OPA, LV_PART_MAIN | LV_STATE_PRESSED);
                lv_obj_remove_local_style_prop(c, LV_STYLE_BORDER_WIDTH, LV_PART_MAIN | LV_STATE_PRESSED);
                lv_obj_remove_local_style_prop(c, LV_STYLE_BORDER_COLOR, LV_PART_MAIN | LV_STATE_PRESSED);
                lv_obj_remove_local_style_prop(c, LV_STYLE_BORDER_OPA, LV_PART_MAIN | LV_STATE_PRESSED);
            }
        } else {
            if (cached) lv_obj_add_flag(c, LV_OBJ_FLAG_HIDDEN);
            else lv_obj_clear_flag(c, LV_OBJ_FLAG_HIDDEN);
        }
    }
    s_wf_lc_visual_applied = cached;
    lv_obj_invalidate(ui_tile_launcher_obj);
}

static bool wflauncher_build_now(void) {
    if (!ui_tile_launcher_obj) return false;
    if (lv_obj_is_scrolling(ui_tile_launcher_obj) || lv_anim_get(ui_tile_launcher_obj, NULL) != NULL) {
        s_wf_lc.last_reason = "busy_scroll";
        return false;
    }

    wf_lc_spec_t spec;
    if (!wflauncher_measure_spec(&spec)) {
        s_wf_lc.last_reason = "unsupported_layout";
        s_wf_lc.fallback_count++;
        return false;
    }
    if (!wf_lc_prepare_buf(&s_wf_lc, &spec, wflauncher_psram_alloc, wflauncher_psram_free, NULL)) {
        printf("[WFLAUNCHER] prepare failed: %s (w=%ld h=%ld)\n",
               s_wf_lc.last_reason ? s_wf_lc.last_reason : "?",
               (long)spec.content_w, (long)spec.content_h);
        fflush(stdout);
        return false;
    }

    bool prev_visual = s_wf_lc_visual_applied;
    if (prev_visual) wflauncher_apply_visual_mode(false);

    uint32_t t0 = (uint32_t)esp_timer_get_time();
    memset(s_wf_lc.buf, 0x00, s_wf_lc.alloc_bytes);

    lv_area_t ta;
    lv_obj_get_coords(ui_tile_launcher_obj, &ta);
    lv_coord_t sy = lv_obj_get_scroll_y(ui_tile_launcher_obj);
    lv_coord_t base_y = (lv_coord_t)(ta.y1 - sy);
    lv_area_t buf_area = {
        .x1 = ta.x1,
        .y1 = base_y,
        .x2 = (lv_coord_t)(ta.x1 + spec.content_w - 1),
        .y2 = (lv_coord_t)(base_y + spec.content_h - 1)
    };

    lv_disp_t *obj_disp = lv_obj_get_disp(ui_tile_launcher_obj);
    if (!obj_disp || !obj_disp->driver) {
        if (prev_visual) wflauncher_apply_visual_mode(true);
        return false;
    }
    lv_disp_drv_t drv;
    lv_disp_drv_init(&drv);
    drv.hor_res = (lv_coord_t)spec.content_w;
    drv.ver_res = (lv_coord_t)spec.content_h;
    lv_disp_drv_use_generic_set_px_cb(&drv, LV_IMG_CF_TRUE_COLOR);

    lv_disp_t fake_disp;
    memset(&fake_disp, 0, sizeof(fake_disp));
    fake_disp.driver = &drv;

    lv_draw_ctx_t *draw_ctx = lv_mem_alloc(obj_disp->driver->draw_ctx_size);
    if (!draw_ctx) {
        s_wf_lc.last_reason = "draw_ctx_oom";
        s_wf_lc.fallback_count++;
        if (prev_visual) wflauncher_apply_visual_mode(true);
        return false;
    }
    obj_disp->driver->draw_ctx_init(fake_disp.driver, draw_ctx);
    fake_disp.driver->draw_ctx = draw_ctx;
    draw_ctx->buf = (void *)s_wf_lc.buf;
    draw_ctx->buf_area = &buf_area;
    drv.draw_ctx = draw_ctx;

    lv_disp_t *refr_ori = _lv_refr_get_disp_refreshing();
    _lv_refr_set_disp_refreshing(&fake_disp);
    uint32_t cnt = lv_obj_get_child_cnt(ui_tile_launcher_obj);
    for (uint32_t i = 0; i < cnt; i++) {
        lv_obj_t *c = lv_obj_get_child(ui_tile_launcher_obj, i);
        if (!c || lv_obj_has_flag(c, LV_OBJ_FLAG_HIDDEN)) continue;
        lv_area_t ca, clip;
        lv_obj_get_coords(c, &ca);
        if (_lv_area_intersect(&clip, &ca, &buf_area)) {
            draw_ctx->clip_area = &clip;
            lv_obj_redraw(draw_ctx, c);
        }
    }
    _lv_refr_set_disp_refreshing(refr_ori);
    obj_disp->driver->draw_ctx_deinit(fake_disp.driver, draw_ctx);
    lv_mem_free(draw_ctx);

    uint32_t build_us = (uint32_t)esp_timer_get_time() - t0;
    bool ok = wf_lc_publish(&s_wf_lc, &spec, build_us);
    if (ok) {
        s_wf_lc_snap_spec = spec;
        s_wf_lc_have_snap_spec = true;
        s_wf_lc_max_scroll_y = (spec.content_h > LCD_H) ? (spec.content_h - LCD_H) : 0;
        wf_ld_set_max_scroll(&s_wf_ld, s_wf_lc_max_scroll_y);
        printf("[WFLAUNCHER] built %ldx%ld max_y=%ld (%zu B PSRAM) in %luus gen=%lu\n",
               (long)spec.content_w, (long)spec.content_h, (long)s_wf_lc_max_scroll_y,
               s_wf_lc.alloc_bytes, (unsigned long)build_us, (unsigned long)s_wf_lc.generation);
        fflush(stdout);
    } else if (prev_visual) {
        wflauncher_apply_visual_mode(false);
    }
    return ok;
}

static void wflauncher_draw_main_cb(lv_event_t *e) {
    /* Only intercept during hosted mode (direct mode draws via async DMA compositor). */
    if (s_wf_lc_mode != WF_LD_MODE_HOSTED || !s_wf_lc.enabled) return;
    lv_obj_t *obj = lv_event_get_target(e);
    if (!obj || obj != ui_tile_launcher_obj) return;
    lv_draw_ctx_t *draw_ctx = lv_event_get_draw_ctx(e);
    if (!draw_ctx || !draw_ctx->buf || !draw_ctx->buf_area || !draw_ctx->clip_area) return;

    /* O(1) pre-captured spec check — no child geometry scan or style mutations inside DRAW_MAIN! */
    bool route_ok = (lv_scr_act() == ui_scr_main);
    bool layout_ok = s_wf_lc_have_snap_spec;
    if (!wf_lc_validate_for_draw(&s_wf_lc, &s_wf_lc_snap_spec, route_ok, layout_ok)) {
        if (s_wf_lc_visual_applied) s_wf_lc_pending_fallback = true;
        return;
    }

    lv_area_t ta;
    lv_obj_get_coords(obj, &ta);
    lv_coord_t sy = lv_obj_get_scroll_y(obj);
    int32_t dst_stride_px = (int32_t)(draw_ctx->buf_area->x2 - draw_ctx->buf_area->x1 + 1);
    (void)wf_lc_blit_rgb565(&s_wf_lc,
                            (int32_t)sy,
                            (int32_t)(draw_ctx->buf_area->x1 - ta.x1),
                            (int32_t)(draw_ctx->buf_area->y1 - ta.y1),
                            (int32_t)(draw_ctx->buf_area->x2 - ta.x1),
                            (int32_t)(draw_ctx->buf_area->y2 - ta.y1),
                            (int32_t)(draw_ctx->clip_area->x1 - ta.x1),
                            (int32_t)(draw_ctx->clip_area->y1 - ta.y1),
                            (int32_t)(draw_ctx->clip_area->x2 - ta.x1),
                            (int32_t)(draw_ctx->clip_area->y2 - ta.y1),
                            (uint16_t *)draw_ctx->buf,
                            dst_stride_px,
                            0x0000U);
}

static bool wflauncher_cancel_direct_locked(bool sync_lvgl) {
    /* Caller MUST already hold lvgl_mutex (never re-takes nonrecursive mutex). */
    bool drained = display_wait_flush_done();
    if (!drained) {
        s_wf_ld.drain_fails++;
        return false;
    }
    int32_t final_y = wf_ld_cancel(&s_wf_ld);
    s_wf_lc_target_te_seq = 0;
    wf_sp_break_pair(&s_wf_lc_prof);
    if (sync_lvgl && ui_tile_launcher_obj && !ui_apps_is_open()) {
        lv_obj_scroll_to_y(ui_tile_launcher_obj, (lv_coord_t)final_y, LV_ANIM_OFF);
        s_wfs_launcher_scroll_y = (lv_coord_t)final_y;
        wfs_mark_tile_dirty(WFS_TILE_LAUNCHER, "scroll");
        if (s_touch_indev) lv_indev_reset(s_touch_indev, NULL);
    }
    return true;
}

static void wflauncher_cancel_direct(bool sync_lvgl) {
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        (void)wflauncher_cancel_direct_locked(sync_lvgl);
        xSemaphoreGive(lvgl_mutex);
    } else {
        (void)display_wait_flush_done();
        (void)wf_ld_cancel(&s_wf_ld);
        s_wf_lc_target_te_seq = 0;
        wf_sp_break_pair(&s_wf_lc_prof);
    }
}

static bool wf_vscroll_render_direct_frame(wf_launcher_cache_t *cache, wf_ld_t *ld,
                                           int32_t max_scroll_y, uint32_t *target_te_seq,
                                           uint32_t *last_age_us, uint32_t *sum_age_us, uint32_t *age_cnt,
                                           int32_t scroll_y, uint32_t sample_ts_us, bool is_drag,
                                           uint32_t *out_done_us, uint32_t *out_f2l_us,
                                           uint32_t *out_te_us, uint32_t *out_ov_us, uint32_t *out_gap_us, bool *out_skip) {
    (void)is_drag;
    if (!cache || !ld || !cache->buf || !cache->ready || !buf1 || !buf2 || s_wfs_buf_lines <= 0) {
        if (ld) ld->blit_fails++;
        return false;
    }
    if (ld->reset_te_seq) {
        if (target_te_seq) *target_te_seq = 0;
        ld->reset_te_seq = false;
    }

    s_lvgl_stage = 4;
    if (!display_wait_flush_done()) {
        ld->drain_fails++;
        return false;
    }

    s_lvgl_stage = 5;
    uint32_t t_te0 = (uint32_t)esp_timer_get_time();
    uint32_t cur_seq = 0, cur_ts = 0;
    bool skipped = false;
    if (display_wait_fresh_te(&cur_seq, &cur_ts, 22)) {
        if (target_te_seq && *target_te_seq != 0 && (int32_t)(cur_seq - *target_te_seq) > 0) skipped = true;
        if (target_te_seq) *target_te_seq = cur_seq + 1U;
    } else {
        ld->te_timeouts++;
    }
    uint32_t te_wait_us = (uint32_t)esp_timer_get_time() - t_te0;

    const int band_lines = s_wfs_buf_lines;
    const int num_bands = (LCD_H + band_lines - 1) / band_lines;
    const uint16_t track_px = wf_rgb888_to_rgb565_swapped(0x2C2C30U);
    const uint16_t thumb_px = wf_rgb888_to_rgb565_swapped(0xFF4F00U);

    uint32_t f_start = 0, prev_sub_end = 0, prev_spi_done = 0, sum_ov = 0, worst_gap = 0;
    for (int b = 0; b < num_bands; b++) {
        int buf_id = b & 1;
        uint16_t *dst = (uint16_t *)(buf_id == 0 ? buf1 : buf2);
        s_lvgl_stage = 6;
        while (display_buf_get_state(buf_id) == DISP_BUF_QUEUED) {
            if (!display_wait_flush_done()) {
                ld->drain_fails++;
                return false;
            }
        }
        s_lvgl_stage = 7;
        uint32_t t_c0 = (uint32_t)esp_timer_get_time();
        int y = b * band_lines;
        int rows = (y + band_lines <= LCD_H) ? band_lines : (LCD_H - y);
        if (!wf_lc_blit_rgb565(cache, scroll_y,
                               0, y, LCD_W - 1, y + rows - 1,
                               0, y, LCD_W - 1, y + rows - 1,
                               dst, LCD_W, 0x0000U)) {
            ld->blit_fails++;
            return false;
        }
        wf_lc_draw_scrollbar(dst, LCD_W, y, rows, LCD_H, max_scroll_y, scroll_y, track_px, thumb_px);
        uint32_t t_c1 = (uint32_t)esp_timer_get_time();

        if (b > 0) {
            s_lvgl_stage = 8;
            if (!display_wait_flush_done()) {
                ld->drain_fails++;
                return false;
            }
            uint32_t done_us = 0, dur_us = 0;
            if (display_get_last_tx_completion(&done_us, &dur_us)) {
                prev_spi_done = done_us;
                uint32_t ov_s = ((int32_t)(t_c0 - prev_sub_end) > 0) ? t_c0 : prev_sub_end;
                uint32_t ov_e = ((int32_t)(t_c1 - prev_spi_done) < 0) ? t_c1 : prev_spi_done;
                if ((int32_t)(ov_e - ov_s) > 0) sum_ov += (ov_e - ov_s);
            }
        }
        s_lvgl_stage = 9;
        uint32_t t_tx = (uint32_t)esp_timer_get_time();
        if (b == 0) {
            f_start = t_tx;
            if (sample_ts_us > 0 && (int32_t)(t_tx - sample_ts_us) >= 0) {
                uint32_t age = t_tx - sample_ts_us;
                if (last_age_us) *last_age_us = age;
                if (sum_age_us) *sum_age_us += age;
                if (age_cnt) (*age_cnt)++;
            }
        } else if (prev_spi_done > 0 && (int32_t)(t_tx - prev_spi_done) >= 0) {
            uint32_t gap = t_tx - prev_spi_done;
            if (gap > worst_gap) worst_gap = gap;
        }
        if (!display_draw_bitmap_async_tagged(0, (int16_t)y, dst, LCD_W, (int16_t)rows,
                                              WF_NON_LVGL_RID, (uint16_t)b, (b == num_bands - 1))) {
            ld->submit_fails++;
            return false;
        }
        prev_sub_end = (uint32_t)esp_timer_get_time();
    }

    s_lvgl_stage = 10;
    if (!display_wait_flush_done()) {
        ld->drain_fails++;
        return false;
    }
    uint32_t fin_rid = 0, fin_done = 0, fin_dur = 0;
    bool has_fin = display_get_last_final_completion(&fin_rid, &fin_done, &fin_dur) && (fin_done > 0);
    if (!has_fin) {
        ld->stale_completions++;
    }
    wf_ld_mark_presented(ld, scroll_y);
    if (out_done_us) *out_done_us = has_fin ? fin_done : 0;
    if (out_f2l_us) *out_f2l_us = (has_fin && f_start > 0 && (int32_t)(fin_done - f_start) >= 0) ? (fin_done - f_start) : 0;
    if (out_te_us) *out_te_us = te_wait_us;
    if (out_ov_us) *out_ov_us = sum_ov;
    if (out_gap_us) *out_gap_us = worst_gap;
    if (out_skip) *out_skip = skipped;
    cache->hit_count++;
    return true;
}

static bool wflauncher_render_direct_frame(int32_t scroll_y, uint32_t sample_ts_us, bool is_drag,
                                           uint32_t *out_done_us, uint32_t *out_f2l_us,
                                           uint32_t *out_te_us, uint32_t *out_ov_us, uint32_t *out_gap_us, bool *out_skip) {
    return wf_vscroll_render_direct_frame(&s_wf_lc, &s_wf_ld, s_wf_lc_max_scroll_y, &s_wf_lc_target_te_seq,
                                          &s_wf_lc_last_age_us, &s_wf_lc_sum_age_us, &s_wf_lc_age_cnt,
                                          scroll_y, sample_ts_us, is_drag,
                                          out_done_us, out_f2l_us, out_te_us, out_ov_us, out_gap_us, out_skip);
}

static void wflauncher_run_sweep(void) {
    if (!ui_tile_launcher_obj) return;
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(20)) != pdTRUE) {
        printf("[WFLAUNCHER] sweep skipped: mutex busy\n");
        fflush(stdout);
        return;
    }
    if (!s_wf_lc.ready) (void)wflauncher_build_now();
    xSemaphoreGive(lvgl_mutex);
    if (!s_wf_lc.ready || !s_wf_lc.buf) {
        printf("[WFLAUNCHER] sweep skipped: cache not ready (%s)\n", s_wf_lc.last_reason ? s_wf_lc.last_reason : "?");
        fflush(stdout);
        return;
    }

    const int32_t max_y = s_wf_lc_max_scroll_y;
    const int32_t step = 8;
    uint32_t frames = 0, skips = 0, sum_f2l = 0, max_f2l = 0, sum_te = 0, sum_ov = 0, max_gap = 0;
    uint32_t prev_done = 0, max_inter = 0, sum_inter = 0, inter_n = 0, gt25 = 0;
    uint32_t t0_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
    wf_sp_tracker_t swp;
    wf_sp_reset(&swp);

    for (int dir = 0; dir < 2; dir++) {
        int32_t y = (dir == 0) ? 0 : max_y;
        while ((dir == 0 && y <= max_y) || (dir == 1 && y >= 0)) {
            uint32_t done_us = 0, f2l = 0, te_us = 0, ov_us = 0, gap_us = 0;
            bool skip = false;
            if (!wflauncher_render_direct_frame(y, 0, true, &done_us, &f2l, &te_us, &ov_us, &gap_us, &skip)) break;
            frames++;
            if (skip) skips++;
            sum_f2l += f2l; if (f2l > max_f2l) max_f2l = f2l;
            sum_te += te_us; sum_ov += ov_us;
            if (gap_us > max_gap) max_gap = gap_us;
            if (prev_done > 0) {
                uint32_t inter = (uint32_t)(done_us - prev_done);
                sum_inter += inter; inter_n++;
                if (inter > max_inter) max_inter = inter;
                if (inter > 25000U) gt25++;
            }
            prev_done = done_us;
            wf_sp_record(&swp, 1, y, done_us, frames, done_us != 0, true);
            y += (dir == 0) ? step : -step;
        }
    }
    uint32_t dur_ms = (uint32_t)(esp_timer_get_time() / 1000ULL) - t0_ms;
    printf("[WFLAUNCHER SWEEP] n=%lu max_y=%ld dur=%lums fps=%.1f inter=%lu/%lu/%luus f2l=%lu/%luus >25ms=%lu skip=%lu te=%luus ov=%luus gap_max=%luus fault=%lu\n",
           (unsigned long)frames, (long)max_y, (unsigned long)dur_ms,
           (dur_ms > 0) ? (frames * 1000.0f / (float)dur_ms) : 0.0f,
           (unsigned long)wf_sp_pct_us(&swp.drag, 50),
           (unsigned long)wf_sp_pct_us(&swp.drag, 95),
           (unsigned long)max_inter,
           (unsigned long)(frames ? sum_f2l / frames : 0), (unsigned long)max_f2l,
           (unsigned long)gt25, (unsigned long)skips,
           (unsigned long)(frames ? sum_te / frames : 0),
           (unsigned long)(frames ? sum_ov / frames : 0),
           (unsigned long)max_gap,
           (unsigned long)display_get_tx_fault_count());
    fflush(stdout);
    /* Restore clean LVGL view at y=0 without leaving a stale offset */
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        lv_obj_scroll_to_y(ui_tile_launcher_obj, 0, LV_ANIM_OFF);
        s_wfs_launcher_scroll_y = 0;
        lv_obj_invalidate(ui_tile_launcher_obj);
        xSemaphoreGive(lvgl_mutex);
    }
}

static void wflauncher_delete_cb(lv_event_t *e) {
    (void)e;
    s_wf_lc_visual_applied = false;
    s_wf_lc_have_snap_spec = false;
    (void)wf_ld_cancel(&s_wf_ld);
    wf_lc_free(&s_wf_lc, wflauncher_psram_free, NULL);
}

bool ui_wf_launcher_request(const char *cmd) {
    if (!cmd) return false;
    if (strcmp(cmd, "status") == 0)  { s_wf_lc_req = 0; return true; }
    if (strcmp(cmd, "off") == 0)     { s_wf_lc_req = 1; return true; }
    if (strcmp(cmd, "on") == 0)      { s_wf_lc_req = 2; return true; }
    if (strcmp(cmd, "rebuild") == 0) { s_wf_lc_req = 3; return true; }
    if (strcmp(cmd, "direct") == 0)  { s_wf_lc_req = 4; return true; }
    if (strcmp(cmd, "sweep") == 0)   { s_wf_lc_req = 5; return true; }
    return false;
}

void ui_wf_launcher_print_status(void) {
    wf_ld_mode_t eff = (s_wf_lc_mode == WF_LD_MODE_OFF || !s_wf_lc.ready) ? WF_LD_MODE_OFF : s_wf_lc_mode;
    printf("[WFLAUNCHER] mode=%s eff=%s ack_seq=%lu ready=%d vis=%d size=%ldx%ld max_y=%ld alloc=%zuB gen=%lu build=%luus builds=%lu hits=%lu fb=%lu reason=%s psram_free=%zu\n",
           wflauncher_mode_name(s_wf_lc_mode),
           wflauncher_mode_name(eff),
           (unsigned long)s_wf_lc_ack_seq,
           s_wf_lc.ready ? 1 : 0,
           s_wf_lc_visual_applied ? 1 : 0,
           (long)s_wf_lc.spec.content_w, (long)s_wf_lc.spec.content_h,
           (long)s_wf_lc_max_scroll_y,
           s_wf_lc.alloc_bytes,
           (unsigned long)s_wf_lc.generation,
           (unsigned long)s_wf_lc.build_us,
           (unsigned long)s_wf_lc.build_count,
           (unsigned long)s_wf_lc.hit_count,
           (unsigned long)s_wf_lc.fallback_count,
           s_wf_lc.last_reason ? s_wf_lc.last_reason : "?",
           heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
    printf("  direct: st=%d pres_y=%ld claims=%lu stops=%lu yh=%lu canc=%lu fail(b=%lu,te=%lu,sub=%lu,drn=%lu,st=%lu) age=%luus drag=%lu(%lu/%lu/%lu/%luus >25=%lu >250=%lu) coast=%lu(%lu/%lu/%lu/%luus >25=%lu >250=%lu)\n",
           (int)s_wf_ld.state, (long)s_wf_ld.presented_y,
           (unsigned long)s_wf_ld.claims, (unsigned long)s_wf_ld.coast_stops,
           (unsigned long)s_wf_ld.yields_horiz, (unsigned long)s_wf_ld.cancels,
           (unsigned long)s_wf_ld.blit_fails, (unsigned long)s_wf_ld.te_timeouts,
           (unsigned long)s_wf_ld.submit_fails, (unsigned long)s_wf_ld.drain_fails,
           (unsigned long)s_wf_ld.stale_completions,
           (unsigned long)(s_wf_lc_age_cnt ? s_wf_lc_sum_age_us / s_wf_lc_age_cnt : 0),
           (unsigned long)s_wf_lc_prof.drag.count,
           (unsigned long)wf_sp_pct_us(&s_wf_lc_prof.drag, 50),
           (unsigned long)wf_sp_pct_us(&s_wf_lc_prof.drag, 95),
           (unsigned long)wf_sp_pct_us(&s_wf_lc_prof.drag, 99),
           (unsigned long)s_wf_lc_prof.drag.max_us,
           (unsigned long)s_wf_lc_prof.drag.gt_25ms, (unsigned long)s_wf_lc_prof.drag.gt_250ms,
           (unsigned long)s_wf_lc_prof.coast.count,
           (unsigned long)wf_sp_pct_us(&s_wf_lc_prof.coast, 50),
           (unsigned long)wf_sp_pct_us(&s_wf_lc_prof.coast, 95),
           (unsigned long)wf_sp_pct_us(&s_wf_lc_prof.coast, 99),
           (unsigned long)s_wf_lc_prof.coast.max_us,
           (unsigned long)s_wf_lc_prof.coast.gt_25ms, (unsigned long)s_wf_lc_prof.coast.gt_250ms);
    fflush(stdout);
}

static bool wfwidgets_cancel_direct_locked(bool sync_lvgl) {
    bool drained = display_wait_flush_done();
    if (!drained) {
        s_wf_wd.drain_fails++;
        return false;
    }
    int32_t final_y = wf_ld_cancel(&s_wf_wd);
    s_wf_wc_target_te_seq = 0;
    wf_sp_break_pair(&s_wf_wc_prof);
    if (sync_lvgl && ui_tile_widgets_obj && !ui_apps_is_open()) {
        lv_obj_scroll_to_y(ui_tile_widgets_obj, (lv_coord_t)final_y, LV_ANIM_OFF);
        s_wfs_widgets_scroll_y = (lv_coord_t)final_y;
        wfs_mark_tile_dirty(WFS_TILE_WIDGETS, "scroll");
        if (s_touch_indev) lv_indev_reset(s_touch_indev, NULL);
    }
    return true;
}

static bool wfwidgets_build_now(void) {
    if (!ui_tile_widgets_obj) return false;
    if (lv_obj_is_scrolling(ui_tile_widgets_obj) || lv_anim_get(ui_tile_widgets_obj, NULL) != NULL) {
        s_wf_wc.last_reason = "busy_scroll";
        return false;
    }

    lv_area_t ta;
    lv_obj_get_coords(ui_tile_widgets_obj, &ta);
    lv_coord_t sy = lv_obj_get_scroll_y(ui_tile_widgets_obj);
    int32_t max_y2 = LCD_H;
    uint32_t cnt = lv_obj_get_child_cnt(ui_tile_widgets_obj);
    if (cnt == 0) return false;
    for (uint32_t i = 0; i < cnt; i++) {
        lv_obj_t *c = lv_obj_get_child(ui_tile_widgets_obj, i);
        if (!c) continue;
        lv_area_t ca;
        lv_obj_get_coords(c, &ca);
        int32_t ly2 = (int32_t)(ca.y2 - (ta.y1 - sy)) + 1;
        if (ly2 > max_y2) max_y2 = ly2;
    }
    int32_t h = max_y2 + 24;
    if (h < LCD_H) h = LCD_H;

    uint32_t dep_snap = s_wfs_tile_dep_rev[WFS_TILE_WIDGETS];
    wf_lc_spec_t spec = {
        .content_w = LCD_W,
        .content_h = h,
        .stride_px = LCD_W,
        .content_rev = dep_snap,
        .layout_rev = 1,
        .style_rev = 1,
        .theme_rev = 1
    };
    if (!wf_lc_prepare_buf(&s_wf_wc, &spec, wflauncher_psram_alloc, wflauncher_psram_free, NULL)) {
        printf("[WFWIDGETS] prepare failed: %s (w=%ld h=%ld)\n",
               s_wf_wc.last_reason ? s_wf_wc.last_reason : "?",
               (long)spec.content_w, (long)spec.content_h);
        fflush(stdout);
        return false;
    }

    uint32_t t0 = (uint32_t)esp_timer_get_time();
    memset(s_wf_wc.buf, 0x00, s_wf_wc.alloc_bytes);

    lv_coord_t base_y = (lv_coord_t)(ta.y1 - sy);
    lv_area_t buf_area = {
        .x1 = ta.x1,
        .y1 = base_y,
        .x2 = (lv_coord_t)(ta.x1 + spec.content_w - 1),
        .y2 = (lv_coord_t)(base_y + spec.content_h - 1)
    };
    lv_disp_t *obj_disp = lv_obj_get_disp(ui_tile_widgets_obj);
    if (!obj_disp || !obj_disp->driver) return false;
    lv_disp_drv_t drv;
    lv_disp_drv_init(&drv);
    drv.hor_res = (lv_coord_t)spec.content_w;
    drv.ver_res = (lv_coord_t)spec.content_h;
    lv_disp_drv_use_generic_set_px_cb(&drv, LV_IMG_CF_TRUE_COLOR);

    lv_disp_t fake_disp;
    memset(&fake_disp, 0, sizeof(fake_disp));
    fake_disp.driver = &drv;
    lv_draw_ctx_t *draw_ctx = lv_mem_alloc(obj_disp->driver->draw_ctx_size);
    if (!draw_ctx) {
        s_wf_wc.last_reason = "draw_ctx_oom";
        s_wf_wc.fallback_count++;
        return false;
    }
    obj_disp->driver->draw_ctx_init(fake_disp.driver, draw_ctx);
    fake_disp.driver->draw_ctx = draw_ctx;
    draw_ctx->buf = (void *)s_wf_wc.buf;
    draw_ctx->buf_area = &buf_area;
    drv.draw_ctx = draw_ctx;

    lv_disp_t *refr_ori = _lv_refr_get_disp_refreshing();
    _lv_refr_set_disp_refreshing(&fake_disp);
    for (uint32_t i = 0; i < cnt; i++) {
        lv_obj_t *c = lv_obj_get_child(ui_tile_widgets_obj, i);
        if (!c || lv_obj_has_flag(c, LV_OBJ_FLAG_HIDDEN)) continue;
        lv_area_t ca, clip;
        lv_obj_get_coords(c, &ca);
        /* Skip static decorative scrollbar rects on right edge so only live scrollbar draws. */
        int32_t lx1 = (int32_t)(ca.x1 - ta.x1);
        int32_t cw = (int32_t)(ca.x2 - ca.x1 + 1);
        if (lx1 >= (LCD_W - 14) && cw <= 6) continue;
        if (_lv_area_intersect(&clip, &ca, &buf_area)) {
            draw_ctx->clip_area = &clip;
            lv_obj_redraw(draw_ctx, c);
        }
    }
    _lv_refr_set_disp_refreshing(refr_ori);
    obj_disp->driver->draw_ctx_deinit(fake_disp.driver, draw_ctx);
    lv_mem_free(draw_ctx);

    /* Reject publish if content dep rev changed mid-build. */
    spec.content_rev = s_wfs_tile_dep_rev[WFS_TILE_WIDGETS];
    uint32_t build_us = (uint32_t)esp_timer_get_time() - t0;
    bool ok = wf_lc_publish(&s_wf_wc, &spec, build_us);
    if (ok) {
        s_wf_wc_max_scroll_y = (spec.content_h > LCD_H) ? (spec.content_h - LCD_H) : 0;
        wf_ld_set_max_scroll(&s_wf_wd, s_wf_wc_max_scroll_y);
        printf("[WFWIDGETS] built %ldx%ld max_y=%ld (%zu B PSRAM) rev=%lu in %luus gen=%lu\n",
               (long)spec.content_w, (long)spec.content_h, (long)s_wf_wc_max_scroll_y,
               s_wf_wc.alloc_bytes, (unsigned long)dep_snap, (unsigned long)build_us, (unsigned long)s_wf_wc.generation);
        fflush(stdout);
    }
    return ok;
}

static void wfwidgets_run_sweep(void) {
    if (!ui_tile_widgets_obj) return;
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(20)) != pdTRUE) {
        printf("[WFWIDGETS] sweep skipped: mutex busy\n");
        fflush(stdout);
        return;
    }
    if (!s_wf_wc.ready || s_wf_wc.spec.content_rev != s_wfs_tile_dep_rev[WFS_TILE_WIDGETS]) {
        (void)wfwidgets_build_now();
    }
    xSemaphoreGive(lvgl_mutex);
    if (!s_wf_wc.ready || !s_wf_wc.buf) {
        printf("[WFWIDGETS] sweep skipped: cache not ready (%s)\n", s_wf_wc.last_reason ? s_wf_wc.last_reason : "?");
        fflush(stdout);
        return;
    }

    const int32_t max_y = s_wf_wc_max_scroll_y;
    const int32_t step = 8;
    uint32_t frames = 0, skips = 0, sum_f2l = 0, max_f2l = 0, sum_te = 0, sum_ov = 0, max_gap = 0;
    uint32_t prev_done = 0, max_inter = 0, gt25 = 0;
    uint32_t t0_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
    wf_sp_tracker_t swp;
    wf_sp_reset(&swp);

    for (int dir = 0; dir < 2; dir++) {
        int32_t y = (dir == 0) ? 0 : max_y;
        while ((dir == 0 && y <= max_y) || (dir == 1 && y >= 0)) {
            uint32_t done_us = 0, f2l = 0, te_us = 0, ov_us = 0, gap_us = 0;
            bool skip = false;
            if (!wf_vscroll_render_direct_frame(&s_wf_wc, &s_wf_wd, s_wf_wc_max_scroll_y, &s_wf_wc_target_te_seq,
                                                &s_wf_wc_last_age_us, &s_wf_wc_sum_age_us, &s_wf_wc_age_cnt,
                                                y, 0, true, &done_us, &f2l, &te_us, &ov_us, &gap_us, &skip)) break;
            frames++;
            if (skip) skips++;
            sum_f2l += f2l; if (f2l > max_f2l) max_f2l = f2l;
            sum_te += te_us; sum_ov += ov_us;
            if (gap_us > max_gap) max_gap = gap_us;
            if (prev_done > 0 && done_us > 0) {
                uint32_t inter = (uint32_t)(done_us - prev_done);
                if (inter > max_inter) max_inter = inter;
                if (inter > 25000U) gt25++;
            }
            if (done_us > 0) prev_done = done_us;
            wf_sp_record(&swp, 0, y, done_us, frames, done_us != 0, true);
            y += (dir == 0) ? step : -step;
        }
    }
    uint32_t dur_ms = (uint32_t)(esp_timer_get_time() / 1000ULL) - t0_ms;
    printf("[WFWIDGETS SWEEP] n=%lu max_y=%ld dur=%lums fps=%.1f inter=%lu/%lu/%luus f2l=%lu/%luus >25ms=%lu skip=%lu te=%luus ov=%luus gap_max=%luus fault=%lu\n",
           (unsigned long)frames, (long)max_y, (unsigned long)dur_ms,
           (dur_ms > 0) ? (frames * 1000.0f / (float)dur_ms) : 0.0f,
           (unsigned long)wf_sp_pct_us(&swp.drag, 50),
           (unsigned long)wf_sp_pct_us(&swp.drag, 95),
           (unsigned long)max_inter,
           (unsigned long)(frames ? sum_f2l / frames : 0), (unsigned long)max_f2l,
           (unsigned long)gt25, (unsigned long)skips,
           (unsigned long)(frames ? sum_te / frames : 0),
           (unsigned long)(frames ? sum_ov / frames : 0),
           (unsigned long)max_gap,
           (unsigned long)display_get_tx_fault_count());
    fflush(stdout);
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        lv_obj_scroll_to_y(ui_tile_widgets_obj, 0, LV_ANIM_OFF);
        s_wfs_widgets_scroll_y = 0;
        lv_obj_invalidate(ui_tile_widgets_obj);
        xSemaphoreGive(lvgl_mutex);
    }
}

bool ui_wf_widgets_request(const char *cmd) {
    if (!cmd) return false;
    if (strcmp(cmd, "status") == 0)  { s_wf_wc_req = 0; return true; }
    if (strcmp(cmd, "off") == 0)     { s_wf_wc_req = 1; return true; }
    if (strcmp(cmd, "direct") == 0)  { s_wf_wc_req = 2; return true; }
    if (strcmp(cmd, "rebuild") == 0) { s_wf_wc_req = 3; return true; }
    if (strcmp(cmd, "sweep") == 0)   { s_wf_wc_req = 4; return true; }
    return false;
}

void ui_wf_widgets_print_status(void) {
    wf_ld_mode_t eff = (s_wf_wc_mode == WF_LD_MODE_OFF || !s_wf_wc.ready) ? WF_LD_MODE_OFF : s_wf_wc_mode;
    printf("[WFWIDGETS] mode=%s eff=%s ack_seq=%lu ready=%d size=%ldx%ld max_y=%ld alloc=%zuB rev=%lu/%lu gen=%lu build=%luus hits=%lu fb=%lu reason=%s psram_free=%zu\n",
           wflauncher_mode_name(s_wf_wc_mode),
           wflauncher_mode_name(eff),
           (unsigned long)s_wf_wc_ack_seq,
           s_wf_wc.ready ? 1 : 0,
           (long)s_wf_wc.spec.content_w, (long)s_wf_wc.spec.content_h,
           (long)s_wf_wc_max_scroll_y,
           s_wf_wc.alloc_bytes,
           (unsigned long)s_wf_wc.spec.content_rev,
           (unsigned long)s_wfs_tile_dep_rev[WFS_TILE_WIDGETS],
           (unsigned long)s_wf_wc.generation,
           (unsigned long)s_wf_wc.build_us,
           (unsigned long)s_wf_wc.hit_count,
           (unsigned long)s_wf_wc.fallback_count,
           s_wf_wc.last_reason ? s_wf_wc.last_reason : "?",
           heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
    printf("  direct: st=%d pres_y=%ld claims=%lu stops=%lu yh=%lu canc=%lu fail(b=%lu,te=%lu,sub=%lu,drn=%lu,st=%lu) age=%luus drag=%lu(%lu/%lu/%lu/%luus >25=%lu >250=%lu) coast=%lu(%lu/%lu/%lu/%luus >25=%lu >250=%lu)\n",
           (int)s_wf_wd.state, (long)s_wf_wd.presented_y,
           (unsigned long)s_wf_wd.claims, (unsigned long)s_wf_wd.coast_stops,
           (unsigned long)s_wf_wd.yields_horiz, (unsigned long)s_wf_wd.cancels,
           (unsigned long)s_wf_wd.blit_fails, (unsigned long)s_wf_wd.te_timeouts,
           (unsigned long)s_wf_wd.submit_fails, (unsigned long)s_wf_wd.drain_fails,
           (unsigned long)s_wf_wd.stale_completions,
           (unsigned long)(s_wf_wc_age_cnt ? s_wf_wc_sum_age_us / s_wf_wc_age_cnt : 0),
           (unsigned long)s_wf_wc_prof.drag.count,
           (unsigned long)wf_sp_pct_us(&s_wf_wc_prof.drag, 50),
           (unsigned long)wf_sp_pct_us(&s_wf_wc_prof.drag, 95),
           (unsigned long)wf_sp_pct_us(&s_wf_wc_prof.drag, 99),
           (unsigned long)s_wf_wc_prof.drag.max_us,
           (unsigned long)s_wf_wc_prof.drag.gt_25ms, (unsigned long)s_wf_wc_prof.drag.gt_250ms,
           (unsigned long)s_wf_wc_prof.coast.count,
           (unsigned long)wf_sp_pct_us(&s_wf_wc_prof.coast, 50),
           (unsigned long)wf_sp_pct_us(&s_wf_wc_prof.coast, 95),
           (unsigned long)wf_sp_pct_us(&s_wf_wc_prof.coast, 99),
           (unsigned long)s_wf_wc_prof.coast.max_us,
           (unsigned long)s_wf_wc_prof.coast.gt_25ms, (unsigned long)s_wf_wc_prof.coast.gt_250ms);
    fflush(stdout);
}



void ui_print_crash_status(void) {
    printf("  ui: stage=%u parked=%d stack_min_bytes=%lu\n",
           (unsigned)s_lvgl_stage, (int)s_display_sleeping,
           s_display_task ? (unsigned long)uxTaskGetStackHighWaterMark(s_display_task) : 0UL);
    if (s_wdt_pm.magic == WF_WDT_PM_MAGIC && s_wdt_pm.count > 0) {
        printf("  stalled_command=%d\n", (int)s_wdt_pm.pm.command_pending);
        printf("  wdt_pm: count=%lu age=%lums m=%u st=%u %u->%u l=%u s=%u op=0x%02X ch=%u ret=%ld b=%u px=%d owner=%d q=%lu r=%lu in=%d ack=%d fault=%d cs=%u cb=%lu\n",
               (unsigned long)s_wdt_pm.count, (unsigned long)s_wdt_pm.age_ms,
               (unsigned)s_wdt_pm.mode, (unsigned)s_wdt_pm.state,
               (unsigned)s_wdt_pm.origin, (unsigned)s_wdt_pm.target,
               (unsigned)s_wdt_pm.lvgl_stage, (unsigned)s_wdt_pm.spi_stage,
               (unsigned)s_wdt_pm.spi_opcode, (unsigned)s_wdt_pm.spi_chunk, (long)s_wdt_pm.spi_ret,
               (unsigned)s_wdt_pm.band_idx, (int)s_wdt_pm.disp_px,
               (int)s_wdt_pm.pm.last_owner,
               (unsigned long)s_wdt_pm.pm.queued_chunks, (unsigned long)s_wdt_pm.pm.returned_chunks,
               s_wdt_pm.pm.in_flight_chunks, s_wdt_pm.pm.lvgl_ack_pending ? 1 : 0,
               s_wdt_pm.pm.tx_faulted ? 1 : 0, (unsigned)s_wdt_pm.pm.cs_level,
               (unsigned long)s_wdt_pm.pm.ack_callbacks);
    } else {
        printf("  wdt_pm: none\n");
    }
}
