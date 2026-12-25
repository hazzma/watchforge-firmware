#include "max17048.h"
#include "touch_cst9217.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "MAX17048";
static i2c_master_dev_handle_t max17048_dev_handle = NULL;
static bool max17048_detected = false;

static uint16_t read_reg16(uint8_t reg) {
    if (!max17048_dev_handle) return 0;
    uint8_t data[2] = {0};

    if (i2c_bus_mutex && xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(20)) != pdTRUE) {
        return 0;
    }

    esp_err_t err = i2c_master_transmit(max17048_dev_handle, &reg, 1, pdMS_TO_TICKS(10));
    if (err != ESP_OK) {
        if (i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);
        return 0;
    }
    esp_rom_delay_us(500);
    err = i2c_master_receive(max17048_dev_handle, data, 2, pdMS_TO_TICKS(10));
    if (i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);

    if (err != ESP_OK) return 0;

    return ((uint16_t)data[0] << 8) | data[1];
}

static void write_reg16(uint8_t reg, uint16_t val) {
    if (!max17048_dev_handle) return;
    uint8_t buf[3] = { reg, (uint8_t)(val >> 8), (uint8_t)(val & 0xFF) };
    if (i2c_bus_mutex && xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(20)) != pdTRUE) return;
    i2c_master_transmit(max17048_dev_handle, buf, sizeof(buf), pdMS_TO_TICKS(10));
    if (i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);
}

void max17048_set_alert_threshold(uint8_t pct) {
    if (!max17048_detected) return;
    if (pct < 1) pct = 1;
    if (pct > 32) pct = 32;
    uint16_t cfg = read_reg16(0x0C);
    cfg = (uint16_t)((cfg & ~0x001F) | ((32 - pct) & 0x1F));
    cfg &= ~0x0020; // Clear ALRT bit
    write_reg16(0x0C, cfg);
}

void max17048_clear_alert(void) {
    if (!max17048_detected) return;
    uint16_t cfg = read_reg16(0x0C);
    cfg &= ~0x0020;
    write_reg16(0x0C, cfg);
}

esp_err_t max17048_init(void) {
    if (!i2c_bus_handle) {
        ESP_LOGW(TAG, "I2C bus not ready for MAX17048");
        return ESP_ERR_INVALID_STATE;
    }

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = MAX17048_I2C_ADDR,
        .scl_speed_hz = 400000,
    };

    esp_err_t err = i2c_master_bus_add_device(i2c_bus_handle, &dev_cfg, &max17048_dev_handle);
    if (err != ESP_OK) return err;

    uint16_t ver = read_reg16(0x08); // Version register
    max17048_detected = (ver > 0);
    if (max17048_detected) {
        max17048_set_alert_threshold(15); // 15% low battery ALRT
    }
    ESP_LOGI(TAG, "MAX17048 Fuel Gauge: %s (Ver: 0x%04X)", max17048_detected ? "FOUND (0x36)" : "NOT DETECTED", ver);
    return ESP_OK;
}

bool max17048_read(float *voltage, float *soc) {
    if (!max17048_detected) {
        *voltage = 0.0f;
        *soc = 0.0f;
        return false;
    }

    uint16_t vcell_raw = read_reg16(0x02);
    uint16_t soc_raw = read_reg16(0x04);

    if (vcell_raw == 0 && soc_raw == 0) return false;

    *voltage = (float)(vcell_raw >> 4) * 0.00125f;
    *soc = (float)(soc_raw >> 8) + (float)(soc_raw & 0xFF) / 256.0f;
    return true;
}

esp_err_t max17048_read_crate(float *crate_pct_hr) {
    if (!crate_pct_hr) return ESP_ERR_INVALID_ARG;
    if (!max17048_detected) {
        *crate_pct_hr = 0.0f;
        return ESP_ERR_INVALID_STATE;
    }
    int16_t raw = (int16_t)read_reg16(0x16);
    *crate_pct_hr = (float)raw * 0.208f;
    return ESP_OK;
}

static void sort_floats5(float a[5]) {
    for (int i = 0; i < 4; i++) {
        for (int j = i + 1; j < 5; j++) {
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
    if (ok_cnt == 0) return false;
    if (ok_cnt < 5) {
        if (voltage) *voltage = vs[ok_cnt / 2];
        if (soc) *soc = ss[ok_cnt / 2];
        return true;
    }
    sort_floats5(vs);
    sort_floats5(ss);
    if (voltage) *voltage = vs[2];
    if (soc) *soc = ss[2];
    return true;
}
