#include "wf_blend.h"

uint16_t wf_blend_rgb565(uint16_t dst_px, uint16_t fg_px, uint8_t alpha, wf_px_fmt_t fmt) {
    if (alpha == 0) return dst_px;
    if (alpha == 255) return fg_px;

    uint16_t bg = (fmt == WF_PX_RGB565_BE_SWAP) ? wf_bswap16(dst_px) : dst_px;
    uint16_t fg = (fmt == WF_PX_RGB565_BE_SWAP) ? wf_bswap16(fg_px) : fg_px;

    uint32_t a = alpha;
    uint32_t inv = 255U - a;

    uint32_t fg_r = (fg >> 11) & 0x1FU;
    uint32_t fg_g = (fg >> 5)  & 0x3FU;
    uint32_t fg_b = fg         & 0x1FU;

    uint32_t bg_r = (bg >> 11) & 0x1FU;
    uint32_t bg_g = (bg >> 5)  & 0x3FU;
    uint32_t bg_b = bg         & 0x1FU;

    uint32_t out_r = (fg_r * a + bg_r * inv + 127U) / 255U;
    uint32_t out_g = (fg_g * a + bg_g * inv + 127U) / 255U;
    uint32_t out_b = (fg_b * a + bg_b * inv + 127U) / 255U;

    uint16_t out = (uint16_t)((out_r << 11) | (out_g << 5) | out_b);
    return (fmt == WF_PX_RGB565_BE_SWAP) ? wf_bswap16(out) : out;
}
