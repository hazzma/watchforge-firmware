#include <math.h>
#include "ui_integration.h"
#include "display_co5300.h"
#include "wf_frame_trace.h"
#include "touch_cst9217.h"
#include "wifi_manager.h"
#include "pwr_manager.h"
#include "ui/ui.h"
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
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "esp_system.h"
#include "esp_sleep.h"
#include "driver/rtc_io.h"
#include "freertos/task.h"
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
static SemaphoreHandle_t s_lvgl_wake_sem = NULL;
static volatile bool s_lvgl_parked = false;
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

#if WF_FRAME_TRACE
static wf_trace_acct_t s_wf_acct;
static wf_refresh_rec_t *s_wf_rec_buf = NULL;
static uint32_t *s_wf_inter_buf = NULL;
static uint32_t s_wf_cur_refresh_id = 0;
static uint16_t s_wf_cur_band_idx = 0;
static int s_wf_actual_buf_lines = 0;
static volatile wf_workload_t s_wf_req_wl = WF_WL_NONE;
static volatile bool s_wf_req_dump = false;
static uint32_t s_wf_wl_start_ms = 0;
static uint32_t s_wf_wl_step = 0;
static uint32_t s_wf_wl_last_step_ms = 0;
static wf_trace_summary_t s_wf_last_summary[5];
static bool s_wf_has_summary[5] = {false};

static void wf_on_tx_result(uint32_t refresh_id, bool is_last_chunk, bool is_last_band,
                            bool ok, bool is_timeout, uint32_t done_us, uint32_t dma_dur_us) {
    wf_trace_on_tx_result(&s_wf_acct, refresh_id, is_last_chunk, is_last_band, ok, is_timeout, done_us, dma_dur_us);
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
    if (s_has_in_flight_slice) {
        uint32_t t_w0 = esp_timer_get_time();
        display_wait_flush_done();
        uint32_t t_w1 = esp_timer_get_time();
        flush_buf_wait = (t_w1 - t_w0);
        s_cur_dma_wait_us += flush_buf_wait;
        s_has_in_flight_slice = false;
    }

    // Safely apply any pending brightness changes while SPI DMA is completely idle
    display_apply_pending_brightness();

    // 2. Hardware V-Sync: Smart TE V-Blank Window on first slice
    uint32_t t_te0 = esp_timer_get_time();
    bool te_ret = true;
    if (area->y1 == 0) {
        te_ret = display_wait_te_smart();
    }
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
#if WF_FRAME_TRACE
    bool is_last_band = lv_disp_flush_is_last(drv);
    uint16_t b_idx = s_wf_cur_band_idx++;
    uint32_t rid = s_wf_cur_refresh_id;
    display_draw_bitmap_async_tagged(area->x1, area->y1, (const uint16_t *)color_p, w, h,
                                     rid, b_idx, is_last_band);
#else
    display_draw_bitmap_async(area->x1, area->y1, (const uint16_t *)color_p, w, h);
#endif
    uint32_t flush_spi_cmd = display_get_last_spi_cmd_time_us();
    uint32_t flush_q_block = display_get_last_queue_block_time_us();

#if WF_FRAME_TRACE
    wf_trace_on_band_submit(&s_wf_acct, rid, area->x1, area->y1, area->x2, area->y2,
                            is_last_band, te_ret, flush_te_wait, flush_buf_wait,
                            flush_spi_cmd + flush_q_block, (uint32_t)esp_timer_get_time());
#else
    (void)te_ret;
#endif

    s_cur_spi_cmd_us += flush_spi_cmd;
    s_cur_queue_block_us += flush_q_block;
    s_cur_dma_transfer_us += display_get_last_dma_time_us();
    s_has_in_flight_slice = true;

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

    // 4. Release buffer to LVGL
    lv_disp_flush_ready(drv);
}

