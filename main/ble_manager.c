#include "ble_manager.h"
#include "diag_cli.h"
#include "esp_timer.h"
#include <string.h>
#include <stdio.h>
#include "esp_log.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"
#include "host/util/util.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"

static const char *TAG = "BLE_MGR";

// Custom 16-bit UUIDs for WatchForge
// Service: 0xFFE0
// Char 1 (Telemetry Notify): 0xFFE1
// Char 2 (Time Sync Write):  0xFFE2
// Char 3 (Notif / Call):     0xFFE3
// Char 4 (Wi-Fi Prov):       0xFFE4
static const ble_uuid16_t svc_uuid = BLE_UUID16_INIT(0xFFE0);
static const ble_uuid16_t chr_telemetry_uuid = BLE_UUID16_INIT(0xFFE1);
static const ble_uuid16_t chr_time_uuid = BLE_UUID16_INIT(0xFFE2);
static const ble_uuid16_t chr_notif_uuid = BLE_UUID16_INIT(0xFFE3);
static const ble_uuid16_t chr_wifi_uuid = BLE_UUID16_INIT(0xFFE4);

static uint16_t s_telemetry_val_handle = 0;
static uint16_t s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
static char s_device_name[32] = "WatchForge-S3";
static bool s_screen_active = true;
static bool s_fast_adv = true;
static esp_timer_handle_t s_adv_slow_timer = NULL;
static uint16_t s_neg_itvl = 0;
static uint16_t s_neg_latency = 0;
static uint16_t s_neg_sup_timeout = 0;
static bool s_is_advertising = false;
static uint32_t s_conn_count = 0;
static uint32_t s_disc_count = 0;
static uint32_t s_upd_fail_count = 0;
static int s_last_upd_status = 0;

static ble_time_sync_cb_t s_time_cb = NULL;
static ble_notif_cb_t s_notif_cb = NULL;
static ble_call_cb_t s_call_cb = NULL;
static ble_call_ex_cb_t s_call_ex_cb = NULL;
static ble_wifi_prov_cb_t s_wifi_cb = NULL;
static ble_device_scanned_cb_t s_scan_dev_cb = NULL;
static ble_find_watch_cb_t s_find_watch_cb = NULL;
static ble_media_cb_t s_media_cb = NULL;
static ble_media_ex_cb_t s_media_ex_cb = NULL;
static ble_notif_v2_cb_t s_notif_v2_cb = NULL;
static ble_notif_remove_cb_t s_notif_remove_cb = NULL;
static ble_reply_result_cb_t s_reply_result_cb = NULL;
static ble_art_line_cb_t s_art_line_cb = NULL;
static ble_media_list_cb_t s_media_list_cb = NULL;
static ble_media_list_ex_cb_t s_media_list_ex_cb = NULL;
static ble_media_page_cb_t s_media_page_cb = NULL;
static ble_playlist_list_cb_t s_playlist_list_cb = NULL;
static ble_weather_cb_t s_weather_cb = NULL;
static ble_vol_cb_t s_vol_cb = NULL;
static ble_cam_state_cb_t s_cam_state_cb = NULL;
static bool s_ble_enabled = true;
static uint8_t s_last_telemetry[8] = {0};

static int gatt_svr_chr_access(uint16_t conn_handle, uint16_t attr_handle,
                               struct ble_gatt_access_ctxt *ctxt, void *arg);

static const struct ble_gatt_svc_def gatt_svr_svcs[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &svc_uuid.u,
        .characteristics = (struct ble_gatt_chr_def[]) {
            {
                // Telemetry Characteristic (Notify / Read)
                .uuid = &chr_telemetry_uuid.u,
                .access_cb = gatt_svr_chr_access,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_telemetry_val_handle,
            },
            {
                // Time Sync Characteristic (Write / Read)
                .uuid = &chr_time_uuid.u,
                .access_cb = gatt_svr_chr_access,
                .flags = BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_READ,
            },
            {
                // Notification & In-Call Alerts (Write)
                .uuid = &chr_notif_uuid.u,
                .access_cb = gatt_svr_chr_access,
                .flags = BLE_GATT_CHR_F_WRITE,
            },
            {
                // Wi-Fi Provisioning (Write)
                .uuid = &chr_wifi_uuid.u,
                .access_cb = gatt_svr_chr_access,
                .flags = BLE_GATT_CHR_F_WRITE,
            },
            {
                0, // End of characteristics
            }
        },
    },
    {
        0, // End of services
    },
};

