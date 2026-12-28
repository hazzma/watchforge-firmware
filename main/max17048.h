#ifndef MAX17048_H
#define MAX17048_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#define MAX17048_I2C_ADDR 0x36
#define MAX17048_FILTER_MIN_VALID 3

typedef struct {
    uint16_t  vcell_raw;
    uint16_t  soc_raw;
    int16_t   crate_raw;
    esp_err_t vcell_err;
    esp_err_t soc_err;
    esp_err_t crate_err;
    bool      valid;
    float     voltage_v;
    float     soc_pct;
    float     crate_pct_hr;
    int64_t   ts_us;
} max17048_raw_sample_t;

typedef struct {
    bool      detected;
    uint16_t  ver_raw;
    esp_err_t ver_err;
    esp_err_t alert_err;
    bool      last_good_valid;
    float     last_good_v;
    float     last_good_soc;
    int64_t   last_good_ts_us;
    uint32_t  err_count;
    uint32_t  partial_err_count;
    esp_err_t last_err;
    max17048_raw_sample_t last_sample;
} max17048_diag_t;

esp_err_t max17048_init(void);
bool max17048_read(float *voltage, float *soc);
bool max17048_read_raw(max17048_raw_sample_t *out);
bool max17048_read_filtered(float *voltage, float *soc);
esp_err_t max17048_read_crate(float *crate_pct_hr);
esp_err_t max17048_set_alert_threshold(uint8_t pct);
esp_err_t max17048_clear_alert(void);
void max17048_get_diag(max17048_diag_t *out);

#endif // MAX17048_H
