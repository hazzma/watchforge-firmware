#include "diag_cli.h"
#include "pwr_manager.h"
#include "ble_manager.h"
#include "wifi_manager.h"
#include "ui_integration.h"
#include "data_model.h"
#include "app_clock.h"
#include "app_util.h"
#include "app_memo.h"
#include "max30103.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/portmacro.h"
#include "esp_pm.h"
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "esp_system.h"
#include "esp_app_desc.h"
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "driver/usb_serial_jtag.h"
#include "esp_attr.h"
#include "max17048.h"
#include "lsm6dso.h"
#include "touch_cst9217.h"
#include <sys/time.h>
#include <time.h>

#define RAM_LOG_SIZE 8192
#define CLI_LINE_MAX 128

static char s_ram_log[RAM_LOG_SIZE];
static size_t s_ram_log_head = 0;
static size_t s_ram_log_len = 0;
static portMUX_TYPE s_ram_log_mux = portMUX_INITIALIZER_UNLOCKED;

static volatile bool s_usb_forced_off = false;
static int64_t s_last_cli_rx_us = 0;
static portMUX_TYPE s_cli_rx_mux = portMUX_INITIALIZER_UNLOCKED;
#define CLI_HOST_IDLE_TIMEOUT_US (60000000LL)
#define USB_BOOT_GRACE_US        (15000000LL)
static TaskHandle_t s_cli_task_handle = NULL;
static SemaphoreHandle_t s_cli_wake_sem = NULL;
static volatile bool s_cli_paused = false;

#define RTC_TRACE_MAGIC 0x57465254UL
#define RTC_TRACE_CAP   32
typedef struct {
    uint8_t stage;
    uint32_t uptime_ms;
} rtc_trace_entry_t;

typedef struct {
    uint32_t magic;
    uint32_t head;
    uint32_t count;
    rtc_trace_entry_t entries[RTC_TRACE_CAP];
} rtc_trace_buf_t;

RTC_NOINIT_ATTR static rtc_trace_buf_t s_rtc_trace;
static portMUX_TYPE s_trace_mux = portMUX_INITIALIZER_UNLOCKED;

void diag_rtc_trace(uint8_t stage) {
    uint32_t now = (uint32_t)(esp_timer_get_time() / 1000ULL);
    portENTER_CRITICAL(&s_trace_mux);
    if (s_rtc_trace.magic != RTC_TRACE_MAGIC || s_rtc_trace.count > RTC_TRACE_CAP) {
        s_rtc_trace.magic = RTC_TRACE_MAGIC;
        s_rtc_trace.head = 0;
        s_rtc_trace.count = 0;
    }
    uint32_t idx = s_rtc_trace.head % RTC_TRACE_CAP;
    s_rtc_trace.entries[idx].stage = stage;
    s_rtc_trace.entries[idx].uptime_ms = now;
    s_rtc_trace.head = (idx + 1) % RTC_TRACE_CAP;
    if (s_rtc_trace.count < RTC_TRACE_CAP) {
        s_rtc_trace.count++;
    }
    portEXIT_CRITICAL(&s_trace_mux);
}

void diag_rtc_trace_dump(void) {
    portENTER_CRITICAL(&s_trace_mux);
    rtc_trace_buf_t snapshot = s_rtc_trace;
    portEXIT_CRITICAL(&s_trace_mux);
    printf("=== RTC SLEEP BREADCRUMB TRACE ===\n");
    if (snapshot.magic != RTC_TRACE_MAGIC || snapshot.count == 0 || snapshot.count > RTC_TRACE_CAP) {
        printf("(empty / uninitialized)\n");
    } else {
        uint32_t cnt = snapshot.count;
        uint32_t start = (snapshot.head + RTC_TRACE_CAP - cnt) % RTC_TRACE_CAP;
        for (uint32_t i = 0; i < cnt; i++) {
            rtc_trace_entry_t *e = &snapshot.entries[(start + i) % RTC_TRACE_CAP];
            printf("  [%2lu] stage=%u @ %lu ms\n", (unsigned long)i, (unsigned)e->stage, (unsigned long)e->uptime_ms);
        }
    }
    printf("==================================\n");
    fflush(stdout);
}

static uint32_t s_wake_counts[16] = {0};
static uint32_t s_wake_total = 0;

void diag_ram_log(const char *fmt, ...) {
    char tmp[192];
    int64_t ms = esp_timer_get_time() / 1000;
    int prefix_len = snprintf(tmp, sizeof(tmp), "[%lld] ", (long long)ms);
    if (prefix_len < 0) prefix_len = 0;

    va_list args;
    va_start(args, fmt);
    int msg_len = vsnprintf(tmp + prefix_len, sizeof(tmp) - (size_t)prefix_len, fmt, args);
    va_end(args);

    size_t total = (size_t)prefix_len + (msg_len > 0 ? (size_t)msg_len : 0);
    if (total >= sizeof(tmp)) total = sizeof(tmp) - 1;
    if (total == 0 || tmp[total - 1] != '\n') {
        if (total < sizeof(tmp) - 1) {
            tmp[total++] = '\n';
        } else {
            tmp[total - 1] = '\n';
        }
    }

    portENTER_CRITICAL(&s_ram_log_mux);
    for (size_t i = 0; i < total; i++) {
        s_ram_log[s_ram_log_head] = tmp[i];
        s_ram_log_head = (s_ram_log_head + 1) % RAM_LOG_SIZE;
        if (s_ram_log_len < RAM_LOG_SIZE) {
            s_ram_log_len++;
        }
    }
    portEXIT_CRITICAL(&s_ram_log_mux);
}

void diag_ram_log_dump(void) {
    char *copy = heap_caps_malloc(RAM_LOG_SIZE + 1, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!copy) {
        copy = malloc(RAM_LOG_SIZE + 1);
    }
    if (!copy) {
        printf("[RAMLOG] OOM dumping log\n");
        return;
    }

    size_t len = 0;
    portENTER_CRITICAL(&s_ram_log_mux);
    len = s_ram_log_len;
    if (len > 0) {
        size_t start = (s_ram_log_head + RAM_LOG_SIZE - len) % RAM_LOG_SIZE;
        for (size_t i = 0; i < len; i++) {
            copy[i] = s_ram_log[(start + i) % RAM_LOG_SIZE];
        }
        s_ram_log_head = 0;
        s_ram_log_len = 0;
    }
    portEXIT_CRITICAL(&s_ram_log_mux);

    copy[len] = '\0';
    printf("=== RAM SLEEP LOG (%u bytes) ===\n", (unsigned)len);
    if (len > 0) {
        fwrite(copy, 1, len, stdout);
    } else {
        printf("(empty)\n");
    }
    printf("================================\n");
    fflush(stdout);
    free(copy);
}

