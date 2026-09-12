#ifndef UI_INTEGRATION_H
#define UI_INTEGRATION_H

#include <stdint.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

extern SemaphoreHandle_t lvgl_mutex;

static inline bool ui_lvgl_lock(void) {
    if (!lvgl_mutex) return false;
    return xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE;
}

static inline void ui_lvgl_unlock(void) {
    if (lvgl_mutex) xSemaphoreGive(lvgl_mutex);
}

void ui_integration_init(void);
void ui_update_time(uint8_t hour, uint8_t min, uint8_t sec, const char *date_str);
void ui_update_battery(float voltage, float percentage, bool is_charging);
void ui_update_health(uint32_t steps, uint16_t bpm, uint8_t spo2, uint16_t co2);
void ui_music_tick(void);

void ui_tile_next(void);
void ui_tile_prev(void);
void ui_tile_home(void);

#endif // UI_INTEGRATION_H
