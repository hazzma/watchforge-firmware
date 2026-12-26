#ifndef WF_GFX_ADAPTER_H
#define WF_GFX_ADAPTER_H

#include "wf_font.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Populate wf_font_t with exact glyph metrics & 4-bpp bitmaps from ui_font_inter_med_28.
 * Call once at init outside the rendering hot path. */
void wf_adapter_init_font_inter_med_28(wf_font_t *out_font);

#ifdef __cplusplus
}
#endif

#endif /* WF_GFX_ADAPTER_H */
