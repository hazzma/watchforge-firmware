#ifndef APP_UTIL_H
#define APP_UTIL_H

#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Calculator
void app_calc_press(const char *key);
void app_calc_get_display(char *out, size_t len);
void app_calc_eval_cli(const char *expr, char *out, size_t len);

// Tip / Split Tools
void app_calc_tools_adj(int delta_bill, int delta_tip, int delta_split);
void app_calc_tools_get(int *bill, int *tip_pct, int *split, int *total, int *per_person);

// Flashlight
void app_flashlight_enter(void);
void app_flashlight_toggle_level(void);
void app_flashlight_exit(void);

#ifdef __cplusplus
}
#endif

#endif // APP_UTIL_H
