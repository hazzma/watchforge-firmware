#ifndef PWR_MANAGER_H
#define PWR_MANAGER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PWR_MODE_PERFORMANCE = 0, // 240 MHz - Highest frame rate & instant responsiveness
    PWR_MODE_BALANCED    = 1, // 160 MHz - Smooth 60 FPS with optimal power consumption
    PWR_MODE_ECO         = 2  // 80 MHz  - Battery Saver mode (saves ~60% CPU power)
} pwr_mode_t;

/**
 * @brief Initialize Power Management subsystem
 */
esp_err_t pwr_manager_init(void);

/**
 * @brief Dynamically set CPU frequency mode (Non-blocking, instant)
 *
 * @param mode Target power mode
 * @return ESP_OK on success
 */
esp_err_t pwr_manager_set_mode(pwr_mode_t mode);

/**
 * @brief Get current power mode enum
 */
pwr_mode_t pwr_manager_get_mode(void);

/**
 * @brief Get real measured CPU frequency in MHz (e.g. 80, 160, 240)
 */
uint32_t pwr_manager_get_cpu_freq_mhz(void);

/**
 * @brief Get string description of current power mode
 */
const char* pwr_manager_get_mode_str(void);

#ifdef __cplusplus
}
#endif

#endif // PWR_MANAGER_H