static int gatt_svr_chr_access(uint16_t conn_handle, uint16_t attr_handle,
                               struct ble_gatt_access_ctxt *ctxt, void *arg) {
    uint16_t uuid16 = ble_uuid_u16(ctxt->chr->uuid);

    switch (uuid16) {
        case 0xFFE1: // Telemetry read
            if (ctxt->op == BLE_GATT_ACCESS_OP_READ_CHR) {
                os_mbuf_append(ctxt->om, s_last_telemetry, sizeof(s_last_telemetry));
                return 0;
            }
            break;

        case 0xFFE2: // Time sync
            if (ctxt->op == BLE_GATT_ACCESS_OP_WRITE_CHR) {
                uint16_t len = OS_MBUF_PKTLEN(ctxt->om);
                uint8_t buf[16] = {0};
                os_mbuf_copydata(ctxt->om, 0, len < 16 ? len : 15, buf);

                // Payload format: 4 bytes Unix timestamp (little-endian) + 2 bytes timezone offset
                if (len >= 4) {
                    uint32_t epoch = (uint32_t)(buf[0] | (buf[1] << 8) | (buf[2] << 16) | (buf[3] << 24));
                    int16_t tz = 0;
                    if (len >= 6) {
                        tz = (int16_t)(buf[4] | (buf[5] << 8));
                    }
                    ESP_LOGI(TAG, "BLE Time sync received: epoch=%lu, tz=%d min", (unsigned long)epoch, tz);
                    if (s_time_cb) {
                        s_time_cb(epoch, tz);
                    }
                }
                return 0;
            }
            break;

        case 0xFFE3: // Notification / Call Alert / Find Watch / Media / Reply
            if (ctxt->op == BLE_GATT_ACCESS_OP_WRITE_CHR) {
                uint16_t len = OS_MBUF_PKTLEN(ctxt->om);
                char str_buf[256] = {0};
                uint16_t cpy = (len < sizeof(str_buf) - 1) ? len : (uint16_t)(sizeof(str_buf) - 1);
                os_mbuf_copydata(ctxt->om, 0, cpy, str_buf);
                str_buf[cpy] = '\0';

                if (strncmp(str_buf, "CMD|FIND_WATCH|", 15) == 0) {
                    bool ring = (str_buf[15] == '1');
                    if (s_find_watch_cb) s_find_watch_cb(ring);
                } else if (strncmp(str_buf, "MEDIA|", 6) == 0) {
                    // Format: MEDIA|<title>|<artist>|<0|1>[|<pos_s>|<dur_s>]
                    char *t = str_buf + 6;
                    char *sep1 = strchr(t, '|');
                    if (sep1) {
                        *sep1 = '\0';
                        char *a = sep1 + 1;
                        char *sep2 = strchr(a, '|');
                        bool playing = false;
                        uint32_t pos_s = 0;
                        uint32_t dur_s = 0;
                        if (sep2) {
                            *sep2 = '\0';
                            char *p = sep2 + 1;
                            playing = (*p == '1');
                            char *sep3 = strchr(p, '|');
                            if (sep3) {
                                *sep3 = '\0';
                                char *pos_str = sep3 + 1;
                                char *sep4 = strchr(pos_str, '|');
                                if (sep4) {
                                    *sep4 = '\0';
                                    pos_s = (uint32_t)strtoul(pos_str, NULL, 10);
                                    dur_s = (uint32_t)strtoul(sep4 + 1, NULL, 10);
                                } else {
                                    pos_s = (uint32_t)strtoul(pos_str, NULL, 10);
                                }
                            }
                        }
                        if (s_media_ex_cb) {
                            s_media_ex_cb(t, a, playing, pos_s, dur_s);
                        } else if (s_media_cb) {
                            s_media_cb(t, a, playing);
                        }
                    }
                } else if (strncmp(str_buf, "NTF|", 4) == 0) {
                    // Format: NTF|<id>|<app>|<title>|<body>|<reply(0/1)>
                    char *p_id = str_buf + 4;
                    char *s1 = strchr(p_id, '|');
                    char *s2 = s1 ? strchr(s1 + 1, '|') : NULL;
                    char *s3 = s2 ? strchr(s2 + 1, '|') : NULL;
                    char *s4 = s3 ? strchr(s3 + 1, '|') : NULL;
                    if (s1 && s2 && s3 && s4) {
                        *s1 = '\0';
                        *s2 = '\0';
                        *s3 = '\0';
                        *s4 = '\0';
                        uint32_t id = (uint32_t)strtoul(p_id, NULL, 10);
                        const char *app = s1 + 1;
                        const char *title = s2 + 1;
                        const char *body = s3 + 1;
                        bool can_reply = (*(s4 + 1) == '1');
                        if (s_notif_v2_cb) {
                            s_notif_v2_cb(id, app, title, body, can_reply);
                        } else if (s_notif_cb) {
                            s_notif_cb(title, body);
                        }
                    }
                } else if (strncmp(str_buf, "NTFX|", 5) == 0) {
                    uint32_t id = (uint32_t)strtoul(str_buf + 5, NULL, 10);
                    if (s_notif_remove_cb) s_notif_remove_cb(id);
                } else if (strncmp(str_buf, "REPLYOK|", 8) == 0) {
                    uint32_t id = (uint32_t)strtoul(str_buf + 8, NULL, 10);
                    if (s_reply_result_cb) s_reply_result_cb(id, true);
                } else if (strncmp(str_buf, "REPLYFAIL|", 10) == 0) {
                    uint32_t id = (uint32_t)strtoul(str_buf + 10, NULL, 10);
                    if (s_reply_result_cb) s_reply_result_cb(id, false);
                } else if (strncmp(str_buf, "ART_START|", 10) == 0 ||
                           strncmp(str_buf, "ART_CHUNK|", 10) == 0 ||
                           strcmp(str_buf, "ART_END") == 0) {
                    if (s_art_line_cb) s_art_line_cb(str_buf);
                } else if (strncmp(str_buf, "MEDIA_PL_LIST|", 14) == 0) {
                    // Format: MEDIA_PL_LIST|<total>|<idx>|<playlistId>|<title>|<trackCount>
                    char *p_tot = str_buf + 14;
                    char *s1 = strchr(p_tot, '|');
                    char *s2 = s1 ? strchr(s1 + 1, '|') : NULL;
                    char *s3 = s2 ? strchr(s2 + 1, '|') : NULL;
                    char *s4 = s3 ? strchr(s3 + 1, '|') : NULL;
                    if (s1 && s2 && s3 && s4) {
                        *s1 = '\0'; *s2 = '\0'; *s3 = '\0'; *s4 = '\0';
                        uint8_t total = (uint8_t)atoi(p_tot);
                        uint8_t idx = (uint8_t)atoi(s1 + 1);
                        if (s_playlist_list_cb) s_playlist_list_cb(total, idx, s2 + 1, s3 + 1, s4 + 1);
                    }
                } else if (strncmp(str_buf, "MEDIA_PAGE|", 11) == 0) {
                    // Format: MEDIA_PAGE|<gen>|<hasPrev>|<hasMore>|<count>
                    char *p0 = str_buf + 11;
                    char *s1 = strchr(p0, '|');
                    char *s2 = s1 ? strchr(s1 + 1, '|') : NULL;
                    char *s3 = s2 ? strchr(s2 + 1, '|') : NULL;
                    if (s1 && s2 && s3) {
                        *s1 = '\0'; *s2 = '\0'; *s3 = '\0';
                        uint32_t gen = (uint32_t)strtoul(p0, NULL, 10);
                        bool has_prev = (atoi(s1 + 1) != 0);
                        bool has_more = (atoi(s2 + 1) != 0);
                        uint8_t count = (uint8_t)atoi(s3 + 1);
                        if (s_media_page_cb) s_media_page_cb(gen, has_prev, has_more, count);
                    }
                } else if (strncmp(str_buf, "MEDIA_LIST|", 11) == 0) {
                    // Format: MEDIA_LIST|<gen>|<total>|<idx>|<videoId>|<title>|<artist>
                    // (also supports legacy 5-field MEDIA_LIST|<total>|<idx>|<videoId>|<title>|<artist>)
                    char *p0 = str_buf + 11;
                    char *s1 = strchr(p0, '|');
                    char *s2 = s1 ? strchr(s1 + 1, '|') : NULL;
                    char *s3 = s2 ? strchr(s2 + 1, '|') : NULL;
                    char *s4 = s3 ? strchr(s3 + 1, '|') : NULL;
                    char *s5 = s4 ? strchr(s4 + 1, '|') : NULL;
                    if (s1 && s2 && s3 && s4 && s5) {
                        *s1 = '\0'; *s2 = '\0'; *s3 = '\0'; *s4 = '\0'; *s5 = '\0';
                        uint32_t gen = (uint32_t)strtoul(p0, NULL, 10);
                        uint8_t total = (uint8_t)atoi(s1 + 1);
                        uint8_t idx = (uint8_t)atoi(s2 + 1);
                        if (s_media_list_ex_cb) s_media_list_ex_cb(gen, total, idx, s3 + 1, s4 + 1, s5 + 1);
                        else if (s_media_list_cb) s_media_list_cb(total, idx, s3 + 1, s4 + 1, s5 + 1);
                    } else if (s1 && s2 && s3 && s4) {
                        *s1 = '\0'; *s2 = '\0'; *s3 = '\0'; *s4 = '\0';
                        uint8_t total = (uint8_t)atoi(p0);
                        uint8_t idx = (uint8_t)atoi(s1 + 1);
                        if (s_media_list_ex_cb) s_media_list_ex_cb(0, total, idx, s2 + 1, s3 + 1, s4 + 1);
                        else if (s_media_list_cb) s_media_list_cb(total, idx, s2 + 1, s3 + 1, s4 + 1);
                    }
                } else if (strncmp(str_buf, "CAM_STATE|", 10) == 0) {
                    if (s_cam_state_cb) s_cam_state_cb(str_buf + 10);
                } else if (strncmp(str_buf, "WX|", 3) == 0) {
                    int16_t tc = (int16_t)atoi(str_buf + 3);
                    if (s_weather_cb) s_weather_cb(tc);
                } else if (strncmp(str_buf, "VOL|", 4) == 0) {
                    int vp = atoi(str_buf + 4);
                    if (vp < 0) vp = 0;
                    if (vp > 100) vp = 100;
                    if (s_vol_cb) s_vol_cb((uint8_t)vp);
                } else if (strncmp(str_buf, "CALL_INCOMING|", 14) == 0) {
                    char *app = str_buf + 14;
                    char *sep = strchr(app, '|');
                    const char *caller = "Unknown";
                    if (sep) {
                        *sep = '\0';
                        if (*(sep + 1) != '\0') caller = sep + 1;
                    } else {
                        caller = (*app != '\0') ? app : "Unknown";
                        app = "Phone";
                    }
                    if (s_call_ex_cb) s_call_ex_cb(app, caller, true);
                    else if (s_call_cb) s_call_cb(caller, true);
                } else if (strcmp(str_buf, "CALL_ENDED") == 0) {
                    if (s_call_ex_cb) s_call_ex_cb("", "", false);
                    else if (s_call_cb) s_call_cb("", false);
                } else if (strncmp(str_buf, "CALL:", 5) == 0) {
                    if (s_call_ex_cb) s_call_ex_cb("Phone", str_buf + 5, true);
                    else if (s_call_cb) s_call_cb(str_buf + 5, true);
                } else if (strncmp(str_buf, "MSG:", 4) == 0) {
                    char *sep = strchr(str_buf + 4, '|');
                    if (sep) {
                        *sep = '\0';
                        if (s_notif_cb) s_notif_cb(str_buf + 4, sep + 1);
                    } else {
                        if (s_notif_cb) s_notif_cb("Notice", str_buf + 4);
                    }
                } else {
                    // Legacy "<app>|<title>|<body>"
                    char *sep1 = strchr(str_buf, '|');
                    if (sep1) {
                        *sep1 = '\0';
                        if (s_notif_cb) s_notif_cb(str_buf, sep1 + 1);
                    } else {
                        if (s_notif_cb) s_notif_cb("Notice", str_buf);
                    }
                }
                return 0;
            }
            break;

        case 0xFFE4: // Wi-Fi Provisioning
            if (ctxt->op == BLE_GATT_ACCESS_OP_WRITE_CHR) {
                uint16_t len = OS_MBUF_PKTLEN(ctxt->om);
                char cred_buf[96] = {0};
                os_mbuf_copydata(ctxt->om, 0, len < 95 ? len : 95, cred_buf);

                // Protocol: "<SSID>|<PASSWORD>"
                char *sep = strchr(cred_buf, '|');
                if (sep) {
                    *sep = '\0';
                    const char *ssid = cred_buf;
                    const char *pass = sep + 1;
                    ESP_LOGI(TAG, "BLE Wi-Fi provisioning credentials received for SSID: '%s'", ssid);
                    if (s_wifi_cb) s_wifi_cb(ssid, pass);
                }
                return 0;
            }
            break;

        default:
            break;
    }
    return BLE_ATT_ERR_UNLIKELY;
}

