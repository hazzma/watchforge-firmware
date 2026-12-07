#ifndef LSM6DSO_H
#define LSM6DSO_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

typedef struct {
    float accel_x_g;
    float accel_y_g;
    float accel_z_g;
    float gyro_x_dps;
    float gyro_y_dps;
    float gyro_z_dps;
    float temp_c;
} lsm6dso_data_t;

esp_err_t lsm6dso_init(void);
bool lsm6dso_read(lsm6dso_data_t *data);
bool lsm6dso_read_steps(uint16_t *steps);
bool lsm6dso_get_info(uint8_t *who_am_i, uint8_t *ctrl1_xl, uint8_t *ctrl2_g);
void lsm6dso_set_gyro_enabled(bool en);
bool lsm6dso_is_detected(void);
uint8_t lsm6dso_get_address(void);

#endif // LSM6DSO_H
