#include "lsm6dso.h"
#include "touch_cst9217.h"
#include "driver/i2c_master.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "LSM6DSO";

#define LSM6DSO_FUNC_CFG_ACCESS 0x01
#define LSM6DSO_WHO_AM_I_REG    0x0F
#define LSM6DSO_CTRL1_XL_REG    0x10
#define LSM6DSO_CTRL2_G_REG     0x11
#define LSM6DSO_CTRL3_C_REG     0x12
#define LSM6DSO_CTRL6_C_REG     0x15
#define LSM6DSO_OUT_TEMP_REG    0x20
#define LSM6DSO_EMB_FUNC_EN_A   0x04
#define LSM6DSO_EMB_FUNC_EN_B   0x05
#define LSM6DSO_EMB_FUNC_INT1   0x0A
#define LSM6DSO_EMB_FUNC_INT2   0x0E
#define LSM6DSO_EMB_FUNC_STATUS 0x12
#define LSM6DSO_PAGE_SEL        0x02
#define LSM6DSO_PAGE_ADDRESS    0x08
#define LSM6DSO_PAGE_VALUE      0x09
#define LSM6DSO_PAGE_RW         0x17
#define LSM6DSO_ALL_INT_SRC     0x1A
#define LSM6DSO_WAKE_UP_SRC     0x1B
#define LSM6DSO_TAP_CFG0        0x56
#define LSM6DSO_TAP_CFG2        0x58
#define LSM6DSO_WAKE_UP_THS     0x5B
#define LSM6DSO_WAKE_UP_DUR     0x5C
#define LSM6DSO_MD1_CFG         0x5E
#define LSM6DSO_MD2_CFG         0x5F
#define LSM6DSO_STEP_CNT_L_REG  0x62
#define LSM6DSO_EMB_FUNC_SRC    0x64
#define LSM6DSO_EMB_FUNC_INIT_A 0x66
#define LSM6DSO_EMB_FUNC_INIT_B 0x67

static i2c_master_dev_handle_t lsm6dso_dev_handle = NULL;
static uint8_t lsm6dso_addr = 0x6A;
static bool lsm6dso_detected = false;
static float s_gyro_sens_dps = 0.0175f; // +-500 dps default sensitivity (17.50 mdps/LSB)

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
        .scl_speed_hz = 100000,
    };

    esp_err_t err = i2c_master_bus_add_device(i2c_bus_handle, &dev_cfg, &lsm6dso_dev_handle);
    if (err != ESP_OK) return err;

    uint8_t who_am_i = 0;
    err = read_bytes(LSM6DSO_WHO_AM_I_REG, &who_am_i, 1);
    if (err == ESP_OK && (who_am_i == 0x6C || who_am_i == 0x69 || who_am_i == 0x6A)) {
        lsm6dso_detected = true;
        ESP_LOGI(TAG, "LSM6DSO WHO_AM_I: 0x%02X (Valid STMicroelectronics IMU)", who_am_i);
    }

    write_reg(LSM6DSO_CTRL3_C_REG, 0x44); // BDU=1, IF_INC=1
    vTaskDelay(pdMS_TO_TICKS(10));
    write_reg(LSM6DSO_CTRL6_C_REG, 0x00); // High-Performance accel for clean pedometer signal
    write_reg(LSM6DSO_CTRL1_XL_REG, 0x28); // 26 Hz, +-4g (ST AN5192 wrist-worn pedometer spec)
    write_reg(LSM6DSO_CTRL2_G_REG, 0x00); // Gyro power-down by default

    // Enable hardware pedometer + False-Positive Rejection (AN5192) in embedded functions bank
    if (write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x80) == ESP_OK) {
        // Configure Page 1 advanced pedometer registers
        write_reg(LSM6DSO_PAGE_RW, 0x40);      // PAGE_WRITE = 1
        write_reg(LSM6DSO_PAGE_SEL, 0x11);     // Select Page 1
        write_reg(LSM6DSO_PAGE_ADDRESS, 0x83); // PEDO_CMD_REG
        write_reg(LSM6DSO_PAGE_VALUE, 0x04);   // FP_REJECTION_EN = 1 (suppress false steps while idle)
        write_reg(LSM6DSO_PAGE_ADDRESS, 0x84); // PEDO_DEB_STEPS_CONF
        write_reg(LSM6DSO_PAGE_VALUE, 0x0A);   // 10 consecutive steps debounce
        write_reg(LSM6DSO_PAGE_RW, 0x00);
        write_reg(LSM6DSO_PAGE_SEL, 0x01);     // Back to Page 0

        write_reg(LSM6DSO_EMB_FUNC_EN_A, 0x18);   // TILT_EN (0x10) | PEDO_EN (0x08)
        write_reg(LSM6DSO_EMB_FUNC_EN_B, 0x10);   // PEDO_ADV_EN
        write_reg(LSM6DSO_EMB_FUNC_INT1, 0x10);   // INT1_TILT
        write_reg(LSM6DSO_EMB_FUNC_INT2, 0x10);   // INT2_TILT
        write_reg(LSM6DSO_EMB_FUNC_INIT_A, 0x18); // TILT_INIT (0x10) | STEP_DET_INIT (0x08)
        write_reg(LSM6DSO_EMB_FUNC_INIT_B, 0x10); // PEDO_ADV_INIT
        write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x00);
    }

    // Fast Wrist-Raise Wake-Up Interrupt (Slope HPF, 0.125g threshold, ~38ms duration, Latched Active-HIGH)
    write_reg(LSM6DSO_TAP_CFG0, 0x11);    // SLOPE_FDS=1 (HPF) | LIR=1 (Latched)
    write_reg(LSM6DSO_TAP_CFG2, 0x80);    // INTERRUPTS_ENABLE=1
    write_reg(LSM6DSO_WAKE_UP_THS, 0x02); // 2 * (4g/64) = 0.125g
    write_reg(LSM6DSO_WAKE_UP_DUR, 0x20); // WAKE_DUR = 1 sample (~38ms @ 26Hz)
    write_reg(LSM6DSO_MD1_CFG, 0x22);     // INT1_WU (0x20) | INT1_EMB_FUNC (0x02)
    write_reg(LSM6DSO_MD2_CFG, 0x22);     // INT2_WU (0x20) | INT2_EMB_FUNC (0x02)
    lsm6dso_clear_wake_int_retry(3);

    ESP_LOGI(TAG, "LSM6DSO initialized (26Hz +-4g, HW pedo + FP_REJECTION_EN + Wake-Up INT ON)");
    return ESP_OK;
}