static int ble_gap_event(struct ble_gap_event *event, void *arg);

static void ble_advertise_mode(bool fast);

static void adv_slow_timer_cb(void *arg) {
    (void)arg;
    if (s_conn_handle == BLE_HS_CONN_HANDLE_NONE && s_fast_adv) {
        s_fast_adv = false;
        ble_gap_adv_stop();
        ble_advertise_mode(false);
    }
}

static void ble_advertise_mode(bool fast) {
    if (!s_ble_enabled) return;
    struct ble_gap_adv_params adv_params;
    struct ble_hs_adv_fields fields;
    int rc;

    memset(&fields, 0, sizeof(fields));
    fields.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;
    fields.name = (uint8_t *)s_device_name;
    fields.name_len = strlen(s_device_name);
    fields.name_is_complete = 1;

    rc = ble_gap_adv_set_fields(&fields);
    if (rc != 0) {
        ESP_LOGE(TAG, "Failed to set advertising data; rc=%d", rc);
        return;
    }

    memset(&adv_params, 0, sizeof(adv_params));
    adv_params.conn_mode = BLE_GAP_CONN_MODE_UND;
    adv_params.disc_mode = BLE_GAP_DISC_MODE_GEN;
    if (fast) {
        // 100 ms fast advertising (160 * 0.625ms)
        adv_params.itvl_min = 160;
        adv_params.itvl_max = 160;
    } else {
        // 1000-1500 ms slow advertising (1600..2400 * 0.625ms)
        adv_params.itvl_min = 1600;
        adv_params.itvl_max = 2400;
    }

    rc = ble_gap_adv_start(BLE_OWN_ADDR_PUBLIC, NULL, BLE_HS_FOREVER,
                           &adv_params, ble_gap_event, NULL);
    if (rc != 0) {
        s_is_advertising = false;
        ESP_LOGE(TAG, "Failed to start advertising; rc=%d", rc);
    } else {
        s_is_advertising = true;
        diag_ram_log("BLE ADV started (%s)", fast ? "100ms fast" : "1000-1500ms slow");
        if (fast && s_adv_slow_timer) {
            esp_timer_stop(s_adv_slow_timer);
            esp_timer_start_once(s_adv_slow_timer, 30000000ULL); // 30s
        }
    }
}

