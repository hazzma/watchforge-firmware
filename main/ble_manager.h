#ifndef BLE_MANAGER_H
#define BLE_MANAGER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*ble_time_sync_cb_t)(uint32_t epoch_sec, int16_t timezone_offset_min);
typedef void (*ble_notif_cb_t)(const char *sender, const char *message);
typedef void (*ble_call_cb_t)(const char *caller, bool incoming);
typedef void (*ble_wifi_prov_cb_t)(const char *ssid, const char *password);
typedef void (*ble_device_scanned_cb_t)(const char *name, const char *addr_str, int8_t rssi);
typedef void (*ble_find_watch_cb_t)(bool ring);
typedef void (*ble_media_cb_t)(const char *title, const char *artist, bool playing);
typedef void (*ble_weather_cb_t)(int16_t temp_c);

/**
 * @brief Initialize BLE subsystem (NimBLE 5.0) and register GATT services
 */
esp_err_t ble_manager_init(const char *device_name);

/**
 * @brief Start fast advertising for mobile companion app connection
 */
esp_err_t ble_manager_start_advertising(void);
void ble_manager_set_enabled(bool en);
bool ble_manager_is_enabled(void);
void ble_manager_set_pairing_mode(void);
void ble_manager_set_screen_state(bool active);
void ble_manager_get_conn_info(bool *connected, uint16_t *itvl_units, uint16_t *latency, uint16_t *sup_timeout_10ms);

/**
 * @brief Check if phone companion app is currently connected
 */
bool ble_manager_is_connected(void);

/**
 * @brief Send live telemetry stream (Notify characteristic to phone)
 */
esp_err_t ble_manager_send_telemetry(uint16_t bpm, uint8_t spo2, uint32_t steps, float batt_pct);
void ble_manager_update_telemetry(uint16_t bpm, uint8_t spo2, uint32_t steps, float batt_pct);
esp_err_t ble_manager_send_cmd(const char *cmd);

/**
 * @brief Scan for nearby BLE devices (e.g. for Bluetooth Settings page)
 */
esp_err_t ble_manager_start_scan(uint32_t duration_ms);

/**
 * @brief Register callback for time synchronization from phone
 */
void ble_manager_set_time_sync_cb(ble_time_sync_cb_t cb);

/**
 * @brief Register callback for incoming notifications
 */
void ble_manager_set_notif_cb(ble_notif_cb_t cb);

/**
 * @brief Register callback for incoming calls
 */
void ble_manager_set_call_cb(ble_call_cb_t cb);

/**
 * @brief Register callback for Wi-Fi provisioning credentials from phone
 */
void ble_manager_set_wifi_prov_cb(ble_wifi_prov_cb_t cb);

/**
 * @brief Register callback for nearby scanned devices
 */
void ble_manager_set_device_scanned_cb(ble_device_scanned_cb_t cb);
void ble_manager_set_find_watch_cb(ble_find_watch_cb_t cb);
void ble_manager_set_media_cb(ble_media_cb_t cb);
void ble_manager_set_weather_cb(ble_weather_cb_t cb);

#ifdef __cplusplus
}
#endif

#endif // BLE_MANAGER_H
