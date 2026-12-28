#include "max17048.h"
#include "touch_cst9217.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>

static const char *TAG = "MAX17048";
static i2c_master_dev_handle_t max17048_dev_handle = NULL;
static bool max17048_detected = false;
static max17048_diag_t s_diag = {0};

static esp_err_t read_reg16(uint8_t reg, uint16_t *out_val) {
    if (!out_val) return ESP_ERR_INVALID_ARG;
    *out_val = 0;
    if (!max17048_dev_handle) return ESP_ERR_INVALID_STATE;
    uint8_t data[2] = {0};

    if (i2c_bus_mutex && xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(20)) != pdTRUE) {
        return ESP_ERR_TIMEOUT;
    }

    esp_err_t err = i2c_master_transmit(max17048_dev_handle, &reg, 1, pdMS_TO_TICKS(10));
    if (err != ESP_OK) {
        if (i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);
        return err;
    }
    esp_rom_delay_us(500);
    err = i2c_master_receive(max17048_dev_handle, data, 2, pdMS_TO_TICKS(10));
    if (i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);

    if (err != ESP_OK) return err;

    *out_val = (uint16_t)(((uint16_t)data[0] << 8) | data[1]);
    return ESP_OK;
}

static esp_err_t write_reg16(uint8_t reg, uint16_t val) {
    if (!max17048_dev_handle) return ESP_ERR_INVALID_STATE;
    uint8_t buf[3] = { reg, (uint8_t)(val >> 8), (uint8_t)(val & 0xFF) };
    if (i2c_bus_mutex && xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(20)) != pdTRUE) {
        return ESP_ERR_TIMEOUT;
    }
    esp_err_t err = i2c_master_transmit(max17048_dev_handle, buf, sizeof(buf), pdMS_TO_TICKS(10));
    if (i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);
    return err;
}

esp_err_t max17048_set_alert_threshold(uint8_t pct) {
    if (!max17048_detected) return ESP_ERR_INVALID_STATE;
    if (pct < 1) pct = 1;
    if (pct > 32) pct = 32;
    uint16_t cfg = 0;
    esp_err_t err = read_reg16(0x0C, &cfg);
    if (err != ESP_OK) {
        s_diag.alert_err = err;
        s_diag.err_count++;
        s_diag.last_err = err;
        return err;
    }
    cfg = (uint16_t)((cfg & ~0x001F) | ((32 - pct) & 0x1F));
    cfg &= (uint16_t)~0x0020; // Clear ALRT bit
    err = write_reg16(0x0C, cfg);
    s_diag.alert_err = err;
    if (err != ESP_OK) {
        s_diag.err_count++;
        s_diag.last_err = err;
    }
    return err;
}

esp_err_t max17048_clear_alert(void) {
    if (!max17048_detected) return ESP_ERR_INVALID_STATE;
    uint16_t cfg = 0;
    esp_err_t err = read_reg16(0x0C, &cfg);
    if (err != ESP_OK) {
        s_diag.alert_err = err;
        s_diag.err_count++;
        s_diag.last_err = err;
        return err;
    }
    cfg &= (uint16_t)~0x0020;
    err = write_reg16(0x0C, cfg);
    s_diag.alert_err = err;
    if (err != ESP_OK) {
        s_diag.err_count++;
        s_diag.last_err = err;
    }
    return err;
}

esp_err_t max17048_init(void) {
    memset(&s_diag, 0, sizeof(s_diag));
    max17048_detected = false;
    max17048_dev_handle = NULL;
    if (!i2c_bus_handle) {
        s_diag.ver_err = ESP_ERR_INVALID_STATE;
        s_diag.last_err = ESP_ERR_INVALID_STATE;
        ESP_LOGW(TAG, "I2C bus not ready for MAX17048");
        return ESP_ERR_INVALID_STATE;
    }

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = MAX17048_I2C_ADDR,
        .scl_speed_hz = 400000,
    };

    esp_err_t err = i2c_master_bus_add_device(i2c_bus_handle, &dev_cfg, &max17048_dev_handle);
    if (err != ESP_OK) {
        s_diag.ver_err = err;
        s_diag.last_err = err;
        return err;
    }

    uint16_t ver = 0;
    s_diag.ver_err = read_reg16(0x08, &ver); // Version register
    s_diag.ver_raw = ver;
    if (s_diag.ver_err != ESP_OK) {
        s_diag.err_count++;
        s_diag.last_err = s_diag.ver_err;
        ESP_LOGW(TAG, "MAX17048 version read failed: %s", esp_err_to_name(s_diag.ver_err));
        return s_diag.ver_err;
    }
    max17048_detected = (ver != 0);
    s_diag.detected = max17048_detected;
    if (max17048_detected) {
        s_diag.alert_err = max17048_set_alert_threshold(15); // 15% low battery ALRT
    }
    ESP_LOGI(TAG, "MAX17048 Fuel Gauge: %s (Ver: 0x%04X, alert_err=%s)",
             max17048_detected ? "FOUND (0x36)" : "NOT DETECTED",
             ver, esp_err_to_name(s_diag.alert_err));
    return max17048_detected ? s_diag.alert_err : ESP_ERR_NOT_FOUND;
}