bool lsm6dso_read_steps(uint16_t *steps) {
    if (!steps || !lsm6dso_detected || !lsm6dso_dev_handle) return false;
    uint8_t buf[2] = {0};
    if (write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x80) != ESP_OK) return false;
    esp_err_t err = read_bytes(LSM6DSO_STEP_CNT_L_REG, buf, 2);
    write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x00);
    if (err != ESP_OK) return false;
    *steps = (uint16_t)(((uint16_t)buf[1] << 8) | buf[0]);
    return true;
}

bool lsm6dso_reset_steps(void) {
    if (!lsm6dso_detected || !lsm6dso_dev_handle) return false;
    if (write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x80) != ESP_OK) return false;
    esp_err_t err = write_reg(LSM6DSO_EMB_FUNC_SRC, 0x80); // PEDO_RST_STEP
    write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x00);
    return (err == ESP_OK);
}

bool lsm6dso_get_info(uint8_t *who_am_i, uint8_t *ctrl1_xl, uint8_t *ctrl2_g) {
    if (!lsm6dso_dev_handle) return false;
    uint8_t w = 0, c1 = 0, c2 = 0;
    if (read_bytes(LSM6DSO_WHO_AM_I_REG, &w, 1) != ESP_OK) return false;
    read_bytes(LSM6DSO_CTRL1_XL_REG, &c1, 1);
    read_bytes(LSM6DSO_CTRL2_G_REG, &c2, 1);
    if (who_am_i) *who_am_i = w;
    if (ctrl1_xl) *ctrl1_xl = c1;
    if (ctrl2_g) *ctrl2_g = c2;
    return true;
}

void lsm6dso_set_gyro_enabled(bool en) {
    if (!lsm6dso_detected || !lsm6dso_dev_handle) return;
    // 0x24 = 26 Hz ODR, +-500 dps full-scale (17.50 mdps/LSB)
    s_gyro_sens_dps = 0.0175f;
    write_reg(LSM6DSO_CTRL2_G_REG, en ? 0x24 : 0x00);
}

void lsm6dso_set_tilt_wake_enabled(bool en) {
    if (!lsm6dso_detected || !lsm6dso_dev_handle) return;
    write_reg(LSM6DSO_TAP_CFG2, en ? 0x80 : 0x00);
    write_reg(LSM6DSO_MD1_CFG, en ? 0x22 : 0x00);
    write_reg(LSM6DSO_MD2_CFG, en ? 0x22 : 0x00);
    if (en) lsm6dso_clear_wake_int_retry(3);
}

bool lsm6dso_clear_tilt_int(void) {
    if (!lsm6dso_detected || !lsm6dso_dev_handle) return false;
    uint8_t wu = 0, src = 0, emb_st = 0;
    read_bytes(LSM6DSO_WAKE_UP_SRC, &wu, 1);
    read_bytes(LSM6DSO_ALL_INT_SRC, &src, 1);
    if (write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x80) == ESP_OK) {
        read_bytes(LSM6DSO_EMB_FUNC_STATUS, &emb_st, 1);
        write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x00);
    }
    return ((wu & 0x0F) != 0) || ((src & 0x02) != 0) || ((emb_st & 0x10) != 0);
}

