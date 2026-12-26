#include "wf_gfx_adapter.h"
#include "ui/ui_helpers.h"
#include "lvgl.h"
#include <string.h>

void wf_adapter_init_font_inter_med_28(wf_font_t *out_font) {
    if (!out_font) return;
    memset(out_font, 0, sizeof(*out_font));

    const lv_font_t *lvf = &ui_font_inter_med_28;
    out_font->line_height = (int16_t)lvf->line_height;
    out_font->base_line = (int16_t)lvf->base_line;

    static const char chars[WF_FONT_GLYPH_COUNT] = {
        '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '%'
    };
    bool all_ok = true;
    for (int i = 0; i < WF_FONT_GLYPH_COUNT; i++) {
        lv_font_glyph_dsc_t gdsc;
        memset(&gdsc, 0, sizeof(gdsc));
        if (!lv_font_get_glyph_dsc(lvf, &gdsc, (uint32_t)chars[i], 0)) {
            all_ok = false;
            break;
        }
        const uint8_t *bmp = lv_font_get_glyph_bitmap(lvf, (uint32_t)chars[i]);
        if (!bmp && gdsc.box_w > 0 && gdsc.box_h > 0) {
            all_ok = false;
            break;
        }
        out_font->glyphs[i].adv_w = gdsc.adv_w;
        out_font->glyphs[i].box_w = (uint8_t)gdsc.box_w;
        out_font->glyphs[i].box_h = (uint8_t)gdsc.box_h;
        out_font->glyphs[i].ofs_x = (int8_t)gdsc.ofs_x;
        out_font->glyphs[i].ofs_y = (int8_t)gdsc.ofs_y;
        out_font->glyphs[i].bpp = (uint8_t)gdsc.bpp;
        out_font->glyphs[i].bitmap = bmp;
    }

    if (!all_ok) {
        wf_font_init_builtin(out_font);
        return;
    }
    out_font->ready = true;
}
