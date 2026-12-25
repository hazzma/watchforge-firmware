#ifndef MAX17048_H
#define MAX17048_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#define MAX17048_I2C_ADDR 0x36

esp_err_t max17048_init(void);
bool max17048_read(float *voltage, float *soc);
bool max17048_read_filtered(float *voltage, float *soc);
esp_err_t max17048_read_crate(float *crate_pct_hr);
void max17048_set_alert_threshold(uint8_t pct);
void max17048_clear_alert(void);

#endif // MAX17048_H
