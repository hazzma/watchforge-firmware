#include "wf_slide.h"
#include <string.h>

bool wf_slide_band(uint16_t *dst, size_t capacity_px,
                   const uint16_t *src, const uint16_t *next,
                   wf_motion motion, unsigned progress,
                   unsigned first_y, unsigned rows)
{
    if (!dst || !src || !next || first_y >= WF_H || !rows ||
        rows > WF_H - first_y || capacity_px < rows * WF_W) return false;
    bool horizontal;
    switch (motion) {
        case WF_LEFT: case WF_RIGHT: horizontal = true; break;
        case WF_UP: case WF_DOWN: horizontal = false; break;
        default: return false;
    }
    const unsigned span = horizontal ? WF_W : WF_H;
    if (progress > span) return false;
    /* Treat the two tiles as one wide or tall surface. */
    const bool reverse = motion == WF_RIGHT || motion == WF_DOWN;
    const uint16_t *a = reverse ? next : src;
    const uint16_t *b = reverse ? src : next;
    const unsigned start = reverse ? span - progress : progress;
    const unsigned split = span - start;

    if (horizontal) {
        for (unsigned row = 0; row < rows; ++row) {
            const size_t off = (first_y + row) * WF_W;
            if (split) memcpy(dst, a + off + start, split * sizeof(*dst));
            if (start) memcpy(dst + split, b + off, start * sizeof(*dst));
            dst += WF_W;
        }
    } else {
        unsigned top = first_y < split ? split - first_y : 0;
        if (top > rows) top = rows;
        const size_t stride = WF_W * sizeof(*dst);
        if (top) memcpy(dst, a + (first_y + start) * WF_W, top * stride);
        if (rows > top)
            memcpy(dst + top * WF_W, b + (first_y + top - split) * WF_W,
                   (rows - top) * stride);
    }
    return true;
}
