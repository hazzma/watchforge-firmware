#ifndef MOCK_GPIO_H
#define MOCK_GPIO_H
#include <stdint.h>
#include "esp_err.h"
#define GPIO_MODE_OUTPUT 1
#define GPIO_MODE_INPUT 2
#define GPIO_PULLUP_DISABLE 0
#define GPIO_PULLUP_ENABLE 1
#define GPIO_PULLDOWN_DISABLE 0
#define GPIO_INTR_DISABLE 0
#define GPIO_INTR_POSEDGE 1
#define GPIO_DRIVE_CAP_3 3
typedef struct {
    uint64_t pin_bit_mask;
    int mode;
    int pull_up_en;
    int pull_down_en;
    int intr_type;
} gpio_config_t;
esp_err_t gpio_config(const gpio_config_t *cfg);
esp_err_t gpio_set_level(int pin, uint32_t level);
esp_err_t gpio_set_drive_capability(int pin, int cap);
esp_err_t gpio_install_isr_service(int flags);
esp_err_t gpio_isr_handler_add(int pin, void (*fn)(void *), void *arg);
esp_err_t gpio_intr_disable(int pin);
esp_err_t gpio_intr_enable(int pin);
typedef int gpio_num_t;
#define GPIO_PULLDOWN_ONLY 1
#define GPIO_PULLUP_ONLY 2
static inline esp_err_t gpio_hold_dis(int pin) { (void)pin; return ESP_OK; }
static inline esp_err_t gpio_hold_en(int pin) { (void)pin; return ESP_OK; }
static inline esp_err_t gpio_set_pull_mode(gpio_num_t pin, int mode) { (void)pin; (void)mode; return ESP_OK; }
static inline int gpio_get_level(gpio_num_t pin) { (void)pin; return 0; }
#endif
