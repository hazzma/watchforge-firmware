#ifndef UI_APPS_H
#define UI_APPS_H

#include "lvgl.h"
#include <stdbool.h>

void ui_apps_open(const char *app_id);
bool ui_apps_is_open(void);
void ui_apps_go_back(void);
void ui_apps_close_to_home(void);
void ui_apps_refresh_music(void);

#endif // UI_APPS_H
