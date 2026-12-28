#ifndef LSM6DSO_H
#define LSM6DSO_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

typedef enum {
    LSM6DSO_ST_UNINIT = 0,
    LSM6DSO_ST_OK,
    LSM6DSO_ST_ABSENT,
    LSM6DSO_ST_ID_MISMATCH,
    LSM6DSO_ST_MUTEX_TIMEOUT,
    LSM6DSO_ST_I2C_FAIL
} lsm6dso_status_t;

typedef struct {
    float accel_x_g;
    float accel_y_g;
    float accel_z_g;
    float gyro_x_dps;
    float gyro_y_dps;
    float gyro_z_dps;
    float temp_c;
} lsm6dso_data_t;

typedef struct {
    bool    has_latched_src;
    uint8_t wake_up_src;
    uint8_t all_int_src;
    uint8_t tap_cfg0;
    uint8_t tap_cfg2;
    uint8_t wake_up_ths;
    uint8_t wake_up_dur;
    uint8_t md1_cfg;
    uint8_t md2_cfg;
} lsm6dso_rtw_regs_t;

typedef struct {
    lsm6dso_status_t status;
    uint8_t   addr;
    esp_err_t probe_6a_err;
    esp_err_t probe_6b_err;
    esp_err_t add_dev_err;
    uint8_t   who_am_i;
    esp_err_t who_am_i_err;
    bool      chip_supported;
    esp_err_t cfg_err;
    uint8_t   ctrl1_rb;
    uint8_t   ctrl2_rb;
    esp_err_t ctrl1_err;
    esp_err_t ctrl2_err;
    uint8_t   last_off_ctrl2_g;
    bool      last_off_ctrl2_valid;
    esp_err_t last_off_ctrl2_err;
    bool      gyro_off_verified;
} lsm6dso_diag_t;

esp_err_t lsm6dso_init(void);
bool lsm6dso_read(lsm6dso_data_t *data);
bool lsm6dso_read_steps(uint16_t *steps);
bool lsm6dso_reset_steps(void);
bool lsm6dso_get_info(uint8_t *who_am_i, uint8_t *ctrl1_xl, uint8_t *ctrl2_g);
bool lsm6dso_set_gyro_enabled(bool en);
void lsm6dso_set_tilt_wake_enabled(bool en);
bool lsm6dso_clear_tilt_int(void);
bool lsm6dso_clear_wake_int_retry(int max_retries);
bool lsm6dso_get_rtw_regs(lsm6dso_rtw_regs_t *out);
bool lsm6dso_get_rtw_regs_ex(lsm6dso_rtw_regs_t *out, bool include_latched_src);
bool lsm6dso_test_int_pin(int gpio_pin, int *lvl_active_high, int *lvl_active_low);
bool lsm6dso_is_detected(void);
bool lsm6dso_is_healthy(void);
uint8_t lsm6dso_get_address(void);
void lsm6dso_get_diag(lsm6dso_diag_t *out);
const char *lsm6dso_status_str(lsm6dso_status_t st);

#endif // LSM6DSO_H
