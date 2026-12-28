#ifndef WF_LAUNCHER_CACHE_H
#define WF_LAUNCHER_CACHE_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define WF_LC_MAX_BYTES (1024U * 1024U) /* 1 MiB hard cap in PSRAM */

typedef void *(*wf_lc_alloc_fn)(size_t bytes, void *ctx);
typedef void  (*wf_lc_free_fn)(void *ptr, void *ctx);

typedef struct {
    int32_t content_w;
    int32_t content_h;
    int32_t stride_px;
    uint32_t content_rev;
    uint32_t layout_rev;
    uint32_t style_rev;
    uint32_t theme_rev;
} wf_lc_spec_t;

typedef struct {
    int32_t src_x;
    int32_t src_y;
    int32_t dst_x;
    int32_t dst_y;
    int32_t copy_w;
    int32_t copy_h;
} wf_lc_blit_t;

typedef struct {
    bool        enabled;          /* runtime off/on switch, default false */
    bool        ready;            /* true only after complete matching publish */
    uint16_t   *buf;              /* PSRAM RGB565 surface (LV_COLOR_16_SWAP=1 native order) */
    size_t      alloc_bytes;
    wf_lc_spec_t spec;
    uint32_t    generation;
    uint32_t    build_us;
    uint32_t    build_count;
    uint32_t    hit_count;
    uint32_t    fallback_count;
    const char *last_reason;
} wf_launcher_cache_t;

void wf_lc_init(wf_launcher_cache_t *c);
void wf_lc_set_enabled(wf_launcher_cache_t *c, bool enabled);
void wf_lc_invalidate(wf_launcher_cache_t *c, const char *reason);
void wf_lc_free(wf_launcher_cache_t *c, wf_lc_free_fn free_fn, void *ctx);

bool wf_lc_calc_bytes(int32_t w, int32_t h, int32_t stride_px, size_t *out_bytes);
bool wf_lc_prepare_buf(wf_launcher_cache_t *c, const wf_lc_spec_t *spec,
                       wf_lc_alloc_fn alloc_fn, wf_lc_free_fn free_fn, void *ctx);
bool wf_lc_publish(wf_launcher_cache_t *c, const wf_lc_spec_t *spec, uint32_t build_us);

bool wf_lc_validate_for_draw(wf_launcher_cache_t *c, const wf_lc_spec_t *expected,
                             bool route_ok, bool layout_ok);

/* Computes exact clipped copy window handling negative top overscroll and past-bottom overscroll.
 * Returns true if any rows/cols overlap the surface; dst rect outside blit is filled with bg. */
bool wf_lc_compute_blit_window(int32_t surf_w, int32_t surf_h,
                               int32_t scroll_y,
                               int32_t clip_x1, int32_t clip_y1,
                               int32_t clip_x2, int32_t clip_y2,
                               wf_lc_blit_t *out);

/* Blits clipped rows from surface into destination RGB565 buffer (half-open/LVGL inclusive x2,y2). */
bool wf_lc_blit_rgb565(const wf_launcher_cache_t *c,
                       int32_t scroll_y,
                       int32_t dst_x1, int32_t dst_y1, int32_t dst_x2, int32_t dst_y2,
                       int32_t clip_x1, int32_t clip_y1, int32_t clip_x2, int32_t clip_y2,
                       uint16_t *dst_buf, int32_t dst_stride_px,
                       uint16_t bg_px);

/* Draws crisp 4px live scrollbar overlay directly into a horizontal band buffer (byte-swapped RGB565). */
void wf_lc_draw_scrollbar(uint16_t *band_buf, int32_t band_w, int32_t band_y, int32_t band_h,
                          int32_t view_h, int32_t max_scroll_y, int32_t scroll_y,
                          uint16_t track_px_swapped, uint16_t thumb_px_swapped);

#ifdef __cplusplus
}
#endif

#endif /* WF_LAUNCHER_CACHE_H */
