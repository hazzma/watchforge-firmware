#ifndef UI_AOD_H
#define UI_AOD_H

#include "lvgl.h"
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    AOD_HIT_NONE = 0,
    AOD_HIT_PREV,
    AOD_HIT_PLAY_PAUSE,
    AOD_HIT_NEXT
} aod_media_action_t;

/** Build the dedicated burn-in-safe AOD screen (called once during UI init). */
void ui_aod_init(void);

/** Switch active LVGL screen to AOD, refresh contents, and reset or advance orbital shift. */
void ui_aod_show(uint8_t hour, uint8_t min, const char *date_str, uint8_t soc_pct, bool reset_shift);

/** Update AOD clock, battery, music mini-bar, and orbital shift while already on AOD screen. */
void ui_aod_update(uint8_t hour, uint8_t min, const char *date_str, uint8_t soc_pct, bool advance_shift);

/** Restore the previous active screen when exiting AOD. */
void ui_aod_hide(void);

/** Hit-test raw CST9217 touch coordinates against the borderless music controls in AOD. */
aod_media_action_t ui_aod_hit_test(uint16_t x, uint16_t y);

#ifdef __cplusplus
}
#endif

#endif // UI_AOD_H