static void ble_advertise(void) {
    if (!s_ble_enabled) return;
    s_fast_adv = true;
    ble_advertise_mode(true);
}

static void ble_apply_conn_params(bool active) {
    if (s_conn_handle == BLE_HS_CONN_HANDLE_NONE) return;
    struct ble_gap_upd_params params = {0};
    if (active) {
        // 30-50 ms, latency 0
        params.itvl_min = 24;
        params.itvl_max = 40;
        params.latency  = 0;
        params.supervision_timeout = 400; // 4.0s
    } else {
        // 200 ms, latency 4, supervision timeout 6.0s (> (1+4)*200*2 = 2000ms)
        params.itvl_min = 160;
        params.itvl_max = 160;
        params.latency  = 4;
        params.supervision_timeout = 600; // 6.0s
    }
    int rc = ble_gap_update_params(s_conn_handle, &params);
    if (rc != 0 && rc != BLE_HS_EALREADY) {
        s_upd_fail_count++;
        s_last_upd_status = rc;
        diag_ram_log("BLE update_params(%s) rc=%d", active ? "ACTIVE" : "OFF", rc);
    }
}

static int ble_gap_event(struct ble_gap_event *event, void *arg) {
    switch (event->type) {
        case BLE_GAP_EVENT_CONNECT:
            if (event->connect.status == 0) {
                s_conn_handle = event->connect.conn_handle;
                s_is_advertising = false;
                s_conn_count++;
                struct ble_gap_conn_desc desc;
                if (ble_gap_conn_find(s_conn_handle, &desc) == 0) {
                    s_neg_itvl = desc.conn_itvl;
                    s_neg_latency = desc.conn_latency;
                    s_neg_sup_timeout = desc.supervision_timeout;
                    ESP_LOGW(TAG, "BLE Connected: handle=%d itvl=%.2fms lat=%u to=%ums",
                             s_conn_handle, desc.conn_itvl * 1.25f, desc.conn_latency, desc.supervision_timeout * 10);
                    diag_ram_log("BLE CONN: itvl=%.2fms lat=%u to=%ums",
                                 desc.conn_itvl * 1.25f, desc.conn_latency, desc.supervision_timeout * 10);
                }
                ble_apply_conn_params(s_screen_active);
            } else {
                s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
                ble_advertise_mode(s_fast_adv);
            }
            return 0;

        case BLE_GAP_EVENT_CONN_UPDATE: {
            s_last_upd_status = event->conn_update.status;
            if (event->conn_update.status != 0) s_upd_fail_count++;
            struct ble_gap_conn_desc desc;
            if (ble_gap_conn_find(event->conn_update.conn_handle, &desc) == 0) {
                s_neg_itvl = desc.conn_itvl;
                s_neg_latency = desc.conn_latency;
                s_neg_sup_timeout = desc.supervision_timeout;
                ESP_LOGW(TAG, "BLE CONN_UPDATE status=%d: itvl=%.2fms lat=%u to=%ums",
                         event->conn_update.status,
                         desc.conn_itvl * 1.25f, desc.conn_latency, desc.supervision_timeout * 10);
                diag_ram_log("BLE UPD(st=%d): itvl=%.2fms lat=%u to=%ums",
                             event->conn_update.status,
                             desc.conn_itvl * 1.25f, desc.conn_latency, desc.supervision_timeout * 10);
            }
            return 0;
        }

        case BLE_GAP_EVENT_DISCONNECT:
            ESP_LOGW(TAG, "BLE Disconnected (reason: %d)", event->disconnect.reason);
            diag_ram_log("BLE DISC reason=%d", event->disconnect.reason);
            s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
            s_neg_itvl = s_neg_latency = s_neg_sup_timeout = 0;
            s_disc_count++;
            ble_advertise();
            return 0;

        case BLE_GAP_EVENT_DISC: {
            struct ble_gap_disc_desc *disc = &event->disc;
            char addr_str[18] = {0};
            snprintf(addr_str, sizeof(addr_str), "%02x:%02x:%02x:%02x:%02x:%02x",
                     disc->addr.val[5], disc->addr.val[4], disc->addr.val[3],
                     disc->addr.val[2], disc->addr.val[1], disc->addr.val[0]);

            struct ble_hs_adv_fields fields;
            char dev_name[32] = "BLE Device";
            if (ble_hs_adv_parse_fields(&fields, disc->data, disc->length_data) == 0) {
                if (fields.name_len > 0) {
                    size_t cpy_len = fields.name_len < 31 ? fields.name_len : 31;
                    memcpy(dev_name, fields.name, cpy_len);
                    dev_name[cpy_len] = '\0';
                }
            }
            if (s_scan_dev_cb) {
                s_scan_dev_cb(dev_name, addr_str, disc->rssi);
            }
            return 0;
        }

        default:
            return 0;
    }
}