bool lsm6dso_clear_wake_int_retry(int max_retries) {
    if (!lsm6dso_detected || !lsm6dso_dev_handle) return false;
    bool cleared = true;
    for (int i = 0; i < max_retries; i++) {
        uint8_t wu = 0, src = 0, emb_st = 0;
        read_bytes(LSM6DSO_WAKE_UP_SRC, &wu, 1);
        read_bytes(LSM6DSO_ALL_INT_SRC, &src, 1);
        if (write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x80) == ESP_OK) {
            read_bytes(LSM6DSO_EMB_FUNC_STATUS, &emb_st, 1);
            write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x00);
        }
        if ((wu & 0x0F) == 0 && (src & 0x02) == 0 && (emb_st & 0x10) == 0) {
            cleared = true;
            break;
        }
        cleared = false;
        vTaskDelay(pdMS_TO_TICKS(2));
    }
    return cleared;
}

bool lsm6dso_test_int_pin(int gpio_pin, int *lvl_active_high, int *lvl_active_low) {
    gpio_set_pull_mode((gpio_num_t)gpio_pin, GPIO_PULLDOWN_ONLY);
    vTaskDelay(pdMS_TO_TICKS(5));
    int raw_pd = gpio_get_level((gpio_num_t)gpio_pin);
    gpio_set_pull_mode((gpio_num_t)gpio_pin, GPIO_PULLUP_ONLY);
    vTaskDelay(pdMS_TO_TICKS(5));
    int raw_pu = gpio_get_level((gpio_num_t)gpio_pin);
    gpio_set_pull_mode((gpio_num_t)gpio_pin, GPIO_PULLDOWN_ONLY);
    printf("[GPIO%d PULLTEST] pd=%d pu=%d\n", gpio_pin, raw_pd, raw_pu);

    if (!lsm6dso_detected || !lsm6dso_dev_handle) return false;
    uint8_t orig_ctrl3 = 0x44;
    read_bytes(LSM6DSO_CTRL3_C_REG, &orig_ctrl3, 1);

    // H_LACTIVE=0 (bit 5 = 0) -> idle INT1/INT2 is LOW
    write_reg(LSM6DSO_CTRL3_C_REG, (uint8_t)(orig_ctrl3 & ~0x20));
    lsm6dso_clear_wake_int_retry(2);
    vTaskDelay(pdMS_TO_TICKS(5));
    int hi = gpio_get_level((gpio_num_t)gpio_pin);

    // Test with ESP32 internal pull-up enabled while INT1 should be driving LOW
    gpio_set_pull_mode((gpio_num_t)gpio_pin, GPIO_PULLUP_ONLY);
    vTaskDelay(pdMS_TO_TICKS(5));
    int pu_when_low = gpio_get_level((gpio_num_t)gpio_pin);

    // H_LACTIVE=1 (bit 5 = 1) -> idle INT1/INT2 is HIGH
    write_reg(LSM6DSO_CTRL3_C_REG, (uint8_t)(orig_ctrl3 | 0x20));
    vTaskDelay(pdMS_TO_TICKS(5));
    int lo_pu = gpio_get_level((gpio_num_t)gpio_pin);

    gpio_set_pull_mode((gpio_num_t)gpio_pin, GPIO_PULLDOWN_ONLY);
    vTaskDelay(pdMS_TO_TICKS(5));
    int lo = gpio_get_level((gpio_num_t)gpio_pin);

    uint8_t rb_ctrl3 = 0;
    read_bytes(LSM6DSO_CTRL3_C_REG, &rb_ctrl3, 1);
    printf("[RTW PINTEST DBG] orig_ctrl3=0x%02X rb_ctrl3=0x%02X pu_when_low=%d pu_when_hi=%d\n",
           orig_ctrl3, rb_ctrl3, pu_when_low, lo_pu);

    write_reg(LSM6DSO_CTRL3_C_REG, orig_ctrl3);
    lsm6dso_clear_wake_int_retry(2);
    if (lvl_active_high) *lvl_active_high = hi;
    if (lvl_active_low)  *lvl_active_low  = lo;
    return true;
}

bool lsm6dso_get_rtw_regs(lsm6dso_rtw_regs_t *out) {
    if (!out || !lsm6dso_detected || !lsm6dso_dev_handle) return false;
    read_bytes(LSM6DSO_WAKE_UP_SRC, &out->wake_up_src, 1);
    read_bytes(LSM6DSO_ALL_INT_SRC, &out->all_int_src, 1);
    read_bytes(LSM6DSO_TAP_CFG0,    &out->tap_cfg0,    1);
    read_bytes(LSM6DSO_TAP_CFG2,    &out->tap_cfg2,    1);
    read_bytes(LSM6DSO_WAKE_UP_THS, &out->wake_up_ths, 1);
    read_bytes(LSM6DSO_WAKE_UP_DUR, &out->wake_up_dur, 1);
    read_bytes(LSM6DSO_MD1_CFG,     &out->md1_cfg,     1);
    read_bytes(LSM6DSO_MD2_CFG,     &out->md2_cfg,     1);
    return true;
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
    data->gyro_x_dps = (float)raw_gx * s_gyro_sens_dps;
    data->gyro_y_dps = (float)raw_gy * s_gyro_sens_dps;
    data->gyro_z_dps = (float)raw_gz * s_gyro_sens_dps;
    data->accel_x_g = (float)raw_ax * 0.000122f;
    data->accel_y_g = (float)raw_ay * 0.000122f;
    data->accel_z_g = (float)raw_az * 0.000122f;

    return true;
}
