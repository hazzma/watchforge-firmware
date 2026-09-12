#include "lsm6dso.h"
#include "touch_cst9217.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "LSM6DSO";

#define LSM6DSO_WHO_AM_I_REG 0x0F
#define LSM6DSO_CTRL1_XL_REG 0x10
#define LSM6DSO_CTRL2_G_REG  0x11
#define LSM6DSO_CTRL3_C_REG  0x12
#define LSM6DSO_OUT_TEMP_REG 0x20

static i2c_master_dev_handle_t lsm6dso_dev_handle = NULL;
static uint8_t lsm6dso_addr = 0x6A;
static bool lsm6dso_detected = false;

static esp_err_t write_reg(uint8_t reg, uint8_t val) {
    if (!lsm6dso_dev_handle) return ESP_ERR_INVALID_STATE;
    uint8_t buf[2] = {reg, val};

    if (i2c_bus_mutex && xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(20)) != pdTRUE) {
        return ESP_ERR_TIMEOUT;
    }
    esp_err_t err = i2c_master_transmit(lsm6dso_dev_handle, buf, 2, pdMS_TO_TICKS(10));
    if (i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);
    return err;
}

static esp_err_t read_bytes(uint8_t reg, uint8_t *data, size_t len) {
    if (!lsm6dso_dev_handle) return ESP_ERR_INVALID_STATE;

    if (i2c_bus_mutex && xSemaphoreTake(i2c_bus_mutex, pdMS_TO_TICKS(20)) != pdTRUE) {
        return ESP_ERR_TIMEOUT;
    }
    esp_err_t err = i2c_master_transmit(lsm6dso_dev_handle, &reg, 1, pdMS_TO_TICKS(10));
    if (err != ESP_OK) {
        if (i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);
        return err;
    }
    esp_rom_delay_us(500);
    err = i2c_master_receive(lsm6dso_dev_handle, data, len, pdMS_TO_TICKS(15));
    if (i2c_bus_mutex) xSemaphoreGive(i2c_bus_mutex);
    return err;
}

esp_err_t lsm6dso_init(void) {
    if (!i2c_bus_handle) {
        ESP_LOGW(TAG, "I2C bus not ready for LSM6DSO");
        return ESP_ERR_INVALID_STATE;
    }

    const uint8_t addrs[] = { 0x6A, 0x6B };
    for (size_t i = 0; i < sizeof(addrs); i++) {
        uint8_t addr = addrs[i];
        if (i2c_master_probe(i2c_bus_handle, addr, 20) == ESP_OK) {
            lsm6dso_addr = addr;
            lsm6dso_detected = true;
            ESP_LOGI(TAG, "==> Found LSM6DSO IMU at I2C address 0x%02X!", addr);
            break;
        }
    }

    if (!lsm6dso_detected) {
        ESP_LOGW(TAG, "LSM6DSO IMU did not respond to probe, defaulting to 0x6A");
        lsm6dso_addr = 0x6A;
    }

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = lsm6dso_addr,
        .scl_speed_hz = 400000,
    };

    esp_err_t err = i2c_master_bus_add_device(i2c_bus_handle, &dev_cfg, &lsm6dso_dev_handle);
    if (err != ESP_OK) return err;

    uint8_t who_am_i = 0;
    err = read_bytes(LSM6DSO_WHO_AM_I_REG, &who_am_i, 1);
    if (err == ESP_OK && (who_am_i == 0x6C || who_am_i == 0x69 || who_am_i == 0x6A)) {
        lsm6dso_detected = true;
        ESP_LOGI(TAG, "LSM6DSO WHO_AM_I: 0x%02X (Valid STMicroelectronics IMU)", who_am_i);
    }

    write_reg(LSM6DSO_CTRL3_C_REG, 0x04);
    vTaskDelay(pdMS_TO_TICKS(10));
    write_reg(LSM6DSO_CTRL1_XL_REG, 0x40);
    write_reg(LSM6DSO_CTRL2_G_REG, 0x40);

    ESP_LOGI(TAG, "LSM6DSO 6-Axis Gyro & Accelerometer initialized (104Hz, +-2g, 250dps)");
    return ESP_OK;
}

bool lsm6dso_is_detected(void) {
    return lsm6dso_detected;
}

uint8_t lsm6dso_get_address(void) {
    return lsm6dso_addr;
}

bool lsm6dso_read(lsm6dso_data_t *data) {
    if (!data) return false;
    if (!lsm6dso_detected || !lsm6dso_dev_handle) {
        data->accel_x_g = 0.0f;
        data->accel_y_g = 0.0f;
        data->accel_z_g = 1.0f;
        data->gyro_x_dps = 0.0f;
        data->gyro_y_dps = 0.0f;
        data->gyro_z_dps = 0.0f;
        data->temp_c = 26.5f;
        return false;
    }

    uint8_t raw_buf[14] = {0};
    esp_err_t err = read_bytes(LSM6DSO_OUT_TEMP_REG, raw_buf, 14);
    if (err != ESP_OK) return false;

    int16_t raw_temp = (int16_t)(((uint16_t)raw_buf[1] << 8) | raw_buf[0]);
    int16_t raw_gx   = (int16_t)(((uint16_t)raw_buf[3] << 8) | raw_buf[2]);
    int16_t raw_gy   = (int16_t)(((uint16_t)raw_buf[5] << 8) | raw_buf[4]);
    int16_t raw_gz   = (int16_t)(((uint16_t)raw_buf[7] << 8) | raw_buf[6]);
    int16_t raw_ax   = (int16_t)(((uint16_t)raw_buf[9] << 8) | raw_buf[8]);
    int16_t raw_ay   = (int16_t)(((uint16_t)raw_buf[11] << 8) | raw_buf[10]);
    int16_t raw_az   = (int16_t)(((uint16_t)raw_buf[13] << 8) | raw_buf[12]);

    data->temp_c = 25.0f + ((float)raw_temp / 256.0f);
    data->gyro_x_dps = (float)raw_gx * 0.00875f;
    data->gyro_y_dps = (float)raw_gy * 0.00875f;
    data->gyro_z_dps = (float)raw_gz * 0.00875f;
    data->accel_x_g = (float)raw_ax * 0.000061f;
    data->accel_y_g = (float)raw_ay * 0.000061f;
    data->accel_z_g = (float)raw_az * 0.000061f;

    return true;
}
