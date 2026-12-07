#ifndef APP_CLOCK_H
#define APP_CLOCK_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void app_clock_init(void);
void app_clock_reschedule_alarm(void);
void app_clock_dismiss_alarm(void);
bool app_clock_is_alarm_ringing(void);

// Timer API
void app_clock_timer_get(bool *running, uint32_t *rem_sec, uint32_t *total_sec);
void app_clock_timer_add_sec(int32_t delta_sec);
void app_clock_timer_start_pause(void);
void app_clock_timer_reset(void);
bool app_clock_timer_is_done(void);

// Stopwatch API
void app_clock_sw_get(bool *running, uint64_t *elapsed_ms, uint64_t *lap1_ms, uint64_t *lap2_ms);
void app_clock_sw_start_pause(void);
void app_clock_sw_lap_reset(void);

#ifdef __cplusplus
}
#endif

#endif // APP_CLOCK_H
