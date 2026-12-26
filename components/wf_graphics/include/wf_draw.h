#ifndef WF_DRAW_H
#define WF_DRAW_H

#include "wf_surface.h"
#include "wf_blend.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void wf_draw_pixel(wf_surface_t *s, int16_t x, int16_t y, uint16_t color, uint8_t alpha);
void wf_draw_hline(wf_surface_t *s, int16_t x0, int16_t x1, int16_t y, uint16_t color, uint8_t alpha);
void wf_draw_vline(wf_surface_t *s, int16_t x, int16_t y0, int16_t y1, uint16_t color, uint8_t alpha);
void wf_draw_fill_rect(wf_surface_t *s, wf_rect_t r, uint16_t color, uint8_t alpha);
void wf_draw_fill_round_rect(wf_surface_t *s, wf_rect_t r, int16_t radius, uint16_t color, uint8_t alpha);
void wf_draw_line(wf_surface_t *s, int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color, uint8_t alpha);
void wf_draw_fill_circle(wf_surface_t *s, int16_t cx, int16_t cy, int16_t radius, uint16_t color, uint8_t alpha);
void wf_draw_glyph_mask(wf_surface_t *s, int16_t x, int16_t y, int16_t w, int16_t h,
                        int32_t stride_px, uint8_t bpp, const uint8_t *bitmap,
                        uint16_t color, uint8_t alpha);

#ifdef __cplusplus
}
#endif

#endif /* WF_DRAW_H */