void diag_record_wakeup(esp_sleep_wakeup_cause_t cause) {
    size_t idx = (size_t)cause;
    if (idx < 16) {
        s_wake_counts[idx]++;
    }
    s_wake_total++;
}

void diag_record_wakeup_causes(uint32_t causes_mask) {
    if (causes_mask == 0) {
        s_wake_counts[ESP_SLEEP_WAKEUP_UNDEFINED]++;
        s_wake_total++;
        return;
    }
    for (int i = 0; i < 16; i++) {
        if (causes_mask & (1U << i)) {
            s_wake_counts[i]++;
        }
    }
    s_wake_total++;
}

bool diag_usb_is_forced_off(void) {
    return s_usb_forced_off;
}

void diag_usb_set_forced_off(bool off) {
    s_usb_forced_off = off;
}

bool diag_usb_has_active_host(void) {
    if (!usb_serial_jtag_is_connected()) return false;
    int64_t now = esp_timer_get_time();
    if (now < USB_BOOT_GRACE_US) return true;
    portENTER_CRITICAL(&s_cli_rx_mux);
    int64_t last_rx = s_last_cli_rx_us;
    portEXIT_CRITICAL(&s_cli_rx_mux);
    return (last_rx > 0) && ((now - last_rx) < CLI_HOST_IDLE_TIMEOUT_US);
}

static void cmd_pm(void) {
    printf("=== PM LOCKS & PROFILING ===\n");
#ifdef CONFIG_PM_ENABLE
    esp_pm_dump_locks(stdout);
#else
    printf("CONFIG_PM_ENABLE is disabled\n");
#endif
    pwr_lock_diag_t ld;
    pwr_get_lock_diag(&ld);
    printf("lock_diag: held_mask=0x%02lX err=%lu last_err=%s | acq/rel=[",
           (unsigned long)ld.held_mask, (unsigned long)ld.err_count, esp_err_to_name(ld.last_err));
    for (int i = 0; i < PWR_LOCK_COUNT; i++) {
        printf("%s%lu/%lu", (i > 0) ? "," : "",
               (unsigned long)ld.acq_count[i], (unsigned long)ld.rel_count[i]);
    }
    printf("]\n");
    pwr_ls_summary_t fz, lv;
    pwr_get_ls_summary(&fz, &lv);
    if (fz.valid) {
        double pct = (fz.wall_off_us > 0) ? ((double)fz.slept_us * 100.0 / (double)fz.wall_off_us) : 0.0;
        printf("ls_frozen: wall=%.1fms slept=%.1fms (%.1f%%) exits=%lu max=%.2fms causes=[",
               (double)fz.wall_off_us / 1000.0, (double)fz.slept_us / 1000.0, pct,
               (unsigned long)fz.exit_count, (double)fz.max_sleep_us / 1000.0);
        for (int i = 0; i < 16; i++) {
            if (fz.wake_causes[i] > 0) printf(" c%d=%lu", i, (unsigned long)fz.wake_causes[i]);
        }
        printf(" ]\n");
    } else {
        printf("ls_frozen: (none yet)\n");
    }
    printf("usb_forced_off=%d\n", s_usb_forced_off ? 1 : 0);
    printf("============================\n");
    fflush(stdout);
}

static const char *wake_cause_name(int cause) {
    switch (cause) {
        case ESP_SLEEP_WAKEUP_UNDEFINED: return "UNDEFINED";
        case ESP_SLEEP_WAKEUP_EXT0:      return "EXT0";
        case ESP_SLEEP_WAKEUP_EXT1:      return "EXT1";
        case ESP_SLEEP_WAKEUP_TIMER:     return "TIMER";
        case ESP_SLEEP_WAKEUP_TOUCHPAD:  return "TOUCHPAD";
        case ESP_SLEEP_WAKEUP_ULP:       return "ULP";
        case ESP_SLEEP_WAKEUP_GPIO:      return "GPIO";
        case ESP_SLEEP_WAKEUP_UART:      return "UART";
        case ESP_SLEEP_WAKEUP_WIFI:      return "WIFI";
        case ESP_SLEEP_WAKEUP_COCPU:     return "COCPU";
        case ESP_SLEEP_WAKEUP_BT:        return "BT";
        default:                         return "OTHER";
    }
}

static void cmd_wake(void) {
    double up_min = (double)esp_timer_get_time() / 60000000.0;
    printf("=== WAKEUP CAUSES (uptime: %.2f min, total: %lu) ===\n",
           up_min, (unsigned long)s_wake_total);
    uint32_t causes = esp_sleep_get_wakeup_causes();
    printf("Last esp_sleep_get_wakeup_causes(): 0x%08lX\n", (unsigned long)causes);
    for (int i = 0; i < 16; i++) {
        if (s_wake_counts[i] > 0) {
            double per_min = up_min > 0.01 ? ((double)s_wake_counts[i] / up_min) : 0.0;
            printf("  %-10s : %lu (%.2f / min)\n",
                   wake_cause_name(i), (unsigned long)s_wake_counts[i], per_min);
        }
    }
    printf("==================================================\n");
    fflush(stdout);
}

static void cmd_batt(void) {
    max17048_raw_sample_t raw;
    bool ok_raw = max17048_read_raw(&raw);
    float v_filt = 0.0f, soc_filt = 0.0f;
    bool ok_filt = max17048_read_filtered(&v_filt, &soc_filt);
    max17048_diag_t gd;
    max17048_get_diag(&gd);
    int chrg = gpio_get_level(GPIO_NUM_1);
    int batt_int = gpio_get_level(GPIO_NUM_2);
    int chrg_en = gpio_get_level(GPIO_NUM_42);
    printf("=== BATTERY (MAX17048) ===\n");
    printf("Detected  : %d | Ver=0x%04X(%s) | AlertErr=%s | errs=%lu partial=%lu\n",
           gd.detected ? 1 : 0, gd.ver_raw, esp_err_to_name(gd.ver_err),
           esp_err_to_name(gd.alert_err), (unsigned long)gd.err_count, (unsigned long)gd.partial_err_count);
    printf("Raw Words : VCELL=0x%04X(%s) SOC=0x%04X(%s) CRATE=%d(%s)\n",
           raw.vcell_raw, esp_err_to_name(raw.vcell_err),
           raw.soc_raw, esp_err_to_name(raw.soc_err),
           (int)raw.crate_raw, esp_err_to_name(raw.crate_err));
    printf("I2C OK    : raw=%s filt=%s (min_valid=%d)\n", ok_raw ? "YES" : "NO", ok_filt ? "YES" : "NO", MAX17048_FILTER_MIN_VALID);
    printf("Raw       : %.3f V (%d mV) | SOC=%.2f %% | CRATE=%.2f %%/hr\n",
           raw.voltage_v, (int)(raw.voltage_v * 1000.0f), raw.soc_pct, raw.crate_pct_hr);
    printf("Median-5  : %.3f V (%d mV) | SOC=%.2f %%\n", v_filt, (int)(v_filt * 1000.0f), soc_filt);
    printf("CHRG_STAT (GPIO 1) : %d (%s)\n", chrg, chrg == 0 ? "HW_CHARGING" : "HW_NOT_CHARGING");
    printf("BATT_INT  (GPIO 2) : %d\n", batt_int);
    printf("CHRG_EN   (GPIO 42): %d\n", chrg_en);
    printf("==========================\n");
    fflush(stdout);
}

