#include "pwr_manager.h"
#include "esp_pm.h"
#include "esp_log.h"
#include "esp_private/esp_clk.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

static const char *TAG = "PWR_MGR";

static pwr_mode_t s_current_mode = PWR_MODE_PERFORMANCE;
static SemaphoreHandle_t s_pwr_mutex = NULL;

esp_err_t pwr_manager_init(void) {
    if (!s_pwr_mutex) {
        s_pwr_mutex = xSemaphoreCreateMutex();
    }

#if CONFIG_PM_ENABLE
    esp_pm_config_t pm_config = {
        .max_freq_mhz = 240,
        .min_freq_mhz = 240,
        .light_sleep_enable = false
    };
    esp_err_t err = esp_pm_configure(&pm_config);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to configure PM: %s", esp_err_to_name(err));
        return err;
    }
#endif

    s_current_mode = PWR_MODE_PERFORMANCE;
    ESP_LOGI(TAG, "Power Manager initialized at %lu MHz (Performance Mode)", (unsigned long)pwr_manager_get_cpu_freq_mhz());
    return ESP_OK;
}

esp_err_t pwr_manager_set_mode(pwr_mode_t mode) {
    ESP_LOGI(TAG, ">> pwr_manager_set_mode called with mode: %d (%s)",
             mode,
             (mode == 0 ? "PERF 240MHz" : (mode == 1 ? "BALANCED 160MHz" : "ECO 80MHz")));

    if (s_pwr_mutex) {
        if (xSemaphoreTake(s_pwr_mutex, pdMS_TO_TICKS(10)) != pdTRUE) {
            return ESP_ERR_TIMEOUT;
        }
    }

    int target_freq = 240;
    switch (mode) {
        case PWR_MODE_PERFORMANCE:
            target_freq = 240;
            break;
        case PWR_MODE_BALANCED:
            target_freq = 160;
            break;
        case PWR_MODE_ECO:
            target_freq = 80;
            break;
        default:
            if (s_pwr_mutex) xSemaphoreGive(s_pwr_mutex);
            return ESP_ERR_INVALID_ARG;
    }

#if CONFIG_PM_ENABLE
    esp_pm_config_t pm_config = {
        .max_freq_mhz = target_freq,
        .min_freq_mhz = target_freq,
        .light_sleep_enable = false
    };
    esp_err_t err = esp_pm_configure(&pm_config);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to switch CPU clock to %d MHz: %s", target_freq, esp_err_to_name(err));
        if (s_pwr_mutex) xSemaphoreGive(s_pwr_mutex);
        return err;
    }
#endif

    s_current_mode = mode;
    ESP_LOGI(TAG, "Dynamically switched CPU clock -> %d MHz (%s)", target_freq, pwr_manager_get_mode_str());

    if (s_pwr_mutex) {
        xSemaphoreGive(s_pwr_mutex);
    }
    return ESP_OK;
}

pwr_mode_t pwr_manager_get_mode(void) {
    return s_current_mode;
}

uint32_t pwr_manager_get_cpu_freq_mhz(void) {
    return (uint32_t)(esp_clk_cpu_freq() / 1000000ULL);
}

const char* pwr_manager_get_mode_str(void) {
    switch (s_current_mode) {
        case PWR_MODE_PERFORMANCE: return "PERFORMANCE (240MHz)";
        case PWR_MODE_BALANCED:    return "BALANCED (160MHz)";
        case PWR_MODE_ECO:         return "ECO SAVING (80MHz)";
        default:                   return "UNKNOWN";
    }
}
