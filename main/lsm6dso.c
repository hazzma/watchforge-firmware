#include "lsm6dso.h"
#include "touch_cst9217.h"
#include "driver/i2c_master.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>
#include <string.h>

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
static uint8_t lsm6dso_addr = 0;
static bool lsm6dso_detected = false;
static float s_gyro_sens_dps = 0.0175f; // +-500 dps default sensitivity (17.50 mdps/LSB)
static lsm6dso_diag_t s_diag = {0};

const char *lsm6dso_status_str(lsm6dso_status_t st) {
    switch (st) {
        case LSM6DSO_ST_UNINIT:        return "uninit";
        case LSM6DSO_ST_OK:            return "ok";
        case LSM6DSO_ST_ABSENT:        return "absent";
        case LSM6DSO_ST_ID_MISMATCH:   return "id_mismatch";
        case LSM6DSO_ST_MUTEX_TIMEOUT: return "mutex_timeout";
        case LSM6DSO_ST_I2C_FAIL:      return "i2c_fail";
        default:                       return "?";
    }
}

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
    if (!data || len == 0) return ESP_ERR_INVALID_ARG;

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

static bool is_supported_who(uint8_t who) {
    return (who == 0x6C || who == 0x69 || who == 0x6A);
}

esp_err_t lsm6dso_init(void) {
    memset(&s_diag, 0, sizeof(s_diag));
    lsm6dso_detected = false;
    lsm6dso_dev_handle = NULL;
    lsm6dso_addr = 0;

    if (!i2c_bus_handle) {
        s_diag.status = LSM6DSO_ST_I2C_FAIL;
        s_diag.cfg_err = ESP_ERR_INVALID_STATE;
        ESP_LOGW(TAG, "I2C bus not ready for LSM6DSO");
        return ESP_ERR_INVALID_STATE;
    }

    s_diag.probe_6a_err = i2c_master_probe(i2c_bus_handle, 0x6A, 20);
    if (s_diag.probe_6a_err == ESP_OK) {
        lsm6dso_addr = 0x6A;
    } else {
        s_diag.probe_6b_err = i2c_master_probe(i2c_bus_handle, 0x6B, 20);
        if (s_diag.probe_6b_err == ESP_OK) {
            lsm6dso_addr = 0x6B;
        }
    }
    s_diag.addr = lsm6dso_addr;

    if (lsm6dso_addr == 0) {
        s_diag.status = LSM6DSO_ST_ABSENT;
        ESP_LOGW(TAG, "LSM6DSO absent: probe 0x6A=%s 0x6B=%s",
                 esp_err_to_name(s_diag.probe_6a_err), esp_err_to_name(s_diag.probe_6b_err));
        return ESP_ERR_NOT_FOUND;
    }

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = lsm6dso_addr,
        .scl_speed_hz = 100000,
    };

    esp_err_t err = i2c_master_bus_add_device(i2c_bus_handle, &dev_cfg, &lsm6dso_dev_handle);
    s_diag.add_dev_err = err;
    if (err != ESP_OK) {
        s_diag.status = LSM6DSO_ST_I2C_FAIL;
        return err;
    }

    uint8_t who_am_i = 0;
    s_diag.who_am_i_err = read_bytes(LSM6DSO_WHO_AM_I_REG, &who_am_i, 1);
    s_diag.who_am_i = who_am_i;
    if (s_diag.who_am_i_err != ESP_OK) {
        s_diag.status = (s_diag.who_am_i_err == ESP_ERR_TIMEOUT) ? LSM6DSO_ST_MUTEX_TIMEOUT : LSM6DSO_ST_I2C_FAIL;
        ESP_LOGW(TAG, "LSM6DSO WHO_AM_I read failed @0x%02X: %s",
                 lsm6dso_addr, esp_err_to_name(s_diag.who_am_i_err));
        return s_diag.who_am_i_err;
    }

    if (!is_supported_who(who_am_i)) {
        s_diag.status = LSM6DSO_ST_ID_MISMATCH;
        s_diag.chip_supported = false;
        ESP_LOGW(TAG, "LSM6DSO unsupported WHO_AM_I=0x%02X @0x%02X (refusing config writes)",
                 who_am_i, lsm6dso_addr);
        return ESP_ERR_INVALID_RESPONSE;
    }

    s_diag.chip_supported = true;
    lsm6dso_detected = true;

    esp_err_t cerr = write_reg(LSM6DSO_CTRL3_C_REG, 0x44); // BDU=1, IF_INC=1
    vTaskDelay(pdMS_TO_TICKS(10));
    if (cerr == ESP_OK) cerr = write_reg(LSM6DSO_CTRL6_C_REG, 0x00); // High-Performance accel
    if (cerr == ESP_OK) cerr = write_reg(LSM6DSO_CTRL1_XL_REG, 0x28); // 26 Hz, +-4g
    if (cerr == ESP_OK) cerr = write_reg(LSM6DSO_CTRL2_G_REG, 0x00); // Gyro power-down by default

    // Enable hardware pedometer + False-Positive Rejection (AN5192) in embedded functions bank
    if (cerr == ESP_OK && write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x80) == ESP_OK) {
        write_reg(LSM6DSO_PAGE_RW, 0x40);
        write_reg(LSM6DSO_PAGE_SEL, 0x11);
        write_reg(LSM6DSO_PAGE_ADDRESS, 0x83);
        write_reg(LSM6DSO_PAGE_VALUE, 0x04);
        write_reg(LSM6DSO_PAGE_ADDRESS, 0x84);
        write_reg(LSM6DSO_PAGE_VALUE, 0x0A);
        write_reg(LSM6DSO_PAGE_RW, 0x00);
        write_reg(LSM6DSO_PAGE_SEL, 0x01);

        write_reg(LSM6DSO_EMB_FUNC_EN_A, 0x18);
        write_reg(LSM6DSO_EMB_FUNC_EN_B, 0x10);
        write_reg(LSM6DSO_EMB_FUNC_INT1, 0x10);
        write_reg(LSM6DSO_EMB_FUNC_INT2, 0x10);
        write_reg(LSM6DSO_EMB_FUNC_INIT_A, 0x18);
        write_reg(LSM6DSO_EMB_FUNC_INIT_B, 0x10);
        write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x00);
    }

    // Wake-up INT registers left disabled at init until RTW pin is verified & armed
    if (cerr == ESP_OK) cerr = write_reg(LSM6DSO_TAP_CFG0, 0x11);
    if (cerr == ESP_OK) cerr = write_reg(LSM6DSO_TAP_CFG2, 0x00);
    if (cerr == ESP_OK) cerr = write_reg(LSM6DSO_WAKE_UP_THS, 0x02);
    if (cerr == ESP_OK) cerr = write_reg(LSM6DSO_WAKE_UP_DUR, 0x20);
    if (cerr == ESP_OK) cerr = write_reg(LSM6DSO_MD1_CFG, 0x00);
    if (cerr == ESP_OK) cerr = write_reg(LSM6DSO_MD2_CFG, 0x00);
    s_diag.cfg_err = cerr;

    s_diag.ctrl1_err = read_bytes(LSM6DSO_CTRL1_XL_REG, &s_diag.ctrl1_rb, 1);
    s_diag.ctrl2_err = read_bytes(LSM6DSO_CTRL2_G_REG, &s_diag.ctrl2_rb, 1);
    if (s_diag.ctrl2_err == ESP_OK && s_diag.ctrl2_rb == 0x00) {
        s_diag.last_off_ctrl2_g = s_diag.ctrl2_rb;
        s_diag.last_off_ctrl2_valid = true;
        s_diag.last_off_ctrl2_err = ESP_OK;
        s_diag.gyro_off_verified = true;
    }

    if (cerr == ESP_OK && s_diag.ctrl1_err == ESP_OK && s_diag.ctrl2_err == ESP_OK &&
        s_diag.ctrl1_rb == 0x28 && s_diag.ctrl2_rb == 0x00) {
        s_diag.status = LSM6DSO_ST_OK;
    } else if (cerr == ESP_ERR_TIMEOUT || s_diag.ctrl1_err == ESP_ERR_TIMEOUT || s_diag.ctrl2_err == ESP_ERR_TIMEOUT) {
        s_diag.status = LSM6DSO_ST_MUTEX_TIMEOUT;
    } else {
        s_diag.status = LSM6DSO_ST_I2C_FAIL;
    }

    ESP_LOGI(TAG, "LSM6DSO @0x%02X status=%s who=0x%02X cfg=%s c1=0x%02X(%s) c2=0x%02X(%s)",
             lsm6dso_addr, lsm6dso_status_str(s_diag.status), who_am_i,
             esp_err_to_name(cerr),
             s_diag.ctrl1_rb, esp_err_to_name(s_diag.ctrl1_err),
             s_diag.ctrl2_rb, esp_err_to_name(s_diag.ctrl2_err));
    return (s_diag.status == LSM6DSO_ST_OK) ? ESP_OK : ESP_FAIL;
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
    esp_err_t err = write_reg(LSM6DSO_EMB_FUNC_SRC, 0x80);
    write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x00);
    return (err == ESP_OK);
}

