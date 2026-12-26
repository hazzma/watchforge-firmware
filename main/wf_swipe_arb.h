#ifndef WF_SWIPE_ARB_H
#define WF_SWIPE_ARB_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define WFS_WIDTH           410
#define WFS_HEIGHT          502
#define WFS_INTENT_PX       8
#define WFS_FLICK_VEL_PX_S  350
#define WFS_SETTLE_MAX_US   180000U
#define WFS_SETTLE_MIN_US   60000U

typedef enum {
    WFS_TILE_HOME = 0,     // (1, 1)
    WFS_TILE_WIDGETS = 1,  // (2, 1)
    WFS_TILE_LAUNCHER = 2, // (0, 1)
    WFS_TILE_NOTIF = 3,    // (1, 0)
    WFS_TILE_CC = 4,       // (1, 2)
    WFS_TILE_COUNT = 5,
    WFS_TILE_INVALID = 255
} wfs_tile_t;

typedef enum {
    WFS_MODE_LIVE = 0,
    WFS_MODE_CACHED = 1
} wfs_mode_t;

typedef enum {
    WFS_IDLE = 0,
    WFS_CANDIDATE,
    WFS_NATIVE_LOCKED,
    WFS_DRAGGING,
    WFS_SETTLING
} wfs_state_t;

// Matches wf_motion enum values (WF_LEFT=0, WF_RIGHT=1, WF_UP=2, WF_DOWN=3)
typedef enum {
    WFS_DIR_LEFT = 0,
    WFS_DIR_RIGHT = 1,
    WFS_DIR_UP = 2,
    WFS_DIR_DOWN = 3
} wfs_dir_t;

typedef enum {
    WFS_FB_NONE = 0,
    WFS_FB_MODE_LIVE,
    WFS_FB_INELIGIBLE_SCREEN,
    WFS_FB_VERTICAL_SCROLL,
    WFS_FB_WRONG_DIR,
    WFS_FB_CACHE_NOT_READY,
    WFS_FB_ABORTED_CALL,
    WFS_FB_ABORTED_SLEEP,
    WFS_FB_ABORTED_FAULT
} wfs_fallback_t;

typedef struct {
    wfs_mode_t mode;
    wfs_state_t state;
    wfs_dir_t dir;
    wfs_fallback_t last_fallback;

    bool was_pressed;
    int16_t start_x;
    int16_t start_y;
    int16_t cur_x;
    int16_t cur_y;
    int16_t prev_x;
    int16_t prev_y;
    uint32_t start_ts_us;
    uint32_t cur_ts_us;
    uint32_t prev_ts_us;

    wfs_tile_t origin_tile;
    wfs_tile_t target_tile;
    int16_t span_px;
    int16_t cur_disp_px;
    int16_t last_disp_px;

    int16_t settle_start_px;
    int16_t settle_target_px;
    uint32_t settle_start_us;
    uint32_t settle_dur_us;
    bool settle_commit;

    uint32_t cache_hits;
    uint32_t cache_misses;
} wfs_arb_t;

const char *wfs_fallback_str(wfs_fallback_t fb);
void wfs_tile_col_row(wfs_tile_t tile, uint8_t *out_col, uint8_t *out_row);
void wfs_arb_init(wfs_arb_t *a);
bool wfs_arb_is_busy(const wfs_arb_t *a);
bool wfs_arb_set_mode(wfs_arb_t *a, wfs_mode_t mode);
bool wfs_arb_on_touch(wfs_arb_t *a, bool pressed, int16_t x, int16_t y, uint32_t ts_us,
                      bool eligible_screen, wfs_tile_t active_tile, bool notif_at_bottom,
                      uint8_t caches_mask, bool *out_cancel_lvgl);
bool wfs_arb_step_frame(wfs_arb_t *a, uint32_t now_us, int16_t *out_disp_px,
                        bool *out_finished, wfs_tile_t *out_final_tile);
bool wfs_arb_step_frame_ex(wfs_arb_t *a, uint32_t now_us, bool force_redraw, int16_t *out_disp_px,
                           bool *out_finished, wfs_tile_t *out_final_tile);
void wfs_arb_abort(wfs_arb_t *a, wfs_fallback_t reason, wfs_tile_t *out_restore_tile);

#ifdef __cplusplus
}
#endif

#endif // WF_SWIPE_ARB_H
