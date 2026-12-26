#ifndef WF_FONT_H
#define WF_FONT_H

#include "wf_surface.h"
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define WF_FONT_GLYPH_COUNT 11 /* '0'..'9' (0..9) + '%' (10) */

typedef struct {
    uint16_t adv_w;   /* Pixel advance width */
    uint8_t  box_w;   /* Glyph bitmap width */
    uint8_t  box_h;   /* Glyph bitmap height */
    int8_t   ofs_x;
    int8_t   ofs_y;   /* Offset from baseline (upwards positive) */
    uint8_t  bpp;     /* 1, 4, or 8 */
    const uint8_t *bitmap;
} wf_glyph_t;

typedef struct {
    int16_t    line_height;
    int16_t    base_line;
    wf_glyph_t glyphs[WF_FONT_GLYPH_COUNT];
    bool       ready;
} wf_font_t;

void wf_font_init_builtin(wf_font_t *f);
int  wf_font_glyph_index(char ch);
int16_t wf_font_measure_text(const wf_font_t *f, const char *txt);
void wf_font_draw_text(wf_surface_t *s, const wf_font_t *f, int16_t x, int16_t y,
                       int16_t box_w, uint8_t align_right, const char *txt,
                       uint16_t color, uint8_t alpha);

#ifdef __cplusplus
}
#endif

#endif /* WF_FONT_H */
