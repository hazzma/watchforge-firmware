#ifndef MAX30103_H
#define MAX30103_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAX30103_I2C_ADDR 0x57
#define MAX30103_PPG_BUF_LEN 40

typedef enum {
    MAX30103_MEAS_IDLE = 0,
    MAX30103_MEAS_RUNNING,
    MAX30103_MEAS_DONE,
    MAX30103_MEAS_NO_FINGER,
    MAX30103_MEAS_NO_SENSOR
} max30103_meas_state_t;

typedef enum {
    MAX30103_SIG_NO_FINGER = 0,
    MAX30103_SIG_WEAK,
    MAX30103_SIG_GOOD
} max30103_sig_qual_t;

typedef struct {
    max30103_meas_state_t state;
    max30103_sig_qual_t sig_qual;
    uint8_t progress_pct;
    uint8_t rem_sec;
    uint16_t bpm;
    uint8_t spo2;
    int16_t ppg_samples[MAX30103_PPG_BUF_LEN];
    uint8_t ppg_count;
    uint32_t ppg_seq;
} max30103_live_t;

esp_err_t max30103_init(void);
esp_err_t max30103_shutdown(void);
bool max30103_is_present(void);
uint8_t max30103_get_part_id(void);

void max30103_meas_start(bool spo2_mode);
max30103_meas_state_t max30103_meas_tick(uint8_t *progress_pct, uint8_t *rem_sec,
                                         uint16_t *out_bpm, uint8_t *out_spo2);
bool max30103_get_live(max30103_live_t *out);
void max30103_meas_stop(void);

#ifdef __cplusplus
}
#endif

#endif // MAX30103_H