bool lsm6dso_get_info(uint8_t *who_am_i, uint8_t *ctrl1_xl, uint8_t *ctrl2_g) {
    if (!lsm6dso_detected || !lsm6dso_dev_handle) return false;
    uint8_t w = 0, c1 = 0, c2 = 0;
    if (read_bytes(LSM6DSO_WHO_AM_I_REG, &w, 1) != ESP_OK) return false;
    if (read_bytes(LSM6DSO_CTRL1_XL_REG, &c1, 1) != ESP_OK) return false;
    if (read_bytes(LSM6DSO_CTRL2_G_REG, &c2, 1) != ESP_OK) return false;
    if (who_am_i) *who_am_i = w;
    if (ctrl1_xl) *ctrl1_xl = c1;
    if (ctrl2_g) *ctrl2_g = c2;
    return true;
}

bool lsm6dso_set_gyro_enabled(bool en) {
    if (!lsm6dso_detected || !lsm6dso_dev_handle) {
        if (!en) {
            s_diag.last_off_ctrl2_valid = false;
            s_diag.last_off_ctrl2_err = ESP_ERR_INVALID_STATE;
            s_diag.gyro_off_verified = false;
        }
        return false;
    }
    uint8_t target = en ? 0x24 : 0x00;
    s_gyro_sens_dps = 0.0175f;
    esp_err_t werr = write_reg(LSM6DSO_CTRL2_G_REG, target);
    uint8_t rb = 0;
    esp_err_t rerr = (werr == ESP_OK) ? read_bytes(LSM6DSO_CTRL2_G_REG, &rb, 1) : werr;
    bool ok = (werr == ESP_OK && rerr == ESP_OK && rb == target);
    if (!en) {
        s_diag.last_off_ctrl2_g = rb;
        s_diag.last_off_ctrl2_valid = (rerr == ESP_OK);
        s_diag.last_off_ctrl2_err = rerr;
        s_diag.gyro_off_verified = ok;
    }
    return ok;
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
    esp_err_t e1 = read_bytes(LSM6DSO_WAKE_UP_SRC, &wu, 1);
    esp_err_t e2 = read_bytes(LSM6DSO_ALL_INT_SRC, &src, 1);
    if (write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x80) == ESP_OK) {
        (void)read_bytes(LSM6DSO_EMB_FUNC_STATUS, &emb_st, 1);
        write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x00);
    }
    if (e1 != ESP_OK || e2 != ESP_OK) return false;
    return ((wu & 0x0F) != 0) || ((src & 0x02) != 0) || ((emb_st & 0x10) != 0);
}

