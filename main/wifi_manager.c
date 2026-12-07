#include "wifi_manager.h"
#include <string.h>
#include <stdio.h>
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

static const char *TAG = "WIFI_MGR";

static wifi_mgr_state_t s_state = WIFI_MGR_IDLE;
static bool s_wifi_initialized = false;
static esp_netif_t *s_sta_netif = NULL;
static SemaphoreHandle_t s_wifi_mutex = NULL;

static wifi_scanned_ap_t s_scanned_aps[WIFI_MAX_SCAN_APS];
static uint16_t s_scanned_count = 0;
static char s_current_ip[16] = "0.0.0.0";

static wifi_scan_done_cb_t s_scan_cb = NULL;
static wifi_status_cb_t s_status_cb = NULL;

static void wifi_event_handler(void* arg, esp_event_base_t event_base,
                               int32_t event_id, void* event_data) {
    if (event_base == WIFI_EVENT) {
        switch (event_id) {
            case WIFI_EVENT_STA_START:
                ESP_LOGI(TAG, "Wi-Fi Station started");
                break;

            case WIFI_EVENT_SCAN_DONE: {
                uint16_t ap_count = 0;
                esp_wifi_scan_get_ap_num(&ap_count);
                if (ap_count > WIFI_MAX_SCAN_APS) {
                    ap_count = WIFI_MAX_SCAN_APS;
                }

                wifi_ap_record_t *raw_records = malloc(sizeof(wifi_ap_record_t) * ap_count);
                if (raw_records) {
                    esp_wifi_scan_get_ap_records(&ap_count, raw_records);

                    if (xSemaphoreTake(s_wifi_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                        s_scanned_count = ap_count;
                        for (uint16_t i = 0; i < ap_count; i++) {
                            strncpy(s_scanned_aps[i].ssid, (char *)raw_records[i].ssid, sizeof(s_scanned_aps[i].ssid) - 1);
                            s_scanned_aps[i].ssid[sizeof(s_scanned_aps[i].ssid) - 1] = '\0';
                            s_scanned_aps[i].rssi = raw_records[i].rssi;
                            s_scanned_aps[i].authmode = raw_records[i].authmode;
                            ESP_LOGI(TAG, "  Scanned [%d]: '%s' (RSSI: %d dBm)", i, s_scanned_aps[i].ssid, s_scanned_aps[i].rssi);
                        }
                        if (s_state == WIFI_MGR_SCANNING) {
                            s_state = (strlen(s_current_ip) > 7 && strcmp(s_current_ip, "0.0.0.0") != 0)
                                      ? WIFI_MGR_CONNECTED : WIFI_MGR_IDLE;
                        }
                        xSemaphoreGive(s_wifi_mutex);
                    }
                    free(raw_records);

                    if (s_scan_cb) {
                        s_scan_cb(s_scanned_count, s_scanned_aps);
                    }
                } else {
                    if (s_state == WIFI_MGR_SCANNING) s_state = WIFI_MGR_IDLE;
                }
                ESP_LOGI(TAG, "Fast scan finished. Found %u APs", ap_count);
                break;
            }

            case WIFI_EVENT_STA_CONNECTED:
                ESP_LOGI(TAG, "Wi-Fi Connected to AP, acquiring IP...");
                break;

            case WIFI_EVENT_STA_DISCONNECTED:
                ESP_LOGW(TAG, "Wi-Fi Disconnected from AP");
                if (xSemaphoreTake(s_wifi_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                    s_state = WIFI_MGR_IDLE;
                    strcpy(s_current_ip, "0.0.0.0");
                    xSemaphoreGive(s_wifi_mutex);
                }
                if (s_status_cb) {
                    s_status_cb(WIFI_MGR_IDLE, s_current_ip);
                }
                break;

            default:
                break;
        }
    } else if (event_base == IP_EVENT) {
        if (event_id == IP_EVENT_STA_GOT_IP) {
            ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
            snprintf(s_current_ip, sizeof(s_current_ip), IPSTR, IP2STR(&event->ip_info.ip));
            ESP_LOGI(TAG, "Acquired IP address: %s", s_current_ip);
            if (xSemaphoreTake(s_wifi_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                s_state = WIFI_MGR_CONNECTED;
                xSemaphoreGive(s_wifi_mutex);
            }
            if (s_status_cb) {
                s_status_cb(WIFI_MGR_CONNECTED, s_current_ip);
            }
        }
    }
}

esp_err_t wifi_manager_init(void) {
    if (!s_wifi_mutex) {
        s_wifi_mutex = xSemaphoreCreateMutex();
    }

    esp_err_t ret = esp_netif_init();
    if (ret != ESP_OK && ret != ESP_ERR_INVALID_STATE) {
        return ret;
    }

    ret = esp_event_loop_create_default();
    if (ret != ESP_OK && ret != ESP_ERR_INVALID_STATE) {
        return ret;
    }

    s_sta_netif = esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ret = esp_wifi_init(&cfg);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "esp_wifi_init failed: %s", esp_err_to_name(ret));
        return ret;
    }

    esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL, NULL);
    esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL, NULL);

    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_start();

    s_state = WIFI_MGR_IDLE;
    s_wifi_initialized = true;
    ESP_LOGI(TAG, "Wi-Fi Manager initialized in Station mode");
    return ESP_OK;
}

