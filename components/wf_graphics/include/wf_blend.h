#ifndef WF_BLEND_H
#define WF_BLEND_H

#include "wf_surface.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

static inline uint16_t wf_bswap16(uint16_t v) {
    return (uint16_t)((v >> 8) | (v << 8));
}

static inline uint16_t wf_rgb888_to_565(uint32_t hex24, wf_px_fmt_t fmt) {
    uint16_t r = (uint16_t)((hex24 >> 16) & 0xFFU);
    uint16_t g = (uint16_t)((hex24 >> 8) & 0xFFU);
    uint16_t b = (uint16_t)(hex24 & 0xFFU);
    uint16_t c = (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
    return (fmt == WF_PX_RGB565_BE_SWAP) ? wf_bswap16(c) : c;
}

uint16_t wf_blend_rgb565(uint16_t dst_px, uint16_t fg_px, uint8_t alpha, wf_px_fmt_t fmt);

#ifdef __cplusplus
}
#endif

#endif /* WF_BLEND_H */
