#ifndef WF_SURFACE_H
#define WF_SURFACE_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    WF_PX_RGB565_LE = 0,      /* Native little-endian RGB565 */
    WF_PX_RGB565_BE_SWAP = 1  /* Byte-swapped RGB565 (LV_COLOR_16_SWAP=1 / QSPI panel wire order) */
} wf_px_fmt_t;

/* Half-open rectangle [x0, y0) .. [x1, y1) in pixels. Empty if x1 <= x0 or y1 <= y0. */
typedef struct {
    int16_t x0;
    int16_t y0;
    int16_t x1;
    int16_t y1;
} wf_rect_t;

/* Borrowed pixel surface (caller owns pixels). */
typedef struct {
    uint16_t   *pixels;
    int16_t     width;
    int16_t     height;
    int32_t     stride_px; /* Row stride in uint16_t pixels (>= width) */
    wf_px_fmt_t fmt;
    int16_t     band_y0;   /* Screen-space Y origin of row 0 of this surface */
    wf_rect_t   clip;      /* Surface-local half-open clip [0,0,width,height) */
} wf_surface_t;

static inline wf_rect_t wf_rect_from_xywh(int16_t x, int16_t y, int16_t w, int16_t h) {
    wf_rect_t r = { x, y, (int16_t)(x + w), (int16_t)(y + h) };
    return r;
}

static inline bool wf_rect_is_empty(wf_rect_t r) {
    return (r.x1 <= r.x0) || (r.y1 <= r.y0);
}

static inline wf_rect_t wf_rect_intersect(wf_rect_t a, wf_rect_t b) {
    wf_rect_t out = {
        (a.x0 > b.x0) ? a.x0 : b.x0,
        (a.y0 > b.y0) ? a.y0 : b.y0,
        (a.x1 < b.x1) ? a.x1 : b.x1,
        (a.y1 < b.y1) ? a.y1 : b.y1
    };
    return out;
}

static inline wf_rect_t wf_rect_union(wf_rect_t a, wf_rect_t b) {
    if (wf_rect_is_empty(a)) return b;
    if (wf_rect_is_empty(b)) return a;
    wf_rect_t out = {
        (a.x0 < b.x0) ? a.x0 : b.x0,
        (a.y0 < b.y0) ? a.y0 : b.y0,
        (a.x1 > b.x1) ? a.x1 : b.x1,
        (a.y1 > b.y1) ? a.y1 : b.y1
    };
    return out;
}

static inline wf_rect_t wf_rect_from_inclusive(int16_t x1, int16_t y1, int16_t x2, int16_t y2) {
    wf_rect_t r = { x1, y1, (int16_t)(x2 + 1), (int16_t)(y2 + 1) };
    return r;
}

static inline bool wf_rect_to_inclusive(wf_rect_t r, int16_t *x1, int16_t *y1, int16_t *x2, int16_t *y2) {
    if (wf_rect_is_empty(r)) return false;
    if (x1) *x1 = r.x0;
    if (y1) *y1 = r.y0;
    if (x2) *x2 = (int16_t)(r.x1 - 1);
    if (y2) *y2 = (int16_t)(r.y1 - 1);
    return true;
}

bool wf_surface_init(wf_surface_t *s, uint16_t *pixels, size_t cap_bytes,
                     int16_t width, int16_t height, int32_t stride_px,
                     wf_px_fmt_t fmt, int16_t band_y0);

bool wf_surface_set_clip(wf_surface_t *s, wf_rect_t clip_local);

#ifdef __cplusplus
}
#endif

#endif /* WF_SURFACE_H */