static void cmd_sensor_imu(void) {
    lsm6dso_diag_t id;
    lsm6dso_get_diag(&id);
    uint8_t who = 0, c1 = 0, c2 = 0;
    bool info_ok = lsm6dso_get_info(&who, &c1, &c2);
    lsm6dso_data_t d = {0};
    bool read_ok = lsm6dso_read(&d);
    uint16_t steps = 0;
    bool step_ok = lsm6dso_read_steps(&steps);
    printf("=== IMU (LSM6DSO @ 0x%02X) ===\n", lsm6dso_get_address());
    printf("Status   : %s | probe6A=%s probe6B=%s add=%s who=0x%02X(%s) sup=%d cfg=%s\n",
           lsm6dso_status_str(id.status),
           esp_err_to_name(id.probe_6a_err), esp_err_to_name(id.probe_6b_err),
           esp_err_to_name(id.add_dev_err), id.who_am_i, esp_err_to_name(id.who_am_i_err),
           id.chip_supported ? 1 : 0, esp_err_to_name(id.cfg_err));
    printf("Init RB  : c1=0x%02X(%s) c2=0x%02X(%s) | last_off_c2=0x%02X(valid=%d,%s,gyro_off_ok=%d)\n",
           id.ctrl1_rb, esp_err_to_name(id.ctrl1_err),
           id.ctrl2_rb, esp_err_to_name(id.ctrl2_err),
           id.last_off_ctrl2_g, id.last_off_ctrl2_valid ? 1 : 0,
           esp_err_to_name(id.last_off_ctrl2_err), id.gyro_off_verified ? 1 : 0);
    printf("Detected : %s | InfoOK=%d | WHO_AM_I=0x%02X | CTRL1_XL=0x%02X | CTRL2_G=0x%02X\n",
           lsm6dso_is_detected() ? "YES" : "NO", info_ok ? 1 : 0, who, c1, c2);
    printf("Accel (g): X=%+.3f  Y=%+.3f  Z=%+.3f  (readOK=%d)\n",
           d.accel_x_g, d.accel_y_g, d.accel_z_g, read_ok ? 1 : 0);
    printf("Gyro(dps): X=%+.2f  Y=%+.2f  Z=%+.2f\n",
           d.gyro_x_dps, d.gyro_y_dps, d.gyro_z_dps);
    printf("Temp (C) : %.2f C\n", d.temp_c);
    printf("HW Steps : %u (stepOK=%d)\n", (unsigned)steps, step_ok ? 1 : 0);
    printf("==============================\n");
    fflush(stdout);
}

static void cmd_max30103(void) {
    printf("=== MAX30103 (0x57) ===\n");
    if (!i2c_bus_handle || !i2c_bus_mutex) {
        printf("I2C bus not ready\n");
        fflush(stdout);
        return;
    }
    if (xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(50)) == pdTRUE) {
        esp_err_t p = i2c_master_probe(i2c_bus_handle, 0x57, 25);
        if (p != ESP_OK) {
            printf("Probe 0x57: NOT FOUND (%s)\n", esp_err_to_name(p));
        } else {
            i2c_device_config_t cfg = {
                .dev_addr_length = I2C_ADDR_BIT_LEN_7,
                .device_address = 0x57,
                .scl_speed_hz = I2C_MASTER_FREQ_HZ,
            };
            i2c_master_dev_handle_t dev = NULL;
            if (i2c_master_bus_add_device(i2c_bus_handle, &cfg, &dev) == ESP_OK && dev) {
                uint8_t r_part = 0xFF, part = 0, r_mode = 0x09, mode = 0;
                i2c_master_transmit_receive(dev, &r_part, 1, &part, 1, pdMS_TO_TICKS(20));
                i2c_master_transmit_receive(dev, &r_mode, 1, &mode, 1, pdMS_TO_TICKS(20));
                i2c_master_bus_rm_device(dev);
                printf("Probe 0x57: OK | PART_ID(0xFF)=0x%02X | MODE_CFG(0x09)=0x%02X\n", part, mode);
            }
        }
        xSemaphoreGive(i2c_bus_mutex);
    }
    printf("=======================\n");
    fflush(stdout);
}

static void cmd_heap(void) {
    size_t int_free = heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    size_t int_min  = heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    size_t dma_free = heap_caps_get_free_size(MALLOC_CAP_DMA);
    size_t ps_free  = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
    size_t ps_min   = heap_caps_get_minimum_free_size(MALLOC_CAP_SPIRAM);
    printf("=== HEAP MEMORY ===\n");
    printf("Internal Free : %u bytes (Min: %u bytes)\n", (unsigned)int_free, (unsigned)int_min);
    printf("DMA Free      : %u bytes\n", (unsigned)dma_free);
    printf("PSRAM Free    : %u bytes (Min: %u bytes)\n", (unsigned)ps_free, (unsigned)ps_min);
    printf("===================\n");
    fflush(stdout);
}

#ifdef CONFIG_FREERTOS_USE_TRACE_FACILITY
static const char *task_state_str(eTaskState st) {
    switch (st) {
        case eRunning:   return "RUN";
        case eReady:     return "RDY";
        case eBlocked:   return "BLK";
        case eSuspended: return "SUS";
        case eDeleted:   return "DEL";
        default:         return "?";
    }
}

#endif

