#ifndef MAX17048_H
#define MAX17048_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#define MAX17048_I2C_ADDR 0x36

esp_err_t max17048_init(void);
bool max17048_read(float *voltage, float *soc);

#endif // MAX17048_H