static void my_touch_read_cb(lv_indev_drv_t *indev_drv, lv_indev_data_t *data) {
    uint16_t tx = 0, ty = 0;
    bool pressed = touch_read(&tx, &ty);
    data->point.x = (lv_coord_t)tx;
    data->point.y = (lv_coord_t)ty;
    if (ui_gesture_process_touch(pressed, (lv_coord_t)tx, (lv_coord_t)ty)) {
        data->state = LV_INDEV_STATE_REL;
        return;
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
        if (!lvgl_ready || s_display_sleeping) {
            if (s_display_sleeping && s_lvgl_wake_sem) {
                s_lvgl_parked = true;
                xSemaphoreTake(s_lvgl_wake_sem, portMAX_DELAY);
                s_lvgl_parked = false;
            } else {
                vTaskDelay(pdMS_TO_TICKS(10));
            }
            continue;
        }

        if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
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
#if WF_FRAME_TRACE
            wf_trace_post_handler(frame_dt);
#endif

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
        static int32_t s_last_val = -1;
        if (val == s_last_val) return;
        s_last_val = val;

        // Map 0..100% to 15..255 to keep safe minimum visible brightness
        uint8_t d_bright = (uint8_t)(15 + ((val * (255 - 15)) / 100));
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
    display_co5300_init();

    // 2. Initialize LVGL Core
    lv_init();

    if (!s_lvgl_wake_sem) {
        s_lvgl_wake_sem = xSemaphoreCreateBinary();
    }

    // High-Resolution 1ms Periodic Tick Timer for LVGL
    const esp_timer_create_args_t tick_timer_args = {
        .callback = &lv_tick_task,
        .name = "lv_tick_timer"
    };
    esp_timer_create(&tick_timer_args, &s_tick_timer);
    esp_timer_start_periodic(s_tick_timer, 1000); // 1ms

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

    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, buf_pixels);

    // 4. Register Display Driver with Hardware Coordinate Rounder
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = LCD_W;
    disp_drv.ver_res = LCD_H;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.rounder_cb = my_rounder_cb; // Force 2-pixel aligned dirty areas
#if WF_FRAME_TRACE
    s_wf_actual_buf_lines = lines;
    disp_drv.render_start_cb = wf_render_start_cb;
    s_wf_rec_buf = (wf_refresh_rec_t *)heap_caps_malloc(WF_TRACE_MAX_RECORDS * sizeof(wf_refresh_rec_t), MALLOC_CAP_SPIRAM);
    s_wf_inter_buf = (uint32_t *)heap_caps_malloc(WF_TRACE_MAX_RECORDS * sizeof(uint32_t), MALLOC_CAP_SPIRAM);
    wf_trace_acct_init(&s_wf_acct, s_wf_rec_buf, s_wf_inter_buf, (s_wf_rec_buf && s_wf_inter_buf) ? WF_TRACE_MAX_RECORDS : 0);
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
    lv_indev_drv_register(&indev_drv);

    // 6. Initialize Watch OS v2 UI (6 Watchfaces + 5-Tile Core + Lazy Sub-Apps)
    ui_init();
    ui_aod_init();

    // 7. Bind Control Center Brightness Slider (ui_cc_bright_slider)
    if (ui_cc_bright_slider) {
        lv_slider_set_range(ui_cc_bright_slider, 0, 100);
        lv_slider_set_value(ui_cc_bright_slider, 80, LV_ANIM_OFF);
        lv_obj_add_event_cb(ui_cc_bright_slider, bright_slider_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
        display_set_brightness(210); // Initial 80% brightness
    }

    // 9. Floating FPS Counter removed for clean production UI
    (void)fps_label;

    // 10. Unused legacy handler silencers
    (void)abt_reboot_event_cb;
    (void)pwr_mode_btn_event_cb;
    (void)wifi_add_net_event_cb;

    lvgl_ready = true;

    // 8. Spawn LVGL Display Task on Core 1 (Priority 5)
    BaseType_t task_ok = xTaskCreatePinnedToCore(lvgl_display_task, "lvgl_task", 12288,
        NULL,
        5,
        NULL,
        1 // Pinned to Core 1
    );
    if (task_ok != pdPASS) {
        ESP_LOGE(TAG, "CRITICAL: Failed to create lvgl_task! Free internal SRAM: %zu",
                 heap_caps_get_free_size(MALLOC_CAP_INTERNAL));
    }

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

void ui_update_time(uint8_t hour, uint8_t min, uint8_t sec, const char *date_str) {
    if (!lvgl_ready || s_display_sleeping) return;
    if (!ui_is_on_home()) return;
    if (!ui_lvgl_lock()) return;

    static int s_last_h = -1, s_last_m = -1, s_last_s = -1;
    static char s_last_date[32] = "";
    bool changed = (hour != s_last_h || min != s_last_m || sec != s_last_s);
    if (date_str && strncmp(s_last_date, date_str, sizeof(s_last_date) - 1) != 0) {
        strncpy(s_last_date, date_str, sizeof(s_last_date) - 1);
        s_last_date[sizeof(s_last_date) - 1] = '\0';
        changed = true;
    }
    if (changed) {
        s_last_h = hour;
        s_last_m = min;
        s_last_s = sec;
        ui_wf_update_time(hour, min, sec, s_last_date);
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
    s_cur_batt = pct_i;
    ui_wf_update_metrics(s_cur_steps, s_cur_bpm, s_cur_batt, ble_manager_is_connected());
    ui_core_refresh_live();
    ui_lvgl_unlock();
}

void ui_update_health(uint32_t steps, uint16_t bpm, uint8_t spo2, uint16_t co2) {
    (void)spo2;
    (void)co2;
    if (!lvgl_ready || s_display_sleeping) return;
    if (!ui_lvgl_lock()) return;
    s_cur_steps = steps;
    s_cur_bpm = bpm;
    ui_wf_update_metrics(s_cur_steps, s_cur_bpm, s_cur_batt, ble_manager_is_connected());
    ui_core_refresh_live();
    ui_lvgl_unlock();
}

void ui_update_imu(float ax_g, float ay_g) {
    if (!lvgl_ready || s_display_sleeping || !ui_is_on_home()) return;
    if (!ui_lvgl_lock()) return;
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

void ui_suspend_for_sleep(void) {
    if (!lvgl_ready) return;
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        ui_gesture_set_enabled(false);
        lv_anim_del_all();
        lv_timer_enable(false);
        s_display_sleeping = true;
        xSemaphoreGive(lvgl_mutex);
    } else {
        s_display_sleeping = true;
    }
    if (s_tick_timer) {
        esp_timer_stop(s_tick_timer);
    }
    for (int i = 0; i < 20 && !s_lvgl_parked; i++) {
        vTaskDelay(pdMS_TO_TICKS(5));
    }
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        if (s_has_in_flight_slice) {
            display_wait_flush_done();
            s_has_in_flight_slice = false;
        }
        xSemaphoreGive(lvgl_mutex);
    }
}

void ui_resume_and_render_first_frame(void) {
    if (!lvgl_ready) return;
    if (s_tick_timer) {
        esp_timer_start_periodic(s_tick_timer, 1000);
    }
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        s_display_sleeping = false;
        lv_timer_enable(true);
        ui_gesture_set_enabled(true);
        lv_obj_invalidate(lv_scr_act());
        lv_refr_now(NULL); // Render Frame 1 to GRAM BEFORE Display ON
        if (s_has_in_flight_slice) {
            display_wait_flush_done();
            s_has_in_flight_slice = false;
        }
        xSemaphoreGive(lvgl_mutex);
    } else {
        s_display_sleeping = false;
    }
}

void ui_unpark_lvgl_task(void) {
    if (s_lvgl_wake_sem) {
        xSemaphoreGive(s_lvgl_wake_sem);
    }
}

void ui_aod_enter_and_render(uint8_t hour, uint8_t min, const char *date_str, uint8_t soc_pct, uint8_t hw_bright) {
    if (!lvgl_ready) return;
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        display_set_brightness(hw_bright);
        ui_aod_show(hour, min, date_str, soc_pct, true);
        s_display_sleeping = false;
        lv_refr_now(NULL);
        if (s_has_in_flight_slice) {
            display_wait_flush_done();
            s_has_in_flight_slice = false;
        }
        display_apply_pending_brightness();
        s_display_sleeping = true;
        xSemaphoreGive(lvgl_mutex);
    }
}

