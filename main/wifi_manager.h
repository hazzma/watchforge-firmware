#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "esp_wifi_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define WIFI_MAX_SCAN_APS 16

typedef enum {
    WIFI_MGR_IDLE = 0,
    WIFI_MGR_SCANNING,
    WIFI_MGR_CONNECTING,
    WIFI_MGR_CONNECTED
} wifi_mgr_state_t;

typedef struct {
    char ssid[33];
    int8_t rssi;
    uint8_t authmode;
} wifi_scanned_ap_t;

typedef void (*wifi_scan_done_cb_t)(uint16_t count, const wifi_scanned_ap_t *ap_list);
typedef void (*wifi_status_cb_t)(wifi_mgr_state_t state, const char *ip_addr);

/**
 * @brief Initialize Wi-Fi subsystem in Station mode (Non-blocking)
 */
esp_err_t wifi_manager_init(void);
bool wifi_manager_is_initialized(void);
esp_err_t wifi_manager_deinit(void);

/**
 * @brief Start fast asynchronous Wi-Fi scan
 * @note Rejects scan if connection is currently in progress!
 * @return ESP_OK if scan started, ESP_ERR_INVALID_STATE if connecting
 */
esp_err_t wifi_manager_start_scan(void);

/**
 * @brief Register callback when scan completes
 */
void wifi_manager_set_scan_cb(wifi_scan_done_cb_t cb);

/**
 * @brief Register callback for connection status updates
 */
void wifi_manager_set_status_cb(wifi_status_cb_t cb);

/**
 * @brief Connect to Wi-Fi AP asynchronously (Aborts scan if active)
 */
esp_err_t wifi_manager_connect(const char *ssid, const char *password);

/**
 * @brief Disconnect from Wi-Fi
 */
esp_err_t wifi_manager_disconnect(void);

/**
 * @brief Get current Wi-Fi state
 */
wifi_mgr_state_t wifi_manager_get_state(void);

/**
 * @brief Get latest cached AP scan results
 */
uint16_t wifi_manager_get_cached_aps(wifi_scanned_ap_t *dest, uint16_t max_count);

/**
 * @brief Get current connected IP string or "0.0.0.0"
 */
const char* wifi_manager_get_ip(void);

#ifdef __cplusplus
}
#endif

#endif // WIFI_MANAGER_H