static void ble_app_on_sync(void) {
    ble_advertise();
}

static void ble_host_task(void *param) {
    ESP_LOGI(TAG, "BLE Host Task running on Core %d", xPortGetCoreID());
    nimble_port_run();
    nimble_port_freertos_deinit();
}

esp_err_t ble_manager_init(const char *device_name) {
    if (device_name) {
        strncpy(s_device_name, device_name, sizeof(s_device_name) - 1);
        s_device_name[sizeof(s_device_name) - 1] = '\0';
    }

    if (!s_adv_slow_timer) {
        const esp_timer_create_args_t adv_args = {
            .callback = adv_slow_timer_cb,
            .name = "ble_adv_slow"
        };
        esp_timer_create(&adv_args, &s_adv_slow_timer);
    }

    esp_err_t ret = nimble_port_init();
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to init NimBLE port: %d", ret);
        return ret;
    }

    ble_svc_gap_init();
    ble_svc_gatt_init();

    ble_svc_gap_device_name_set(s_device_name);

    int rc = ble_gatts_count_cfg(gatt_svr_svcs);
    if (rc != 0) return ESP_FAIL;

    rc = ble_gatts_add_svcs(gatt_svr_svcs);
    if (rc != 0) return ESP_FAIL;

    ble_hs_cfg.sync_cb = ble_app_on_sync;

    // Run host task pinned to Core 0 (Priority 3)
    nimble_port_freertos_init(ble_host_task);

    ESP_LOGI(TAG, "BLE Manager initialized successfully");
    return ESP_OK;
}

