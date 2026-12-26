#ifndef WF_SLIDE_H
#define WF_SLIDE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { WF_W = 410, WF_H = 502 };
/* Direction of content motion. LEFT reveals the tile to the right. */
typedef enum { WF_LEFT, WF_RIGHT, WF_UP, WF_DOWN } wf_motion;

/* src and next each point to WF_W * WF_H packed 16-bit pixels in the
 * same byte order as the display. dst is a separate, tightly packed
 * full-width band, starting at its own offset zero. All sizes in pixels.
 * progress is displacement in pixels, from 0 to WF_W or WF_H inclusive.
 * Caller owns storage, synchronization, decoration and I/O. */
bool wf_slide_band(uint16_t *dst, size_t capacity_px,
                   const uint16_t *src, const uint16_t *next,
                   wf_motion motion, unsigned progress,
                   unsigned first_y, unsigned rows);
#endif