bool wifi_manager_is_initialized(void) {
    return s_wifi_initialized;
}

esp_err_t wifi_manager_deinit(void) {
    if (!s_wifi_initialized) return ESP_OK;
    esp_wifi_stop();
    esp_wifi_deinit();
    s_wifi_initialized = false;
    s_state = WIFI_MGR_IDLE;
    return ESP_OK;
}

esp_err_t wifi_manager_start_scan(void) {
    if (xSemaphoreTake(s_wifi_mutex, pdMS_TO_TICKS(10)) != pdTRUE) {
        return ESP_ERR_TIMEOUT;
    }

    // Critical constraint: Cannot scan while connection is currently being established!
    if (s_state == WIFI_MGR_CONNECTING) {
        ESP_LOGW(TAG, "Scan request rejected: Wi-Fi connection handshake is currently active!");
        xSemaphoreGive(s_wifi_mutex);
        return ESP_ERR_INVALID_STATE;
    }

    if (s_state == WIFI_MGR_SCANNING) {
        ESP_LOGI(TAG, "Scan is already in progress");
        xSemaphoreGive(s_wifi_mutex);
        return ESP_OK;
    }

    s_state = WIFI_MGR_SCANNING;
    xSemaphoreGive(s_wifi_mutex);

    // Fast Active Scan Configuration (Default parameters for BLE coexistence):
    wifi_scan_config_t scan_config = {
        .ssid = NULL,
        .bssid = NULL,
        .channel = 0,
        .show_hidden = false,
        .scan_type = WIFI_SCAN_TYPE_ACTIVE,
        .scan_time = {
            .active = { .min = 0, .max = 0 }, // 0 selects default safe timing for BLE coexistence
            .passive = 0
        }
    };

    // Non-blocking asynchronous start
    esp_err_t err = esp_wifi_scan_start(&scan_config, false);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to start fast Wi-Fi scan: %s", esp_err_to_name(err));
        if (xSemaphoreTake(s_wifi_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
            s_state = WIFI_MGR_IDLE;
            xSemaphoreGive(s_wifi_mutex);
        }
        return err;
    }

    ESP_LOGI(TAG, "Fast asynchronous Wi-Fi scan initiated...");
    return ESP_OK;
}

void wifi_manager_set_scan_cb(wifi_scan_done_cb_t cb) {
    s_scan_cb = cb;
}

void wifi_manager_set_status_cb(wifi_status_cb_t cb) {
    s_status_cb = cb;
}

esp_err_t wifi_manager_connect(const char *ssid, const char *password) {
    if (!ssid || strlen(ssid) == 0) {
        return ESP_ERR_INVALID_ARG;
    }

    if (xSemaphoreTake(s_wifi_mutex, pdMS_TO_TICKS(10)) != pdTRUE) {
        return ESP_ERR_TIMEOUT;
    }

    // If currently scanning, abort scan immediately to establish connection without delay!
    if (s_state == WIFI_MGR_SCANNING) {
        esp_wifi_scan_stop();
        ESP_LOGI(TAG, "Active scan aborted to prioritize incoming connection request");
    }

    s_state = WIFI_MGR_CONNECTING;
    xSemaphoreGive(s_wifi_mutex);

    wifi_config_t wifi_cfg;
    memset(&wifi_cfg, 0, sizeof(wifi_cfg));
    strncpy((char *)wifi_cfg.sta.ssid, ssid, sizeof(wifi_cfg.sta.ssid) - 1);
    if (password && strlen(password) > 0) {
        strncpy((char *)wifi_cfg.sta.password, password, sizeof(wifi_cfg.sta.password) - 1);
        wifi_cfg.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;
    } else {
        wifi_cfg.sta.threshold.authmode = WIFI_AUTH_OPEN;
    }
    wifi_cfg.sta.pmf_cfg.capable = true;
    wifi_cfg.sta.pmf_cfg.required = false;

    esp_wifi_set_config(WIFI_IF_STA, &wifi_cfg);
    esp_err_t err = esp_wifi_connect();
    ESP_LOGI(TAG, "Initiating connection to '%s'...", ssid);
    return err;
}

esp_err_t wifi_manager_disconnect(void) {
    return esp_wifi_disconnect();
}

wifi_mgr_state_t wifi_manager_get_state(void) {
    return s_state;
}

uint16_t wifi_manager_get_cached_aps(wifi_scanned_ap_t *dest, uint16_t max_count) {
    if (!dest || max_count == 0) return 0;
    uint16_t count = 0;
    if (xSemaphoreTake(s_wifi_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        count = (s_scanned_count < max_count) ? s_scanned_count : max_count;
        memcpy(dest, s_scanned_aps, sizeof(wifi_scanned_ap_t) * count);
        xSemaphoreGive(s_wifi_mutex);
    }
    return count;
}

const char* wifi_manager_get_ip(void) {
    return s_current_ip;
}