esp_err_t ble_manager_start_advertising(void) {
    ble_advertise();
    return ESP_OK;
}

void ble_manager_set_enabled(bool en) {
    s_ble_enabled = en;
    if (!en) {
        if (s_adv_slow_timer) esp_timer_stop(s_adv_slow_timer);
        ble_gap_adv_stop();
        if (s_conn_handle != BLE_HS_CONN_HANDLE_NONE) {
            ble_gap_terminate(s_conn_handle, BLE_ERR_REM_USER_CONN_TERM);
        }
        diag_ram_log("BLE disabled by user");
    } else {
        if (s_conn_handle == BLE_HS_CONN_HANDLE_NONE) {
            ble_advertise();
        }
        diag_ram_log("BLE enabled by user");
    }
}

bool ble_manager_is_enabled(void) {
    return s_ble_enabled;
}

void ble_manager_set_pairing_mode(void) {
    if (!s_ble_enabled) ble_manager_set_enabled(true);
    if (s_conn_handle == BLE_HS_CONN_HANDLE_NONE) {
        ble_gap_adv_stop();
        ble_advertise();
    }
}

void ble_manager_set_screen_state(bool active) {
    s_screen_active = active;
    ble_apply_conn_params(active);
    if (active && s_ble_enabled && s_conn_handle == BLE_HS_CONN_HANDLE_NONE && !s_fast_adv) {
        ble_gap_adv_stop();
        ble_advertise();
    }
}