static const char *reset_name(esp_reset_reason_t reason) {
    switch (reason) {
        case ESP_RST_POWERON: return "power_on";
        case ESP_RST_EXT: return "external";
        case ESP_RST_SW: return "software";
        case ESP_RST_PANIC: return "panic";
        case ESP_RST_INT_WDT: return "interrupt_watchdog";
        case ESP_RST_TASK_WDT: return "task_watchdog";
        case ESP_RST_WDT: return "other_watchdog";
        case ESP_RST_DEEPSLEEP: return "deep_sleep";
        case ESP_RST_BROWNOUT: return "brownout";
        case ESP_RST_USB: return "usb";
        default: return "other";
    }
}

static void cmd_tasks(void) {
#ifdef CONFIG_FREERTOS_USE_TRACE_FACILITY
    UBaseType_t count = uxTaskGetNumberOfTasks();
    TaskStatus_t *arr = calloc(count + 4, sizeof(TaskStatus_t));
    if (!arr) {
        printf("[TASKS] OOM\n");
        return;
    }
    UBaseType_t got = uxTaskGetSystemState(arr, count + 4, NULL);
    printf("=== FREERTOS TASKS (%u) ===\n", (unsigned)got);
    printf("%-16s %-4s %-4s %-10s\n", "Name", "St", "Prio", "StackHWM(B)");
    for (UBaseType_t i = 0; i < got; i++) {
        printf("%-16s %-4s %-4u %-10lu\n",
               arr[i].pcTaskName,
               task_state_str(arr[i].eCurrentState),
               (unsigned)arr[i].uxCurrentPriority,
               (unsigned long)(arr[i].usStackHighWaterMark * sizeof(StackType_t)));
    }
    printf("===========================\n");
    fflush(stdout);
    free(arr);
#else
    printf("CONFIG_FREERTOS_USE_TRACE_FACILITY is disabled\n");
#endif
}

static esp_timer_handle_t s_sleep_test_timer = NULL;
static void sleep_test_wake_cb(void *arg) {
    (void)arg;
    pwr_state_request_on("sleep_test");
}