bool max17048_read_raw(max17048_raw_sample_t *out) {
    max17048_raw_sample_t s;
    memset(&s, 0, sizeof(s));
    s.ts_us = esp_timer_get_time();
    if (!max17048_detected) {
        s.vcell_err = ESP_ERR_INVALID_STATE;
        s.soc_err = ESP_ERR_INVALID_STATE;
        s.crate_err = ESP_ERR_INVALID_STATE;
        s_diag.last_sample = s;
        if (out) *out = s;
        return false;
    }

    s.vcell_err = read_reg16(0x02, &s.vcell_raw);
    s.soc_err   = read_reg16(0x04, &s.soc_raw);
    uint16_t cr_u16 = 0;
    s.crate_err = read_reg16(0x16, &cr_u16);
    s.crate_raw = (int16_t)cr_u16;
    if (s.crate_err == ESP_OK) {
        s.crate_pct_hr = (float)s.crate_raw * 0.208f;
    } else {
        s_diag.err_count++;
        s_diag.last_err = s.crate_err;
    }

    if (s.vcell_err != ESP_OK || s.soc_err != ESP_OK) {
        s_diag.err_count++;
        if (s.vcell_err == ESP_OK || s.soc_err == ESP_OK) {
            s_diag.partial_err_count++;
        }
        s_diag.last_err = (s.vcell_err != ESP_OK) ? s.vcell_err : s.soc_err;
        s.valid = false;
        s_diag.last_sample = s;
        if (out) *out = s;
        return false;
    }

    /* Preserve valid zero SOC when both I2C reads succeed. */
    s.voltage_v = (float)(s.vcell_raw >> 4) * 0.00125f;
    s.soc_pct   = (float)(s.soc_raw >> 8) + (float)(s.soc_raw & 0xFF) / 256.0f;
    s.valid = true;
    s_diag.last_good_valid = true;
    s_diag.last_good_v = s.voltage_v;
    s_diag.last_good_soc = s.soc_pct;
    s_diag.last_good_ts_us = s.ts_us;
    s_diag.last_sample = s;
    if (out) *out = s;
    return true;
}

bool max17048_read(float *voltage, float *soc) {
    if (!max17048_detected) {
        if (voltage) *voltage = 0.0f;
        if (soc) *soc = 0.0f;
        return false;
    }
    uint16_t vcell_raw = 0, soc_raw = 0;
    esp_err_t v_err = read_reg16(0x02, &vcell_raw);
    esp_err_t s_err = read_reg16(0x04, &soc_raw);

    max17048_raw_sample_t s = s_diag.last_sample;
    s.vcell_raw = vcell_raw;
    s.soc_raw = soc_raw;
    s.vcell_err = v_err;
    s.soc_err = s_err;
    s.ts_us = esp_timer_get_time();

    if (v_err != ESP_OK || s_err != ESP_OK) {
        s_diag.err_count++;
        if (v_err == ESP_OK || s_err == ESP_OK) {
            s_diag.partial_err_count++;
        }
        s_diag.last_err = (v_err != ESP_OK) ? v_err : s_err;
        s.valid = false;
        s_diag.last_sample = s;
        return false;
    }

    float v = (float)(vcell_raw >> 4) * 0.00125f;
    float sc = (float)(soc_raw >> 8) + (float)(soc_raw & 0xFF) / 256.0f;
    s.voltage_v = v;
    s.soc_pct = sc;
    s.valid = true;
    s_diag.last_good_valid = true;
    s_diag.last_good_v = v;
    s_diag.last_good_soc = sc;
    s_diag.last_good_ts_us = s.ts_us;
    s_diag.last_sample = s;

    if (voltage) *voltage = v;
    if (soc) *soc = sc;
    return true;
}

esp_err_t max17048_read_crate(float *crate_pct_hr) {
    if (!crate_pct_hr) return ESP_ERR_INVALID_ARG;
    *crate_pct_hr = 0.0f;
    if (!max17048_detected) {
        return ESP_ERR_INVALID_STATE;
    }
    uint16_t raw_u16 = 0;
    esp_err_t err = read_reg16(0x16, &raw_u16);
    s_diag.last_sample.crate_raw = (int16_t)raw_u16;
    s_diag.last_sample.crate_err = err;
    if (err != ESP_OK) {
        s_diag.err_count++;
        s_diag.last_err = err;
        return err;
    }
    *crate_pct_hr = (float)((int16_t)raw_u16) * 0.208f;
    s_diag.last_sample.crate_pct_hr = *crate_pct_hr;
    return ESP_OK;
}

static void sort_floats_n(float *a, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[i]) {
                float t = a[i]; a[i] = a[j]; a[j] = t;
            }
        }
    }
}

bool max17048_read_filtered(float *voltage, float *soc) {
    float vs[5] = {0}, ss[5] = {0};
    int ok_cnt = 0;
    for (int i = 0; i < 5; i++) {
        float v = 0, s = 0;
        if (max17048_read(&v, &s)) {
            vs[ok_cnt] = v;
            ss[ok_cnt] = s;
            ok_cnt++;
        }
        if (i < 4) vTaskDelay(pdMS_TO_TICKS(5));
    }
    if (ok_cnt < MAX17048_FILTER_MIN_VALID) {
        return false;
    }
    sort_floats_n(vs, ok_cnt);
    sort_floats_n(ss, ok_cnt);
    if (voltage) *voltage = vs[ok_cnt / 2];
    if (soc) *soc = ss[ok_cnt / 2];
    return true;
}

void max17048_get_diag(max17048_diag_t *out) {
    if (out) *out = s_diag;
}