void ble_manager_get_conn_info(bool *connected, uint16_t *itvl_units, uint16_t *latency, uint16_t *sup_timeout_10ms) {
    if (connected) *connected = (s_conn_handle != BLE_HS_CONN_HANDLE_NONE);
    if (itvl_units) *itvl_units = s_neg_itvl;
    if (latency) *latency = s_neg_latency;
    if (sup_timeout_10ms) *sup_timeout_10ms = s_neg_sup_timeout;
}

void ble_manager_get_diag(ble_diag_t *out) {
    if (!out) return;
    out->enabled = s_ble_enabled;
    out->connected = (s_conn_handle != BLE_HS_CONN_HANDLE_NONE);
    out->advertising = s_is_advertising && (s_conn_handle == BLE_HS_CONN_HANDLE_NONE) && s_ble_enabled;
    out->fast_adv = s_fast_adv;
    out->itvl_units = s_neg_itvl;
    out->latency = s_neg_latency;
    out->sup_timeout_10ms = s_neg_sup_timeout;
    out->conn_count = s_conn_count;
    out->disc_count = s_disc_count;
    out->upd_fail_count = s_upd_fail_count;
    out->last_upd_status = s_last_upd_status;
}

bool ble_manager_is_connected(void) {
    return (s_conn_handle != BLE_HS_CONN_HANDLE_NONE);
}

void ble_manager_update_telemetry(uint16_t bpm, uint8_t spo2, uint32_t steps, float batt_pct) {
    s_last_telemetry[0] = (uint8_t)(bpm & 0xFF);
    s_last_telemetry[1] = (uint8_t)((bpm >> 8) & 0xFF);
    s_last_telemetry[2] = spo2;
    s_last_telemetry[3] = (uint8_t)batt_pct;
    s_last_telemetry[4] = (uint8_t)(steps & 0xFF);
    s_last_telemetry[5] = (uint8_t)((steps >> 8) & 0xFF);
    s_last_telemetry[6] = (uint8_t)((steps >> 16) & 0xFF);
    s_last_telemetry[7] = (uint8_t)((steps >> 24) & 0xFF);
}