void ui_aod_render_tick(uint8_t hour, uint8_t min, const char *date_str, uint8_t soc_pct, bool advance_shift, uint8_t hw_bright) {
    if (!lvgl_ready) return;
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        display_set_brightness(hw_bright);
        ui_aod_update(hour, min, date_str, soc_pct, advance_shift);
        s_display_sleeping = false;
        lv_refr_now(NULL);
        if (s_has_in_flight_slice) {
            display_wait_flush_done();
            s_has_in_flight_slice = false;
        }
        display_apply_pending_brightness();
        s_display_sleeping = true;
        xSemaphoreGive(lvgl_mutex);
    }
}

void ui_aod_exit(void) {
    if (!lvgl_ready) return;
    if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        ui_aod_hide();
        xSemaphoreGive(lvgl_mutex);
    }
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

    s_display_sleeping = true;
    max30103_shutdown();
    touch_cst9217_sleep();
    lsm6dso_set_tilt_wake_enabled(false);
    lsm6dso_clear_tilt_int();
    display_sleep_enter();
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
    printf("[WFTRACE][%s] dur=%.1fms start=%lu sub=%lu done=%lu fail=%lu full=%lu part=%lu y0=%lu bands=%lu px=%llu\n",
           wf_workload_name(s->workload), s->active_duration_us / 1000.0,
           (unsigned long)s->started_refreshes, (unsigned long)s->submitted_refreshes,
           (unsigned long)s->completed_refreshes, (unsigned long)s->failed_refreshes,
           (unsigned long)s->full_refreshes, (unsigned long)s->partial_refreshes,
           (unsigned long)s->y0_flush_count, (unsigned long)s->total_bands,
           (unsigned long long)s->total_pixels);
    printf("  FPS=%.2f TE(n=%lu avg=%luus min=%lu max=%lu gaps=%lu wake=%lu) drop=%lu ovr=%lu tmo=%lu\n",
           s->tagged_fps, (unsigned long)s->te_samples, (unsigned long)s->te_avg_us,
           (unsigned long)s->te_min_us, (unsigned long)s->te_max_us,
           (unsigned long)s->te_gaps, (unsigned long)s->te_wake_gaps,
           (unsigned long)s->dropped_records, (unsigned long)s->overwritten_records,
           (unsigned long)s->timeout_count);
    printf("  inter(us) p50=%lu p95=%lu p99=%lu max=%lu | r2d(us) p50=%lu p95=%lu p99=%lu max=%lu\n",
           (unsigned long)s->inter_p50_us, (unsigned long)s->inter_p95_us,
           (unsigned long)s->inter_p99_us, (unsigned long)s->inter_max_us,
           (unsigned long)s->r2d_p50_us, (unsigned long)s->r2d_p95_us,
           (unsigned long)s->r2d_p99_us, (unsigned long)s->r2d_max_us);
    printf("  sums(us): te_wait=%lu queue=%lu dma_span=%lu buf_wait=%lu | est_handler_res_avg=%luus\n",
           (unsigned long)s->te_wait_sum_us, (unsigned long)s->queue_sum_us,
           (unsigned long)s->dma_span_sum_us, (unsigned long)s->buf_wait_sum_us,
           (unsigned long)s->handler_res_avg_us);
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
    printf("Internal Free=%zu Min=%zu MaxBlk=%zu | DMA Free=%zu MaxBlk=%zu | PSRAM Free=%zu Min=%zu MaxBlk=%zu\n",
           heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
           heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL),
           heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL),
           heap_caps_get_free_size(MALLOC_CAP_DMA),
           heap_caps_get_largest_free_block(MALLOC_CAP_DMA),
           heap_caps_get_free_size(MALLOC_CAP_SPIRAM),
           heap_caps_get_minimum_free_size(MALLOC_CAP_SPIRAM),
           heap_caps_get_largest_free_block(MALLOC_CAP_SPIRAM));
    for (int i = 1; i <= 4; i++) {
        if (s_wf_has_summary[i]) wf_print_summary(&s_wf_last_summary[i]);
    }
    printf("=====================================\n");
    fflush(stdout);
}

