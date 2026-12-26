#ifndef WF_ROW_BRIGHT_H
#define WF_ROW_BRIGHT_H

#include "wf_surface.h"
#include "wf_font.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define WF_BRIGHT_ROW_X      0
#define WF_BRIGHT_ROW_Y      56
#define WF_BRIGHT_ROW_W      410
#define WF_BRIGHT_ROW_H      52

#define WF_BRIGHT_SL_X       16
#define WF_BRIGHT_SL_Y       72
#define WF_BRIGHT_SL_W       300
#define WF_BRIGHT_SL_H       12
#define WF_BRIGHT_SL_RAD     6
#define WF_BRIGHT_KNOB_RAD   10

#define WF_BRIGHT_LBL_X      330
#define WF_BRIGHT_LBL_Y      68
#define WF_BRIGHT_LBL_W      64
#define WF_BRIGHT_LBL_H      32

#define WF_BRIGHT_BG_HEX     0x000000U
#define WF_BRIGHT_TRK_HEX    0x141416U
#define WF_BRIGHT_ACT_HEX    0xFF4F00U
#define WF_BRIGHT_TXT_HEX    0xFFFFFFU

typedef struct {
    uint8_t  brightness_pct; /* 10..100 */
    uint32_t rev;
    int16_t  translate_x;    /* Screen-space X offset of Control Center tile */
    int16_t  translate_y;    /* Screen-space Y offset of Control Center tile */
} wf_row_bright_state_t;

typedef struct {
    uint16_t *static_backing; /* 410 * 52 * 2 = 42,640 bytes (caller-allocated, e.g. PSRAM) */
    size_t    backing_cap_bytes;
    bool      valid;
    uint32_t  key_bg;
    uint32_t  key_trk;
    wf_px_fmt_t key_fmt;
    uint32_t  hits;
    uint32_t  misses;
    uint32_t  rebuilds;
    uint64_t  bytes_copied;
    uint32_t  fallbacks;
    uint8_t   last_pct;
    bool      has_last_bounds;
    wf_rect_t last_dirty_local;
} wf_row_bright_cache_t;

void wf_row_bright_cache_init(wf_row_bright_cache_t *c, uint16_t *backing_buf, size_t cap_bytes);
void wf_row_bright_cache_invalidate(wf_row_bright_cache_t *c);

wf_rect_t wf_row_bright_dynamic_bounds(uint8_t pct);
wf_rect_t wf_row_bright_dirty_union(const wf_row_bright_cache_t *c, uint8_t new_pct);

/* Draw brightness row into any surface (full tile, 52-row strip, or 80-row panel band).
 * If cache != NULL and use_cache == true, copies static backing first (rebuilding on key miss)
 * and draws dynamic fill, thumb, and percentage text on top.
 * If use_cache == false or backing is missing, draws backing + track + dynamic elements live. */
bool wf_row_bright_render(wf_surface_t *dst, const wf_font_t *font,
                          const wf_row_bright_state_t *st,
                          wf_row_bright_cache_t *cache, bool use_cache);

#ifdef __cplusplus
}
#endif

#endif /* WF_ROW_BRIGHT_H */
