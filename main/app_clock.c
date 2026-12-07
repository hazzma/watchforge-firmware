#include "app_clock.h"
#include "data_model.h"
#include "pwr_manager.h"
#include "diag_cli.h"
#include "ui_apps.h"
#include "esp_timer.h"
#include "driver/gpio.h"
#include <sys/time.h>
#include <time.h>

#define VIBRATOR_PIN GPIO_NUM_41

static esp_timer_handle_t s_alarm_timer = NULL;
static esp_timer_handle_t s_timer_done_timer = NULL;
static volatile bool s_alarm_ringing = false;

// Countdown Timer state
static bool s_tmr_running = false;
static bool s_tmr_done = false;
static uint32_t s_tmr_total_sec = 300; // default 5 min
static int64_t s_tmr_end_us = 0;
static uint32_t s_tmr_paused_rem_sec = 300;

// Stopwatch state
static bool s_sw_running = false;
static int64_t s_sw_start_us = 0;
static uint64_t s_sw_accum_ms = 0;
static uint64_t s_sw_lap1_ms = 0;
static uint64_t s_sw_lap2_ms = 0;

static void alarm_fire_cb(void *arg) {
    (void)arg;
    s_alarm_ringing = true;
    pwr_lock_acquire(PWR_LOCK_ALARM);
    pwr_state_request_on("alarm");
    if (dm_get_vib_en()) {
        gpio_set_level(VIBRATOR_PIN, 1);
    }
    diag_ram_log("ALARM FIRED");
    app_clock_reschedule_alarm();
}

static void timer_done_cb(void *arg) {
    (void)arg;
    s_tmr_running = false;
    s_tmr_done = true;
    s_tmr_paused_rem_sec = 0;
    pwr_lock_acquire(PWR_LOCK_ALARM);
    pwr_state_request_on("timer");
    if (dm_get_vib_en()) {
        gpio_set_level(VIBRATOR_PIN, 1);
    }
    diag_ram_log("TIMER DONE");
}

void app_clock_init(void) {
    if (!s_alarm_timer) {
        const esp_timer_create_args_t a = { .callback = alarm_fire_cb, .name = "clk_alarm" };
        esp_timer_create(&a, &s_alarm_timer);
    }
    if (!s_timer_done_timer) {
        const esp_timer_create_args_t t = { .callback = timer_done_cb, .name = "clk_timer" };
        esp_timer_create(&t, &s_timer_done_timer);
    }
    app_clock_reschedule_alarm();
}

void app_clock_reschedule_alarm(void) {
    if (!s_alarm_timer) return;
    esp_timer_stop(s_alarm_timer);

    struct timeval tv;
    gettimeofday(&tv, NULL);
    if (tv.tv_sec < 1700000000LL) return; // RTC not synced yet

    struct tm now_tm;
    gmtime_r(&tv.tv_sec, &now_tm);
    int32_t now_sec_day = now_tm.tm_hour * 3600 + now_tm.tm_min * 60 + now_tm.tm_sec;
    int32_t best_delta = INT32_MAX;

    for (uint8_t i = 0; i < dm_alarm_count(); i++) {
        dm_alarm_t al;
        if (!dm_alarm_get(i, &al) || !al.enabled) continue;
        int32_t target_sec_day = al.hour * 3600 + al.min * 60;
        int32_t delta = target_sec_day - now_sec_day;
        if (delta <= 0) delta += 86400;
        if (delta < best_delta) best_delta = delta;
    }

    if (best_delta < INT32_MAX) {
        esp_timer_start_once(s_alarm_timer, (uint64_t)best_delta * 1000000ULL);
    }
}

void app_clock_dismiss_alarm(void) {
    s_alarm_ringing = false;
    s_tmr_done = false;
    gpio_set_level(VIBRATOR_PIN, 0);
    pwr_lock_release(PWR_LOCK_ALARM);
}

bool app_clock_is_alarm_ringing(void) {
    return s_alarm_ringing;
}

void app_clock_timer_get(bool *running, uint32_t *rem_sec, uint32_t *total_sec) {
    uint32_t rem = s_tmr_paused_rem_sec;
    if (s_tmr_running) {
        int64_t diff_us = s_tmr_end_us - esp_timer_get_time();
        rem = (diff_us > 0) ? (uint32_t)((diff_us + 999999LL) / 1000000LL) : 0;
    }
    if (running) *running = s_tmr_running;
    if (rem_sec) *rem_sec = rem;
    if (total_sec) *total_sec = s_tmr_total_sec;
}

void app_clock_timer_add_sec(int32_t delta_sec) {
    if (s_tmr_running) return;
    int32_t next = (int32_t)s_tmr_total_sec + delta_sec;
    if (next < 10) next = 10;
    if (next > 5940) next = 5940;
    s_tmr_total_sec = (uint32_t)next;
    s_tmr_paused_rem_sec = s_tmr_total_sec;
    s_tmr_done = false;
}

void app_clock_timer_start_pause(void) {
    if (s_tmr_running) {
        int64_t diff_us = s_tmr_end_us - esp_timer_get_time();
        s_tmr_paused_rem_sec = (diff_us > 0) ? (uint32_t)(diff_us / 1000000LL) : 0;
        s_tmr_running = false;
        if (s_timer_done_timer) esp_timer_stop(s_timer_done_timer);
    } else {
        if (s_tmr_paused_rem_sec == 0) s_tmr_paused_rem_sec = s_tmr_total_sec;
        s_tmr_done = false;
        uint64_t dur_us = (uint64_t)s_tmr_paused_rem_sec * 1000000ULL;
        s_tmr_end_us = esp_timer_get_time() + (int64_t)dur_us;
        s_tmr_running = true;
        if (s_timer_done_timer) {
            esp_timer_stop(s_timer_done_timer);
            esp_timer_start_once(s_timer_done_timer, dur_us);
        }
    }
}

void app_clock_timer_reset(void) {
    s_tmr_running = false;
    s_tmr_done = false;
    s_tmr_paused_rem_sec = s_tmr_total_sec;
    if (s_timer_done_timer) esp_timer_stop(s_timer_done_timer);
    app_clock_dismiss_alarm();
}

bool app_clock_timer_is_done(void) {
    return s_tmr_done;
}

void app_clock_sw_get(bool *running, uint64_t *elapsed_ms, uint64_t *lap1_ms, uint64_t *lap2_ms) {
    uint64_t ms = s_sw_accum_ms;
    if (s_sw_running) {
        ms += (uint64_t)((esp_timer_get_time() - s_sw_start_us) / 1000LL);
    }
    if (running) *running = s_sw_running;
    if (elapsed_ms) *elapsed_ms = ms;
    if (lap1_ms) *lap1_ms = s_sw_lap1_ms;
    if (lap2_ms) *lap2_ms = s_sw_lap2_ms;
}

void app_clock_sw_start_pause(void) {
    if (s_sw_running) {
        s_sw_accum_ms += (uint64_t)((esp_timer_get_time() - s_sw_start_us) / 1000LL);
        s_sw_running = false;
    } else {
        s_sw_start_us = esp_timer_get_time();
        s_sw_running = true;
    }
}

void app_clock_sw_lap_reset(void) {
    if (s_sw_running) {
        uint64_t ms = s_sw_accum_ms + (uint64_t)((esp_timer_get_time() - s_sw_start_us) / 1000LL);
        s_sw_lap2_ms = s_sw_lap1_ms;
        s_sw_lap1_ms = ms;
    } else {
        s_sw_accum_ms = 0;
        s_sw_lap1_ms = 0;
        s_sw_lap2_ms = 0;
    }
}