static void wf_trace_pre_handler(void) {
    if (s_wf_req_dump) {
        s_wf_req_dump = false;
        wf_print_dump();
    }
    if (!s_wf_acct.active && s_wf_req_wl != WF_WL_NONE) {
        wf_workload_t wl = s_wf_req_wl;
        s_wf_req_wl = WF_WL_NONE;
        if (ui_main_tileview && wl == WF_WL_SWEEP) {
            lv_obj_set_tile_id(ui_main_tileview, 1, 1, LV_ANIM_OFF);
            lv_refr_now(NULL);
        }
        display_wait_flush_done();
        s_wf_wl_start_ms = (uint32_t)(esp_timer_get_time() / 1000);
        s_wf_wl_last_step_ms = s_wf_wl_start_ms;
        s_wf_wl_step = 0;
        wf_trace_acct_begin(&s_wf_acct, wl, (uint32_t)esp_timer_get_time());
        printf("[WFTRACE] Started workload: %s\n", wf_workload_name(wl));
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
        wf_trace_summarize(&s_wf_acct, &s_wf_last_summary[wl], scr_r2d, scr_int);
        s_wf_has_summary[wl] = true;
        if (scr_r2d) free(scr_r2d);
        if (scr_int) free(scr_int);
        wf_print_summary(&s_wf_last_summary[wl]);
    }
}

bool ui_wf_trace_request(const char *cmd) {
    if (!cmd) return false;
    if (strcmp(cmd, "idle") == 0) s_wf_req_wl = WF_WL_IDLE;
    else if (strcmp(cmd, "sweep") == 0) s_wf_req_wl = WF_WL_SWEEP;
    else if (strcmp(cmd, "lower") == 0) s_wf_req_wl = WF_WL_LOWER;
    else if (strcmp(cmd, "multi") == 0) s_wf_req_wl = WF_WL_MULTI;
    else if (strcmp(cmd, "dump") == 0) s_wf_req_dump = true;
    else if (strcmp(cmd, "status") == 0) ui_wf_trace_print_status();
    else return false;
    return true;
}

void ui_wf_trace_print_status(void) {
    printf("[WFTRACE] enabled=1 active=%d wl=%s records=%zu\n",
           s_wf_acct.active ? 1 : 0, wf_workload_name(s_wf_acct.workload), s_wf_acct.record_cnt);
    fflush(stdout);
}
#else
bool ui_wf_trace_request(const char *cmd) { (void)cmd; return false; }
void ui_wf_trace_print_status(void) { printf("[WFTRACE] enabled=0\n"); fflush(stdout); }
#endif


