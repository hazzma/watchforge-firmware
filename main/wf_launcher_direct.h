#ifndef WF_LAUNCHER_DIRECT_H
#define WF_LAUNCHER_DIRECT_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    WF_LD_MODE_OFF    = 0, /* live LVGL drawing (production default) */
    WF_LD_MODE_HOSTED = 1, /* LVGL-hosted cached image (M3.8 pilot) */
    WF_LD_MODE_DIRECT = 2, /* direct async DMA band compositor */
} wf_ld_mode_t;

typedef enum {
    WF_LD_IDLE = 0,
    WF_LD_HOLDING,
    WF_LD_DRAGGING,
    WF_LD_COASTING,
} wf_ld_state_t;

typedef enum {
    WF_LD_ACT_NONE = 0,
    WF_LD_ACT_CLAIM_DRAG,     /* vertical intent claimed: cancel LVGL press */
    WF_LD_ACT_RENDER,         /* compose & display frame at out_y */
    WF_LD_ACT_STOP_COAST,     /* re-touch stopped coast: suppress click */
    WF_LD_ACT_YIELD_HORIZ,    /* horizontal intent: yield to swipe arbiter */
    WF_LD_ACT_SETTLE_HANDOFF, /* finished coast/drag: sync LVGL & release */
} wf_ld_action_t;

typedef struct {
    wf_ld_state_t state;
    int32_t       max_scroll_y;
    int32_t       start_x;
    int32_t       start_y;
    int32_t       start_scroll_y;
    int32_t       cur_scroll_y;
    int32_t       presented_y;     /* last FULLY presented offset (advances only after final drain) */
    int32_t       last_touch_y;
    uint32_t      last_touch_us;
    float         vel_px_per_s;   /* >0 scrolls content up (scroll_y increases) */
    float         pos_f;
    uint32_t      last_step_us;
    bool          was_pressed;
    bool          suppress_click;
    bool          reset_te_seq;
    uint32_t      claims;
    uint32_t      coast_stops;
    uint32_t      yields_horiz;
    uint32_t      cancels;
    uint32_t      frames;
    uint32_t      blit_fails;
    uint32_t      te_timeouts;
    uint32_t      submit_fails;
    uint32_t      drain_fails;
    uint32_t      stale_completions;
} wf_ld_t;

void wf_ld_init(wf_ld_t *ld);
void wf_ld_set_max_scroll(wf_ld_t *ld, int32_t max_scroll_y);
bool wf_ld_is_active(const wf_ld_t *ld);
void wf_ld_mark_presented(wf_ld_t *ld, int32_t y);

wf_ld_action_t wf_ld_touch(wf_ld_t *ld, bool pressed, int32_t x, int32_t y,
                           int32_t lvgl_scroll_y, uint32_t now_us,
                           int32_t *out_y);

wf_ld_action_t wf_ld_step(wf_ld_t *ld, uint32_t now_us, int32_t *out_y);
int32_t wf_ld_cancel(wf_ld_t *ld);

/* Pure-C histogram scroll profiler (no 64-sample truncation, wrap-safe deltas). */
#define WF_SP_BINS 101 /* 0..99 ms (1 ms each), bin 100 = >=100 ms */
typedef struct {
    uint32_t bins[WF_SP_BINS];
    uint32_t count;
    uint32_t max_us;
    uint32_t gt_25ms;
    uint32_t gt_33ms;
    uint32_t gt_250ms;
} wf_sp_hist_t;

typedef struct {
    wf_sp_hist_t drag;
    wf_sp_hist_t coast;
    bool         has_last;
    int32_t      last_y;
    uint32_t     last_ts_us;
    uint32_t     last_frame_id;
    uint32_t     unchanged_cnt;
    uint32_t     missing_cnt;
    int32_t      last_owner;
} wf_sp_tracker_t;

void wf_sp_reset(wf_sp_tracker_t *t);
void wf_sp_break_pair(wf_sp_tracker_t *t);
void wf_sp_record(wf_sp_tracker_t *t, int32_t owner, int32_t y,
                  uint32_t final_done_us, uint32_t frame_id,
                  bool has_final_ts, bool is_drag);
uint32_t wf_sp_pct_us(const wf_sp_hist_t *h, uint32_t pct);

#ifdef __cplusplus
}
#endif

#endif /* WF_LAUNCHER_DIRECT_H */