static void process_command(char *line) {
    // Trim leading/trailing whitespace
    while (*line == ' ' || *line == '\t' || *line == '\r' || *line == '\n') line++;
    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == ' ' || line[len - 1] == '\t' || line[len - 1] == '\r' || line[len - 1] == '\n')) {
        line[--len] = '\0';
    }
    if (len == 0) return;

    if (strcmp(line, "pm") == 0) {
        cmd_pm();
    } else if (strcmp(line, "wake") == 0) {
        cmd_wake();
    } else if (strcmp(line, "batt") == 0) {
        cmd_batt();
    } else if (strcmp(line, "heap") == 0) {
        cmd_heap();
    } else if (strcmp(line, "heapinfo") == 0) {
        heap_caps_print_heap_info(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
        heap_caps_print_heap_info(MALLOC_CAP_DMA);
        fflush(stdout);
    } else if (strcmp(line, "tasks") == 0) {
        cmd_tasks();
    } else if (strcmp(line, "usb on") == 0) {
        s_usb_forced_off = false;
        pwr_update_usb_lock(usb_serial_jtag_is_connected(), false);
        printf("[CLI] USB sleep-lock mode: ON (normal USB keep-awake)\n");
        fflush(stdout);
    } else if (strcmp(line, "usb off") == 0) {
        s_usb_forced_off = true;
        pwr_update_usb_lock(usb_serial_jtag_is_connected(), true);
        printf("[CLI] USB sleep-lock mode: OFF (allow light sleep while USB plugged)\n");
        fflush(stdout);
    } else if (strcmp(line, "off") == 0) {
        printf("[CLI] Requesting screen OFF...\n");
        fflush(stdout);
        pwr_state_request_off("cli");
    } else if (strcmp(line, "on") == 0) {
        pwr_state_request_on("cli");
    } else if (strcmp(line, "ls on") == 0) {
        dm_set_dev_mode_en(false);
        pwr_set_light_sleep_allowed(true);
        printf("[CLI] Light sleep ALLOWED (dev lock released)\n");
        fflush(stdout);
    } else if (strcmp(line, "ls off") == 0) {
        dm_set_dev_mode_en(true);
        pwr_set_light_sleep_allowed(false);
        printf("[CLI] Light sleep DISABLED (pwr_dev_no_ls lock held)\n");
        fflush(stdout);
    } else if (strcmp(line, "ls status") == 0) {
        printf("[LS] allowed=%d usb_connected=%d host_active=%d pwr_usb=%d usb_forced_off=%d state=%s\n",
               pwr_is_light_sleep_allowed() ? 1 : 0,
               usb_serial_jtag_is_connected() ? 1 : 0,
               diag_usb_has_active_host() ? 1 : 0,
               pwr_lock_is_held(PWR_LOCK_USB) ? 1 : 0,
               s_usb_forced_off ? 1 : 0,
               pwr_state_str(pwr_state_get()));
        cmd_pm();
    } else if (strcmp(line, "crash") == 0) {
        const esp_app_desc_t *app = esp_app_get_description();
        esp_reset_reason_t why = esp_reset_reason();
        printf("[CRASH] M3.7.4-rc1 app=%s elf=", app->version);
        for (int i=0; i<8; i++) printf("%02x", (unsigned)app->app_elf_sha256[i]);
        printf(" reset=%s(%d) power=%s\n", reset_name(why), (int)why, pwr_state_str(pwr_state_get()));
        ui_print_crash_status();
        diag_rtc_trace_dump();
        fflush(stdout);
    } else if (strcmp(line, "rtctrace") == 0) {
        diag_rtc_trace_dump();
    } else if (strcmp(line, "sensor") == 0 || strcmp(line, "imu") == 0) {
        cmd_sensor_imu();
    } else if (strcmp(line, "max30103") == 0) {
        cmd_max30103();
    } else if (strcmp(line, "touch") == 0) {
        uint16_t tx = 0, ty = 0;
        bool pressed = touch_read(&tx, &ty);
        printf("[TOUCH] pressed=%d x=%u y=%u TOUCH_INT(GPIO4)=%d\n",
               pressed ? 1 : 0, (unsigned)tx, (unsigned)ty, gpio_get_level(GPIO_NUM_4));
        fflush(stdout);
    } else if (strcmp(line, "btn") == 0) {
        printf("[BTN] BTN_5(GPIO5)=%d BTN_7(GPIO7)=%d BTN_16(GPIO16)=%d (0=pressed, 1=released)\n",
               gpio_get_level(GPIO_NUM_5), gpio_get_level(GPIO_NUM_7), gpio_get_level(GPIO_NUM_16));
        fflush(stdout);
    } else if (strcmp(line, "vib") == 0) {
        printf("[VIB] Pulsing GPIO 41 for 150ms...\n");
        fflush(stdout);
        gpio_set_level(GPIO_NUM_41, 1);
        vTaskDelay(pdMS_TO_TICKS(150));
        gpio_set_level(GPIO_NUM_41, 0);
    } else if (strcmp(line, "time") == 0) {
        struct timeval tv;
        gettimeofday(&tv, NULL);
        struct tm ti;
        gmtime_r(&tv.tv_sec, &ti);
        printf("[TIME] epoch=%lld (%04d-%02d-%02d %02d:%02d:%02d) synced=%s\n",
               (long long)tv.tv_sec,
               ti.tm_year + 1900, ti.tm_mon + 1, ti.tm_mday,
               ti.tm_hour, ti.tm_min, ti.tm_sec,
               (tv.tv_sec > 1700000000LL) ? "YES/FALLBACK" : "NO");
        fflush(stdout);
    } else if (strcmp(line, "ble test") == 0) {
        uint16_t steps = 0;
        lsm6dso_read_steps(&steps);
        float v = 0, soc = 0;
        max17048_read(&v, &soc);
        esp_err_t r = ble_manager_send_telemetry(0, 0, steps, soc);
        printf("[BLE] send_telemetry(steps=%u, soc=%.1f%%) -> %s\n",
               (unsigned)steps, soc, esp_err_to_name(r));
        fflush(stdout);
    } else if (strcmp(line, "ble") == 0) {
        ble_diag_t bd;
        ble_manager_get_diag(&bd);
        printf("[BLE] en=%d connected=%d adv=%d(%s) itvl=%.2fms lat=%u timeout=%ums conn=%lu disc=%lu upd_fail=%lu last_upd=%d\n",
               bd.enabled ? 1 : 0, bd.connected ? 1 : 0,
               bd.advertising ? 1 : 0, bd.fast_adv ? "fast" : "slow",
               bd.itvl_units * 1.25f, bd.latency, bd.sup_timeout_10ms * 10,
               (unsigned long)bd.conn_count, (unsigned long)bd.disc_count,
               (unsigned long)bd.upd_fail_count, bd.last_upd_status);
        fflush(stdout);
    } else if (strncmp(line, "timeout ", 8) == 0) {
        int sec = atoi(line + 8);
        pwr_set_screen_timeout_sec((uint16_t)sec);
        printf("[CLI] Screen timeout=%us\n", (unsigned)pwr_get_screen_timeout_sec());
        fflush(stdout);
    } else if (strcmp(line, "auto200") == 0) {
        size_t int_start = heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
        size_t ps_start  = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
        uint32_t lat_sum = 0, lat_min = UINT32_MAX, lat_max = 0;
        printf("[AUTO200] Starting 200 ON/OFF cycles (int_free=%u, ps_free=%u)...\n",
               (unsigned)int_start, (unsigned)ps_start);
        fflush(stdout);
        for (int i = 0; i < 200; i++) {
            pwr_state_request_off("auto200");
            for (int w = 0; w < 50 && pwr_state_get() != PWR_STATE_OFF; w++) vTaskDelay(pdMS_TO_TICKS(10));
            vTaskDelay(pdMS_TO_TICKS(20));
            pwr_state_request_on("auto200");
            for (int w = 0; w < 60 && pwr_state_get() != PWR_STATE_ACTIVE; w++) vTaskDelay(pdMS_TO_TICKS(10));
            uint32_t lat = pwr_get_last_wake_latency_us();
            lat_sum += lat;
            if (lat < lat_min) lat_min = lat;
            if (lat > lat_max) lat_max = lat;
            if ((i + 1) % 50 == 0) {
                printf("[AUTO200] %d/200 | int_free=%u | lat_avg=%.1fms\n",
                       i + 1,
                       (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
                       (double)lat_sum / ((i + 1) * 1000.0));
                fflush(stdout);
            }
        }
        size_t int_end = heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
        size_t ps_end  = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
        printf("[AUTO200] DONE 200/200 | lat_avg=%.1fms min=%.1fms max=%.1fms | int_delta=%d B | ps_delta=%d B\n",
               (double)lat_sum / 200000.0, lat_min / 1000.0, lat_max / 1000.0,
               (int)int_end - (int)int_start, (int)ps_end - (int)ps_start);
        fflush(stdout);
    } else if (strcmp(line, "ls_probe") == 0) {
        printf("[LS_PROBE] Calling esp_light_sleep_start() for 2s...\n");
        fflush(stdout);
        vTaskDelay(pdMS_TO_TICKS(50));
        diag_rtc_trace(90);
        esp_sleep_enable_timer_wakeup(2000000ULL);
        esp_err_t err = esp_light_sleep_start();
        diag_rtc_trace(91);
        vTaskDelay(pdMS_TO_TICKS(100));
        printf("[LS_PROBE] Returned err=%s (0x%x), causes=0x%08lX\n",
               esp_err_to_name(err), err, (unsigned long)esp_sleep_get_wakeup_causes());
        fflush(stdout);
    } else if (strncmp(line, "sleep_test ", 11) == 0) {
        int sec = atoi(line + 11);
        if (sec < 2) sec = 2;
        if (sec > 3600) sec = 3600;
        if (!s_sleep_test_timer) {
            const esp_timer_create_args_t st_args = { .callback = sleep_test_wake_cb, .name = "sleep_test" };
            esp_timer_create(&st_args, &s_sleep_test_timer);
        }
        esp_timer_stop(s_sleep_test_timer);
        esp_timer_start_once(s_sleep_test_timer, (uint64_t)sec * 1000000ULL);
        pwr_set_light_sleep_allowed(true);
        s_usb_forced_off = true;
        pwr_update_usb_lock(usb_serial_jtag_is_connected(), true);
        printf("[CLI] Entering light sleep test for %d s (ls on + usb off + off)...\n", sec);
        fflush(stdout);
        vTaskDelay(pdMS_TO_TICKS(50));
        pwr_state_request_off("sleep_test");
    } else if (strcmp(line, "data") == 0) {
        dm_dump_cli();
    } else if (strncmp(line, "calc ", 5) == 0) {
        char out[32];
        app_calc_eval_cli(line + 5, out, sizeof(out));
        printf("[CALC] %s = %s\n", line + 5, out);
        fflush(stdout);
    } else if (strcmp(line, "alarm list") == 0) {
        dm_alarm_t a;
        for (uint8_t i = 0; i < dm_alarm_count(); i++) {
            if (dm_alarm_get(i, &a)) {
                printf("[ALARM] #%u %02u:%02u en=%d\n", (unsigned)i, (unsigned)a.hour, (unsigned)a.min, a.enabled ? 1 : 0);
            }
        }
        fflush(stdout);
    } else if (strncmp(line, "alarm add ", 10) == 0) {
        int hh = 0, mm = 0;
        if (sscanf(line + 10, "%d %d", &hh, &mm) == 2) {
            dm_alarm_t a = { .hour = (uint8_t)(hh % 24), .min = (uint8_t)(mm % 60), .enabled = true };
            uint8_t slot = 0;
            dm_alarm_t cur;
            for (uint8_t i = 0; i < dm_alarm_count(); i++) {
                if (dm_alarm_get(i, &cur) && !cur.enabled) { slot = i; break; }
            }
            dm_alarm_set(slot, &a);
            app_clock_reschedule_alarm();
            printf("[ALARM] Set #%u to %02u:%02u (enabled)\n", (unsigned)slot, (unsigned)a.hour, (unsigned)a.min);
        } else {
            printf("[ALARM] Usage: alarm add <HH> <MM>\n");
        }
        fflush(stdout);
    } else if (strncmp(line, "alarm toggle ", 13) == 0) {
        uint8_t idx = (uint8_t)atoi(line + 13);
        dm_alarm_toggle(idx);
        app_clock_reschedule_alarm();
        dm_alarm_t a;
        if (dm_alarm_get(idx, &a)) {
            printf("[ALARM] #%u %02u:%02u en=%d\n", (unsigned)idx, (unsigned)a.hour, (unsigned)a.min, a.enabled ? 1 : 0);
        }
        fflush(stdout);
    } else if (strcmp(line, "notif list") == 0) {
        uint8_t cnt = dm_notif_count();
        printf("[NOTIF] count=%u\n", (unsigned)cnt);
        dm_notif_t n;
        for (uint8_t i = 0; i < cnt; i++) {
            if (dm_notif_get(i, &n)) {
                printf("  #%u [%s] (%s) %s: %s\n", (unsigned)i, n.app, n.time_str, n.title, n.body);
            }
        }
        fflush(stdout);
    } else if (strncmp(line, "notif add ", 10) == 0) {
        char app[20] = "TEST";
        char msg[64] = "";
        const char *p = line + 10;
        const char *sp = strchr(p, ' ');
        if (sp) {
            size_t al = (size_t)(sp - p);
            if (al >= sizeof(app)) al = sizeof(app) - 1;
            memcpy(app, p, al);
            app[al] = '\0';
            snprintf(msg, sizeof(msg), "%s", sp + 1);
        } else {
            snprintf(msg, sizeof(msg), "%s", p);
        }
        dm_notif_push(app, app, msg, "12:00");
        printf("[NOTIF] Pushed [%s] %s (count=%u)\n", app, msg, (unsigned)dm_notif_count());
        fflush(stdout);
    } else if (strcmp(line, "notif clear") == 0) {
        dm_notif_clear_all();
        printf("[NOTIF] Cleared all\n");
        fflush(stdout);
    } else if (strcmp(line, "settings") == 0) {
        printf("[SETTINGS] bright=%u%% timeout=%us dnd=%d rtw=%d vib=%d hr_iv=%um ps=%d cap80=%d goal=%lu\n",
               (unsigned)dm_get_brightness_pct(), (unsigned)dm_get_screen_timeout(),
               dm_get_dnd_en() ? 1 : 0, dm_get_raise_to_wake_en() ? 1 : 0,
               dm_get_vib_en() ? 1 : 0, (unsigned)dm_get_hr_interval_min(),
               dm_get_power_save_en() ? 1 : 0, dm_get_charge_limit_80_en() ? 1 : 0,
               (unsigned long)dm_get_steps_goal());
        fflush(stdout);
    } else if (strcmp(line, "hr") == 0 || strcmp(line, "spo2") == 0) {
        bool is_spo2 = (strcmp(line, "spo2") == 0);
        printf("[PPG] Starting %s test (up to 12s, place finger on MAX30103)...\n", is_spo2 ? "SpO2" : "HR");
        fflush(stdout);
        max30103_meas_start(is_spo2);
        uint8_t pct = 0, rem = 0, sp = 0;
        uint16_t bpm = 0;
        max30103_meas_state_t st = MAX30103_MEAS_RUNNING;
        for (int i = 0; i < 130 && st == MAX30103_MEAS_RUNNING; i++) {
            vTaskDelay(pdMS_TO_TICKS(100));
            st = max30103_meas_tick(&pct, &rem, &bpm, &sp);
        }
        max30103_meas_stop();
        if (st == MAX30103_MEAS_DONE) {
            if (is_spo2) dm_set_spo2_pct(sp); else dm_set_hr_bpm(bpm);
        }
        printf("[PPG] Done state=%d (1=run,2=done,3=nofinger,4=nosensor) bpm=%u spo2=%u%% (sensor in SHDN)\n",
               (int)st, (unsigned)bpm, (unsigned)sp);
        fflush(stdout);
    } else if (strncmp(line, "findphone ", 10) == 0) {
        const char *cmd = (line[10] == '1') ? "CMD|FIND_PHONE|1" : "CMD|FIND_PHONE|0";
        esp_err_t r = ble_manager_send_cmd(cmd);
        printf("[BLE] send_cmd('%s') -> %s\n", cmd, esp_err_to_name(r));
        fflush(stdout);
    } else if (strncmp(line, "media ", 6) == 0) {
        const char *arg = line + 6;
        const char *cmd = (strcmp(arg, "next") == 0) ? "MEDIA|NEXT" :
                          (strcmp(arg, "prev") == 0) ? "MEDIA|PREV" : "MEDIA|PLAY_PAUSE";
        esp_err_t r = ble_manager_send_cmd(cmd);
        printf("[BLE] send_cmd('%s') -> %s\n", cmd, esp_err_to_name(r));
        fflush(stdout);
    } else if (strcmp(line, "memo list") == 0) {
        uint8_t cnt = app_memo_count();
        printf("[MEMO] count=%u\n", (unsigned)cnt);
        for (uint8_t i = 0; i < cnt; i++) {
            char t[24]; uint16_t d = 0;
            if (app_memo_get(i, t, sizeof(t), &d)) {
                printf("  #%u %s (%u:%02u)\n", (unsigned)i, t, (unsigned)(d / 60), (unsigned)(d % 60));
            }
        }
        fflush(stdout);
    } else if (strcmp(line, "memo clear") == 0) {
        app_memo_clear_all();
        printf("[MEMO] Cleared\n");
        fflush(stdout);
    } else if (strcmp(line, "bt on") == 0) {
        ble_manager_set_enabled(true);
        dm_set_bt_en(true);
        printf("[BLE] Enabled\n");
        fflush(stdout);
    } else if (strcmp(line, "bt off") == 0) {
        ble_manager_set_enabled(false);
        dm_set_bt_en(false);
        dm_set_ble_connected(false);
        printf("[BLE] Disabled\n");
        fflush(stdout);
    } else if (strcmp(line, "wifi on") == 0) {
        esp_err_t r = wifi_manager_init();
        printf("[WIFI] Init -> %s\n", esp_err_to_name(r));
        fflush(stdout);
    } else if (strcmp(line, "wifi off") == 0) {
        wifi_manager_deinit();
        printf("[WIFI] Deinitialized\n");
        fflush(stdout);
    } else if (strcmp(line, "deepsleep") == 0) {
        printf("[CLI] Entering deep sleep now (wake with BTN_7 GPIO7)...\n");
        fflush(stdout);
        vTaskDelay(pdMS_TO_TICKS(50));
        ui_power_off_now();
    } else if (strcmp(line, "chg") == 0) {
        power_chrg_diag_t cd = {0};
        power_get_chrg_diag(&cd);
        printf("[CHG] CHRG_STAT=%d(hw=%s) CHRG_EN=%d USB=%d cached_chrg=%d est_trend=%+d(valid=%d,%.2f%%/hr)\n",
               cd.chrg_stat, cd.hw_charging ? "CHG" : "OFF", cd.chrg_en, cd.usb_present ? 1 : 0,
               cd.is_charging ? 1 : 0, (int)cd.est_trend, cd.crate_valid ? 1 : 0, cd.crate_pct_hr);
        printf("  raw: valid=%d VCELL=0x%04X(%s,%.3fV) SOC=0x%04X(%s,%.2f%%) CRATE=%d(%s)\n",
               cd.raw_valid ? 1 : 0,
               cd.vcell_raw, esp_err_to_name(cd.vcell_err), cd.vbat_v,
               cd.soc_raw, esp_err_to_name(cd.soc_err), cd.soc_pct,
               (int)cd.crate_raw, esp_err_to_name(cd.crate_err));
        printf("  filt: valid=%d %.3fV %.2f%% age=%lldms seq=%lu errs=%lu partial=%lu\n",
               cd.filtered_valid ? 1 : 0, cd.filtered_v, cd.filtered_soc,
               (long long)cd.sample_age_ms, (unsigned long)cd.model_seq,
               (unsigned long)cd.err_count, (unsigned long)cd.partial_err_count);
        fflush(stdout);
    } else if (strcmp(line, "i2cscan") == 0) {
        extern i2c_master_bus_handle_t i2c_bus_handle;
        extern SemaphoreHandle_t i2c_bus_mutex;
        printf("[I2CSCAN] SDA(48)=%d SCL(47)=%d | Found:",
               gpio_get_level(GPIO_NUM_48), gpio_get_level(GPIO_NUM_47));
        if (i2c_bus_handle) {
            bool locked = (!i2c_bus_mutex || xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(100)) == pdTRUE);
            if (!locked) printf(" bus busy");
            for (uint8_t addr = 0x08; locked && addr <= 0x77; addr++) {
                if (i2c_master_probe(i2c_bus_handle, addr, 20) == ESP_OK) {
                    printf(" 0x%02X", addr);
                }
            }
            if (locked && i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);
        }
        printf("\n");
        fflush(stdout);
    } else if (strcmp(line, "rtw pintest") == 0) {
        int hi = -1, lo = -1;
        bool ok = lsm6dso_test_int_pin(GPIO_NUM_15, &hi, &lo);
        bool wired = (ok && hi == 0 && lo == 1);
        power_set_rtw_pin_verified(wired);
        printf("[RTW PINTEST] ok=%d H_LACTIVE=0 -> GPIO15=%d | H_LACTIVE=1 -> GPIO15=%d | WIRED=%s\n",
               ok ? 1 : 0, hi, lo, wired ? "YES" : "NO");
        fflush(stdout);
    } else if (strncmp(line, "rtw mode ", 9) == 0) {
        if (power_set_rtw_mode_req(line + 9)) {
            power_rtw_diag_t rd = {0};
            power_get_rtw_diag(&rd);
            printf("[RTW] req=%s eff=%s (%s)\n",
                   power_rtw_mode_str(rd.req_mode), power_rtw_mode_str(rd.eff_mode),
                   rd.mode_reason ? rd.mode_reason : "ok");
        } else {
            printf("[RTW] Usage: rtw mode <off|accel|orig|int>\n");
        }
        fflush(stdout);
    } else if (strcmp(line, "rtw") == 0) {
        power_rtw_diag_t rd = {0};
        lsm6dso_rtw_regs_t regs = {0};
        power_get_rtw_diag(&rd);
        bool ok = lsm6dso_get_rtw_regs(&regs);
        lsm6dso_diag_t id;
        lsm6dso_get_diag(&id);
        printf("[RTW] pref=%d req=%s eff=%s(%s) pin_ok=%d err_stop=%d GPIO15=%d imu=%s(0x%02X) gyro_off_ok=%d(c2=0x%02X,%s)\n",
               rd.rtw_enabled ? 1 : 0, power_rtw_mode_str(rd.req_mode),
               power_rtw_mode_str(rd.eff_mode), rd.mode_reason ? rd.mode_reason : "?",
               rd.pin_verified ? 1 : 0, rd.stopped_on_err ? 1 : 0, rd.gpio15_lvl,
               lsm6dso_status_str(id.status), id.addr,
               id.gyro_off_verified ? 1 : 0, id.last_off_ctrl2_g, esp_err_to_name(id.last_off_ctrl2_err));
        printf("  cnt: fires=%lu svc=%lu ok_rd=%lu err_rd=%lu isr=%lu wake=%lu rej=%lu last_rej=%s last_az=%.2fg\n",
               (unsigned long)rd.timer_fires, (unsigned long)rd.svc_calls,
               (unsigned long)rd.valid_reads, (unsigned long)rd.read_errors,
               (unsigned long)rd.isr_count, (unsigned long)rd.wake_count, (unsigned long)rd.reject_count,
               rd.last_reject_reason ? rd.last_reject_reason : "none", rd.last_az_g);
        if (ok) {
            printf("[RTW REGS] (non-destructive,src=%d) TAP0=0x%02X TAP2=0x%02X THS=0x%02X DUR=0x%02X MD1=0x%02X MD2=0x%02X\n",
                   regs.has_latched_src ? 1 : 0,
                   regs.tap_cfg0, regs.tap_cfg2,
                   regs.wake_up_ths, regs.wake_up_dur, regs.md1_cfg, regs.md2_cfg);
        } else {
            printf("[RTW REGS] unavailable/I2C read failed\n");
        }
        fflush(stdout);
    } else if (strcmp(line, "ramlog") == 0) {
        diag_ram_log_dump();
    } else if (strncmp(line, "wftrace ", 8) == 0) {
        if (!ui_wf_trace_request(line + 8)) {
            printf("[WFTRACE] Disabled or invalid arg. Use WF_FRAME_TRACE=1 and: wftrace <idle|sweep|lower|multi|prep30|prep60|mode orig|own|fresh|bands|dump|status>\n");
            fflush(stdout);
        }
    } else if (strcmp(line, "wftrace") == 0) {
        ui_wf_trace_print_status();
    } else if (strncmp(line, "wfswipe ", 8) == 0) {
        if (!ui_wf_swipe_request(line + 8)) {
            printf("[WFSWIPE] Invalid arg or busy. Use: wfswipe <live|cached|status|diag>\n");
            fflush(stdout);
        }
    } else if (strcmp(line, "wfswipe") == 0) {
        ui_wf_swipe_print_status();
    } else if (strncmp(line, "wfrender ", 9) == 0) {
        if (!ui_wf_render_request(line + 9)) {
            printf("[WFRENDER] Invalid arg or busy. Use: wfrender <lvgl|cached|native|hybrid|status|benchmark>\n");
            fflush(stdout);
        }
    } else if (strcmp(line, "wfrender") == 0) {
        ui_wf_render_print_status();
    } else if (strncmp(line, "wfscroll ", 9) == 0) {
        if (!ui_wf_scroll_request(line + 9)) {
            printf("[WFSCROLL] Invalid arg. Use: wfscroll <status|reset|dump|nowarm 0|1>\n");
            fflush(stdout);
        }
    } else if (strcmp(line, "wfscroll") == 0) {
        ui_wf_scroll_print_status();
    } else if (strncmp(line, "wflauncher ", 11) == 0) {
        if (!ui_wf_launcher_request(line + 11)) {
            printf("[WFLAUNCHER] Invalid arg. Use: wflauncher <off|on|direct|sweep|status|rebuild>\n");
            fflush(stdout);
        }
    } else if (strcmp(line, "wflauncher") == 0) {
        ui_wf_launcher_print_status();
    } else if (strncmp(line, "wfwidgets ", 10) == 0) {
        if (!ui_wf_widgets_request(line + 10)) {
            printf("[WFWIDGETS] Invalid arg. Use: wfwidgets <off|direct|status|sweep|rebuild>\n");
            fflush(stdout);
        }
    } else if (strcmp(line, "wfwidgets") == 0) {
        ui_wf_widgets_print_status();
    } else if (strcmp(line, "help") == 0) {
        printf("Commands: ls on|off|status | rtctrace | sensor | imu | rtw | chg | batt | touch | btn | max30103 | hr | spo2 | vib | time | ble [test] | bt on|off | wifi on|off | findphone <0|1> | media <play|next|prev> | memo list|clear | pm | wake | heap | heapinfo | tasks | usb on|off | off | on | timeout <10|15|30|60> | data | calc <expr> | alarm list|add|toggle | notif list|add|clear | settings | auto200 | ls_probe | sleep_test <sec> | ramlog\n");
        fflush(stdout);
    } else {
        printf("[CLI] Unknown command '%s' (type 'help')\n", line);
        fflush(stdout);
    }
}

