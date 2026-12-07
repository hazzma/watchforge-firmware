#include "diag_cli.h"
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
#include "driver/gpio.h"
#include "max17048.h"

#define RAM_LOG_SIZE 8192
#define CLI_LINE_MAX 128

static char s_ram_log[RAM_LOG_SIZE];
static size_t s_ram_log_head = 0;
static size_t s_ram_log_len = 0;
static portMUX_TYPE s_ram_log_mux = portMUX_INITIALIZER_UNLOCKED;

static volatile bool s_usb_forced_off = false;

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

bool diag_usb_is_forced_off(void) {
    return s_usb_forced_off;
}

static void cmd_pm(void) {
    printf("=== PM LOCKS & PROFILING ===\n");
#ifdef CONFIG_PM_ENABLE
    esp_pm_dump_locks(stdout);
#else
    printf("CONFIG_PM_ENABLE is disabled\n");
#endif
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
    printf("Last esp_sleep_get_wakeup_cause(): %s (%d)\n",
           wake_cause_name(esp_sleep_get_wakeup_cause()),
           (int)esp_sleep_get_wakeup_cause());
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
    float v = 0.0f, soc = 0.0f;
    bool ok = max17048_read(&v, &soc);
    int chrg = gpio_get_level(GPIO_NUM_1);
    printf("=== BATTERY (MAX17048) ===\n");
    printf("I2C OK   : %s\n", ok ? "YES" : "NO");
    printf("Voltage  : %.3f V\n", v);
    printf("SOC      : %.2f %%\n", soc);
    printf("CHRG_STAT (GPIO 1): %d\n", chrg);
    printf("==========================\n");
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
        printf("[CLI] USB sleep-lock mode: ON (normal USB keep-awake)\n");
        fflush(stdout);
    } else if (strcmp(line, "usb off") == 0) {
        s_usb_forced_off = true;
        printf("[CLI] USB sleep-lock mode: OFF (allow light sleep while USB plugged)\n");
        fflush(stdout);
    } else if (strcmp(line, "ramlog") == 0) {
        diag_ram_log_dump();
    } else if (strcmp(line, "help") == 0) {
        printf("Commands: pm | wake | batt | heap | tasks | usb on | usb off | ramlog | help\n");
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
    printf("[CLI] Diagnostic CLI ready (pm, wake, batt, heap, tasks, usb on|off, ramlog)\n");
    fflush(stdout);

    while (1) {
        int c;
        while ((c = fgetc(stdin)) != EOF) {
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
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void diag_cli_init(void) {
    xTaskCreatePinnedToCore(diag_cli_task, "diag_cli", 4096, NULL, 1, NULL, 0);
}