bool lsm6dso_clear_wake_int_retry(int max_retries) {
    if (!lsm6dso_detected || !lsm6dso_dev_handle) return false;
    bool cleared = true;
    for (int i = 0; i < max_retries; i++) {
        uint8_t wu = 0, src = 0, emb_st = 0;
        esp_err_t e1 = read_bytes(LSM6DSO_WAKE_UP_SRC, &wu, 1);
        esp_err_t e2 = read_bytes(LSM6DSO_ALL_INT_SRC, &src, 1);
        if (write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x80) == ESP_OK) {
            (void)read_bytes(LSM6DSO_EMB_FUNC_STATUS, &emb_st, 1);
            write_reg(LSM6DSO_FUNC_CFG_ACCESS, 0x00);
        }
        if (e1 == ESP_OK && e2 == ESP_OK &&
            (wu & 0x0F) == 0 && (src & 0x02) == 0 && (emb_st & 0x10) == 0) {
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
    if (read_bytes(LSM6DSO_CTRL3_C_REG, &orig_ctrl3, 1) != ESP_OK) return false;

    write_reg(LSM6DSO_CTRL3_C_REG, (uint8_t)(orig_ctrl3 & ~0x20));
    lsm6dso_clear_wake_int_retry(2);
    vTaskDelay(pdMS_TO_TICKS(5));
    int hi = gpio_get_level((gpio_num_t)gpio_pin);

    gpio_set_pull_mode((gpio_num_t)gpio_pin, GPIO_PULLUP_ONLY);
    vTaskDelay(pdMS_TO_TICKS(5));
    int pu_when_low = gpio_get_level((gpio_num_t)gpio_pin);

    write_reg(LSM6DSO_CTRL3_C_REG, (uint8_t)(orig_ctrl3 | 0x20));
    vTaskDelay(pdMS_TO_TICKS(5));
    int lo_pu = gpio_get_level((gpio_num_t)gpio_pin);

    gpio_set_pull_mode((gpio_num_t)gpio_pin, GPIO_PULLDOWN_ONLY);
    vTaskDelay(pdMS_TO_TICKS(5));
    int lo = gpio_get_level((gpio_num_t)gpio_pin);

    uint8_t rb_ctrl3 = 0;
    (void)read_bytes(LSM6DSO_CTRL3_C_REG, &rb_ctrl3, 1);
    printf("[RTW PINTEST DBG] orig_ctrl3=0x%02X rb_ctrl3=0x%02X pu_when_low=%d pu_when_hi=%d\n",
           orig_ctrl3, rb_ctrl3, pu_when_low, lo_pu);

    write_reg(LSM6DSO_CTRL3_C_REG, orig_ctrl3);
    lsm6dso_clear_wake_int_retry(2);
    if (lvl_active_high) *lvl_active_high = hi;
    if (lvl_active_low)  *lvl_active_low  = lo;
    return true;
}

bool lsm6dso_get_rtw_regs_ex(lsm6dso_rtw_regs_t *out, bool include_latched_src) {
    if (!out || !lsm6dso_detected || !lsm6dso_dev_handle) return false;
    memset(out, 0, sizeof(*out));
    out->has_latched_src = include_latched_src;
    if (include_latched_src) {
        if (read_bytes(LSM6DSO_WAKE_UP_SRC, &out->wake_up_src, 1) != ESP_OK) return false;
        if (read_bytes(LSM6DSO_ALL_INT_SRC, &out->all_int_src, 1) != ESP_OK) return false;
    }
    if (read_bytes(LSM6DSO_TAP_CFG0,    &out->tap_cfg0,    1) != ESP_OK) return false;
    if (read_bytes(LSM6DSO_TAP_CFG2,    &out->tap_cfg2,    1) != ESP_OK) return false;
    if (read_bytes(LSM6DSO_WAKE_UP_THS, &out->wake_up_ths, 1) != ESP_OK) return false;
    if (read_bytes(LSM6DSO_WAKE_UP_DUR, &out->wake_up_dur, 1) != ESP_OK) return false;
    if (read_bytes(LSM6DSO_MD1_CFG,     &out->md1_cfg,     1) != ESP_OK) return false;
    if (read_bytes(LSM6DSO_MD2_CFG,     &out->md2_cfg,     1) != ESP_OK) return false;
    return true;
}

bool lsm6dso_get_rtw_regs(lsm6dso_rtw_regs_t *out) {
    /* Non-destructive by default so diagnostics do not clear latched wake flags. */
    return lsm6dso_get_rtw_regs_ex(out, false);
}

bool lsm6dso_is_detected(void) {
    return lsm6dso_detected;
}

bool lsm6dso_is_healthy(void) {
    return lsm6dso_detected && (s_diag.status == LSM6DSO_ST_OK);
}

uint8_t lsm6dso_get_address(void) {
    return lsm6dso_addr;
}

void lsm6dso_get_diag(lsm6dso_diag_t *out) {
    if (out) *out = s_diag;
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
