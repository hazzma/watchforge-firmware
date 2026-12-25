#ifndef UI_CALL_H
#define UI_CALL_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Show or update the incoming call overlay on lv_layer_top(). Must be called inside lvgl_task. */
void ui_call_show(const char *app_source, const char *caller_name);

/** Dismiss the incoming call overlay immediately and clean up timers/keep-awake. Must be called inside lvgl_task. */
void ui_call_hide(void);

/** Returns true if the incoming call overlay is currently visible. */
bool ui_call_is_active(void);

#ifdef __cplusplus
}
#endif

#endif // UI_CALL_H