esp_err_t ble_manager_send_telemetry(uint16_t bpm, uint8_t spo2, uint32_t steps, float batt_pct) {
    ble_manager_update_telemetry(bpm, spo2, steps, batt_pct);
    if (s_conn_handle == BLE_HS_CONN_HANDLE_NONE) {
        return ESP_ERR_INVALID_STATE;
    }

    struct os_mbuf *om = ble_hs_mbuf_from_flat(s_last_telemetry, sizeof(s_last_telemetry));
    if (om) {
        int rc = ble_gatts_notify_custom(s_conn_handle, s_telemetry_val_handle, om);
        return (rc == 0) ? ESP_OK : ESP_FAIL;
    }
    return ESP_ERR_NO_MEM;
}

esp_err_t ble_manager_send_cmd(const char *cmd) {
    if (!cmd || !cmd[0]) return ESP_ERR_INVALID_ARG;
    if (s_conn_handle == BLE_HS_CONN_HANDLE_NONE) {
        return ESP_ERR_INVALID_STATE;
    }
    struct os_mbuf *om = ble_hs_mbuf_from_flat(cmd, strlen(cmd));
    if (om) {
        int rc = ble_gatts_notify_custom(s_conn_handle, s_telemetry_val_handle, om);
        return (rc == 0) ? ESP_OK : ESP_FAIL;
    }
    return ESP_ERR_NO_MEM;
}

esp_err_t ble_manager_start_scan(uint32_t duration_ms) {
    struct ble_gap_disc_params disc_params;
    memset(&disc_params, 0, sizeof(disc_params));
    disc_params.passive = 0;
    disc_params.itvl = 0x0010;
    disc_params.window = 0x0010;
    disc_params.filter_duplicates = 1;

    int32_t duration_ticks = (int32_t)duration_ms;
    int rc = ble_gap_disc(BLE_OWN_ADDR_PUBLIC, duration_ticks, &disc_params, ble_gap_event, NULL);
    return (rc == 0) ? ESP_OK : ESP_FAIL;
}

void ble_manager_set_time_sync_cb(ble_time_sync_cb_t cb) { s_time_cb = cb; }
void ble_manager_set_notif_cb(ble_notif_cb_t cb) { s_notif_cb = cb; }
void ble_manager_set_call_cb(ble_call_cb_t cb) { s_call_cb = cb; }
void ble_manager_set_call_ex_cb(ble_call_ex_cb_t cb) { s_call_ex_cb = cb; }
void ble_manager_set_wifi_prov_cb(ble_wifi_prov_cb_t cb) { s_wifi_cb = cb; }
void ble_manager_set_device_scanned_cb(ble_device_scanned_cb_t cb) { s_scan_dev_cb = cb; }
void ble_manager_set_find_watch_cb(ble_find_watch_cb_t cb) { s_find_watch_cb = cb; }
void ble_manager_set_media_cb(ble_media_cb_t cb) { s_media_cb = cb; }
void ble_manager_set_media_ex_cb(ble_media_ex_cb_t cb) { s_media_ex_cb = cb; }
void ble_manager_set_notif_v2_cb(ble_notif_v2_cb_t cb) { s_notif_v2_cb = cb; }
void ble_manager_set_notif_remove_cb(ble_notif_remove_cb_t cb) { s_notif_remove_cb = cb; }
void ble_manager_set_reply_result_cb(ble_reply_result_cb_t cb) { s_reply_result_cb = cb; }
void ble_manager_set_art_line_cb(ble_art_line_cb_t cb) { s_art_line_cb = cb; }
void ble_manager_set_media_list_cb(ble_media_list_cb_t cb) { s_media_list_cb = cb; }
void ble_manager_set_media_list_ex_cb(ble_media_list_ex_cb_t cb) { s_media_list_ex_cb = cb; }
void ble_manager_set_media_page_cb(ble_media_page_cb_t cb) { s_media_page_cb = cb; }
void ble_manager_set_playlist_list_cb(ble_playlist_list_cb_t cb) { s_playlist_list_cb = cb; }
void ble_manager_set_weather_cb(ble_weather_cb_t cb) { s_weather_cb = cb; }
void ble_manager_set_vol_cb(ble_vol_cb_t cb) { s_vol_cb = cb; }
void ble_manager_set_cam_state_cb(ble_cam_state_cb_t cb) { s_cam_state_cb = cb; }