static void diag_cli_task(void *arg) {
    (void)arg;
    char buf[CLI_LINE_MAX];
    size_t pos = 0;
    printf("[CLI] Diagnostic CLI ready (crash, pm, wake, batt, heap, tasks, usb on|off, ramlog)\n");
    fflush(stdout);

    while (1) {
        if (s_cli_paused && s_cli_wake_sem) {
            xSemaphoreTake(s_cli_wake_sem, portMAX_DELAY);
            continue;
        }
        int c;
        // The USB VFS can report an empty read. Do not leave stdio at EOF
        // across polls or after a host disconnect/reconnect.
        clearerr(stdin);
        while ((c = fgetc(stdin)) != EOF) {
            int64_t rx_now = esp_timer_get_time();
            portENTER_CRITICAL(&s_cli_rx_mux);
            s_last_cli_rx_us = rx_now;
            portEXIT_CRITICAL(&s_cli_rx_mux);
            if (!s_usb_forced_off && !pwr_lock_is_held(PWR_LOCK_USB)) {
                pwr_update_usb_lock(usb_serial_jtag_is_connected(), false);
            }
            if (c == '\n' || c == '\r') {
                if (pos > 0) {
                    buf[pos] = '\0';
                    process_command(buf);
                    pos = 0;
                }
            } else if (pos < sizeof(buf) - 1) {
                buf[pos++] = (char)c;
            }
        }
        bool hold = diag_usb_has_active_host();
        pwr_update_usb_lock(hold, s_usb_forced_off);
        if (!hold && pwr_state_get() == PWR_STATE_OFF && pwr_is_light_sleep_allowed()) {
            diag_cli_suspend();
            // A wake may have completed just before the paused flag was set.
            if (pwr_state_get() != PWR_STATE_OFF || !pwr_is_light_sleep_allowed())
                diag_cli_resume();
            continue;
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void diag_cli_suspend(void) {
    s_cli_paused = true;
}

void diag_cli_resume(void) {
    s_cli_paused = false;
    if (s_cli_wake_sem) {
        xSemaphoreGive(s_cli_wake_sem);
    }
}

void diag_cli_init(void) {
    if (!s_cli_wake_sem) {
        s_cli_wake_sem = xSemaphoreCreateBinary();
    }
    ESP_ERROR_CHECK(s_cli_wake_sem &&
                    xTaskCreatePinnedToCore(diag_cli_task, "diag_cli", 6144, NULL, 1,
                                            &s_cli_task_handle, 0) == pdPASS ? ESP_OK : ESP_ERR_NO_MEM);
}
