#include "wf_surface.h"

bool wf_surface_init(wf_surface_t *s, uint16_t *pixels, size_t cap_bytes,
                     int16_t width, int16_t height, int32_t stride_px,
                     wf_px_fmt_t fmt, int16_t band_y0) {
    if (!s || !pixels || width <= 0 || height <= 0 || stride_px < width) {
        return false;
    }
    size_t row_bytes = (size_t)stride_px * sizeof(uint16_t);
    if (row_bytes / sizeof(uint16_t) != (size_t)stride_px) return false;
    if ((size_t)height > (SIZE_MAX / row_bytes)) return false;
    size_t needed = (size_t)height * row_bytes;
    if (cap_bytes < needed) return false;

    s->pixels = pixels;
    s->width = width;
    s->height = height;
    s->stride_px = stride_px;
    s->fmt = fmt;
    s->band_y0 = band_y0;
    s->clip.x0 = 0;
    s->clip.y0 = 0;
    s->clip.x1 = width;
    s->clip.y1 = height;
    return true;
}

bool wf_surface_set_clip(wf_surface_t *s, wf_rect_t clip_local) {
    if (!s) return false;
    wf_rect_t bounds = { 0, 0, s->width, s->height };
    s->clip = wf_rect_intersect(bounds, clip_local);
    return !wf_rect_is_empty(s->clip);
}
