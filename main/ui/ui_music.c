#include "ui_music.h"
#include "ui_helpers.h"
#include "ui_apps.h"
#include "ui_integration.h"
#include "ui.h"
#include "data_model.h"
#include "ble_manager.h"
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "rom/tjpgd.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ART_W               64
#define ART_H               64
#define ART_JPG_MAX_BYTES   4096
#define ART_RGB_BYTES       (ART_W * ART_H * 2)
#define YT_LIST_MAX         25

typedef struct {
    char video_id[20];
    char title[32];
    char artist[28];
} yt_item_t;

typedef struct {
    char playlist_id[44];
    char title[32];
    char track_count[20];
} yt_playlist_t;

// PSRAM-backed media state
static SemaphoreHandle_t s_data_mux = NULL;
static uint8_t *s_jpg_buf = NULL;
static uint16_t *s_rgb_buf = NULL;
static uint8_t *s_jd_work = NULL;
static yt_item_t *s_yt_list = NULL;
static yt_playlist_t *s_yt_pl_list = NULL;

static uint32_t s_jpg_expected = 0;
static uint32_t s_jpg_pos = 0;
static uint16_t s_art_next_seq = 0;
static uint32_t s_art_accent_hex = 0xFF4F00;
static uint32_t s_pending_accent_hex = 0xFF4F00;
static bool s_art_valid = false;
static uint32_t s_art_gen = 0;
static uint32_t s_ui_art_gen = 0xFFFFFFFFU;

static uint8_t s_yt_count = 0;
static uint32_t s_yt_gen = 0;
static uint32_t s_ui_yt_gen = 0xFFFFFFFFU;

static uint8_t s_yt_pl_count = 0;
static uint32_t s_yt_pl_gen = 0;
static uint32_t s_ui_pl_gen = 0xFFFFFFFFU;
static bool s_lib_show_playlists = false;

static uint32_t s_page_gen = 0;
static bool     s_page_has_prev = false;
static bool     s_page_has_more = false;
static bool     s_page_loading = false;
static int64_t  s_page_load_start_us = 0;

static lv_img_dsc_t s_art_dsc = {
    .header.cf = LV_IMG_CF_TRUE_COLOR,
    .header.always_zero = 0,
    .header.reserved = 0,
    .header.w = ART_W,
    .header.h = ART_H,
    .data_size = ART_RGB_BYTES,
    .data = NULL,
};

// Widget w4 objects
static lv_obj_t *s_w4_title = NULL;
static lv_obj_t *s_w4_artist = NULL;
static lv_obj_t *s_w4_bar = NULL;
static lv_obj_t *s_w4_play_i = NULL;

// Now-Playing app objects
static lv_obj_t *s_mu_art_card = NULL;
static lv_obj_t *s_mu_art_img = NULL;
static lv_obj_t *s_mu_art_i = NULL;
static lv_obj_t *s_mu_title = NULL;
static lv_obj_t *s_mu_artist = NULL;
static lv_obj_t *s_mu_bar = NULL;
static lv_obj_t *s_mu_t1 = NULL;
static lv_obj_t *s_mu_t2 = NULL;
static lv_obj_t *s_mu_play_r = NULL;
static lv_obj_t *s_mu_play_i = NULL;

// Library / Search objects
static lv_obj_t *s_lib_list = NULL;
static lv_obj_t *s_lib_status = NULL;
static lv_obj_t *s_kb_ta = NULL;

static lv_timer_t *s_music_timer = NULL;

static void ensure_psram_buffers(void) {
    if (!s_data_mux) s_data_mux = xSemaphoreCreateMutex();
    if (!s_jpg_buf) s_jpg_buf = (uint8_t *)heap_caps_malloc(ART_JPG_MAX_BYTES, MALLOC_CAP_SPIRAM);
    if (!s_rgb_buf) s_rgb_buf = (uint16_t *)heap_caps_calloc(ART_W * ART_H, sizeof(uint16_t), MALLOC_CAP_SPIRAM);
    if (!s_jd_work) s_jd_work = (uint8_t *)heap_caps_malloc(3100, MALLOC_CAP_SPIRAM);
    if (!s_yt_list) s_yt_list = (yt_item_t *)heap_caps_calloc(YT_LIST_MAX, sizeof(yt_item_t), MALLOC_CAP_SPIRAM);
    if (!s_yt_pl_list) s_yt_pl_list = (yt_playlist_t *)heap_caps_calloc(YT_LIST_MAX, sizeof(yt_playlist_t), MALLOC_CAP_SPIRAM);
    if (s_rgb_buf) s_art_dsc.data = (const uint8_t *)s_rgb_buf;
}

static int b64_val(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}

static size_t b64_decode(const char *src, uint8_t *dst, size_t max_dst) {
    size_t out = 0;
    uint32_t acc = 0;
    int bits = 0;
    for (size_t i = 0; src[i] != '\0'; i++) {
        char c = src[i];
        if (c == '=') break;
        int v = b64_val(c);
        if (v < 0) continue;
        acc = (acc << 6) | (uint32_t)v;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            if (out < max_dst) {
                dst[out++] = (uint8_t)((acc >> bits) & 0xFF);
            }
        }
    }
    return out;
}

typedef struct {
    const uint8_t *jpg;
    size_t len;
    size_t pos;
} jd_mem_ctx_t;

static UINT jd_in_func(JDEC *jd, BYTE *buff, UINT nbyte) {
    jd_mem_ctx_t *ctx = (jd_mem_ctx_t *)jd->device;
    size_t rem = (ctx->pos < ctx->len) ? (ctx->len - ctx->pos) : 0;
    UINT cnt = (nbyte < rem) ? nbyte : (UINT)rem;
    if (buff && cnt > 0) memcpy(buff, ctx->jpg + ctx->pos, cnt);
    ctx->pos += cnt;
    return cnt;
}

static UINT jd_out_func(JDEC *jd, void *bitmap, JRECT *rect) {
    (void)jd;
    if (!s_rgb_buf) return 0;
    const uint8_t *src = (const uint8_t *)bitmap;
    for (int y = rect->top; y <= rect->bottom; y++) {
        for (int x = rect->left; x <= rect->right; x++) {
            uint8_t r = src[0];
            uint8_t g = src[1];
            uint8_t b = src[2];
            src += 3;
            if (x >= 0 && x < ART_W && y >= 0 && y < ART_H) {
                uint16_t px = (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
#if LV_COLOR_16_SWAP
                px = (uint16_t)((px >> 8) | (px << 8));
#endif
                s_rgb_buf[y * ART_W + x] = px;
            }
        }
    }
    return 1;
}

static bool decode_art_jpeg_psram(uint32_t jpg_len) {
    if (!s_jpg_buf || !s_rgb_buf || !s_jd_work || jpg_len == 0) return false;
    jd_mem_ctx_t ctx = { .jpg = s_jpg_buf, .len = jpg_len, .pos = 0 };
    JDEC jdec;
    if (jd_prepare(&jdec, jd_in_func, s_jd_work, 3100, &ctx) != JDR_OK) return false;
    uint8_t scale = 0;
    if (jdec.width > ART_W * 2 || jdec.height > ART_H * 2) scale = 1;
    if (jd_decomp(&jdec, jd_out_func, scale) != JDR_OK) return false;
    return true;
}

void ui_music_on_art_line(const char *line) {
    if (!line) return;
    ensure_psram_buffers();
    if (!s_data_mux || !s_jpg_buf) return;
    if (xSemaphoreTake(s_data_mux, pdMS_TO_TICKS(10)) != pdTRUE) return;

    if (strncmp(line, "ART_START|", 10) == 0) {
        const char *p_sz = line + 10;
        const char *sep = strchr(p_sz, '|');
        uint32_t sz = (uint32_t)strtoul(p_sz, NULL, 10);
        s_jpg_expected = (sz <= ART_JPG_MAX_BYTES) ? sz : 0;
        s_jpg_pos = 0;
        s_art_next_seq = 0;
        if (sep && *(sep + 1) == '#') {
            s_pending_accent_hex = (uint32_t)strtoul(sep + 2, NULL, 16);
        }
    } else if (strncmp(line, "ART_CHUNK|", 10) == 0) {
        if (s_jpg_expected > 0) {
            const char *p_seq = line + 10;
            const char *sep = strchr(p_seq, '|');
            if (sep) {
                uint16_t seq = (uint16_t)strtoul(p_seq, NULL, 10);
                if (seq == s_art_next_seq && s_jpg_pos < s_jpg_expected) {
                    size_t dec = b64_decode(sep + 1, s_jpg_buf + s_jpg_pos, s_jpg_expected - s_jpg_pos);
                    s_jpg_pos += (uint32_t)dec;
                    s_art_next_seq++;
                }
            }
        }
    } else if (strcmp(line, "ART_END") == 0) {
        if (s_jpg_expected > 0 && s_jpg_pos == s_jpg_expected) {
            if (decode_art_jpeg_psram(s_jpg_pos)) {
                s_art_valid = true;
                s_art_accent_hex = s_pending_accent_hex;
                s_art_gen++;
                ui_request_music_refresh();
            }
        }
        s_jpg_expected = 0;
        s_jpg_pos = 0;
    }

    xSemaphoreGive(s_data_mux);
}

void ui_music_on_media_page(uint32_t gen, bool has_prev, bool has_more, uint8_t count) {
    (void)count;
    ensure_psram_buffers();
    if (!s_data_mux) return;
    if (xSemaphoreTake(s_data_mux, pdMS_TO_TICKS(10)) != pdTRUE) return;
    s_page_gen = gen;
    s_page_has_prev = has_prev;
    s_page_has_more = has_more;
    s_yt_count = 0;
    xSemaphoreGive(s_data_mux);
}

void ui_music_on_media_list(uint8_t total, uint8_t idx, const char *video_id, const char *title, const char *artist) {
    ui_music_on_media_list_ex(0, total, idx, video_id, title, artist);
}

void ui_music_on_media_list_ex(uint32_t gen, uint8_t total, uint8_t idx, const char *video_id, const char *title, const char *artist) {
    ensure_psram_buffers();
    if (!s_data_mux || !s_yt_list) return;
    if (xSemaphoreTake(s_data_mux, pdMS_TO_TICKS(10)) != pdTRUE) return;

    // Discard out-of-order packets from an old page generation
    if (gen > 0 && s_page_gen > 0 && gen != s_page_gen) {
        xSemaphoreGive(s_data_mux);
        return;
    }

    if (total == 0) {
        s_yt_count = 0;
        s_page_loading = false;
        s_yt_gen++;
        ui_request_music_refresh();
        xSemaphoreGive(s_data_mux);
        return;
    }
    if (idx == 0) {
        s_yt_count = 0;
    }
    if (idx < YT_LIST_MAX) {
        snprintf(s_yt_list[idx].video_id, sizeof(s_yt_list[idx].video_id), "%s", video_id ? video_id : "");
        snprintf(s_yt_list[idx].title, sizeof(s_yt_list[idx].title), "%s", title ? title : "");
        snprintf(s_yt_list[idx].artist, sizeof(s_yt_list[idx].artist), "%s", artist ? artist : "");
        if ((uint8_t)(idx + 1) > s_yt_count) s_yt_count = (uint8_t)(idx + 1);
        if (s_yt_count > YT_LIST_MAX) s_yt_count = YT_LIST_MAX;
    }
    if (idx + 1 >= total || idx + 1 >= YT_LIST_MAX) {
        s_page_loading = false;
        s_yt_gen++;
        ui_request_music_refresh();
    }

    xSemaphoreGive(s_data_mux);
}

static void format_mmss(uint32_t sec, char *out, size_t len) {
    uint32_t m = sec / 60U;
    uint32_t s = sec % 60U;
    snprintf(out, len, "%lu:%02lu", (unsigned long)m, (unsigned long)s);
}

static void music_cmd_cb(lv_event_t *e) {
    const char *cmd = (const char *)lv_event_get_user_data(e);
    if (cmd) ble_manager_send_cmd(cmd);
}

static void open_library_cb(lv_event_t *e) {
    (void)e;
    ui_apps_open("music_library");
}

static void open_search_kb_cb(lv_event_t *e) {
    (void)e;
    ui_apps_open("music_search_kb");
}

static void w4_open_app_cb(lv_event_t *e) {
    (void)e;
    ui_apps_open("music_player");
}

static void w4_del_cb(lv_event_t *e) {
    (void)e;
    s_w4_title = NULL;
    s_w4_artist = NULL;
    s_w4_bar = NULL;
    s_w4_play_i = NULL;
    if (!s_mu_title && s_music_timer) {
        lv_timer_del(s_music_timer);
        s_music_timer = NULL;
    }
}

static void mu_del_cb(lv_event_t *e) {
    (void)e;
    s_mu_art_card = NULL;
    s_mu_art_img = NULL;
    s_mu_art_i = NULL;
    s_mu_title = NULL;
    s_mu_artist = NULL;
    s_mu_bar = NULL;
    s_mu_t1 = NULL;
    s_mu_t2 = NULL;
    s_mu_play_r = NULL;
    s_mu_play_i = NULL;
    s_ui_art_gen = 0xFFFFFFFFU;
    if (!s_w4_title && s_music_timer) {
        lv_timer_del(s_music_timer);
        s_music_timer = NULL;
    }
}

static void lib_del_cb(lv_event_t *e) {
    (void)e;
    s_lib_list = NULL;
    s_lib_status = NULL;
    s_ui_yt_gen = 0xFFFFFFFFU;
}

static void kb_del_cb(lv_event_t *e) {
    (void)e;
    s_kb_ta = NULL;
}

static void music_tick_cb(lv_timer_t *t) {
    (void)t;
    if (ui_is_display_sleeping()) return;
    if (!s_w4_title && !s_mu_title) return;
    ui_music_refresh_all();
}

static void ensure_music_timer(void) {
    if (!s_music_timer) {
        s_music_timer = lv_timer_create(music_tick_cb, 1000, NULL);
    }
}

static void lib_item_click_cb(lv_event_t *e) {
    uint32_t idx = (uint32_t)(uintptr_t)lv_event_get_user_data(e);
    char vid[24] = {0};
    if (s_data_mux && s_yt_list && xSemaphoreTake(s_data_mux, pdMS_TO_TICKS(10)) == pdTRUE) {
        if (idx < s_yt_count) {
            snprintf(vid, sizeof(vid), "%s", s_yt_list[idx].video_id);
        }
        xSemaphoreGive(s_data_mux);
    }
    if (vid[0]) {
        char cmd[40];
        snprintf(cmd, sizeof(cmd), "MEDIA_PLAY_ID|%s", vid);
        ble_manager_send_cmd(cmd);
        ui_apps_go_back();
    }
}

static void lib_pl_open_cb(lv_event_t *e) {
    uint32_t idx = (uint32_t)(uintptr_t)lv_event_get_user_data(e);
    char pl_id[48] = {0};
    if (s_data_mux && s_yt_pl_list && xSemaphoreTake(s_data_mux, pdMS_TO_TICKS(10)) == pdTRUE) {
        if (idx < s_yt_pl_count) snprintf(pl_id, sizeof(pl_id), "%s", s_yt_pl_list[idx].playlist_id);
        xSemaphoreGive(s_data_mux);
    }
    if (pl_id[0]) {
        s_lib_show_playlists = false;
        s_ui_yt_gen = 0xFFFFFFFFU;
        if (s_lib_status) lv_label_set_text(s_lib_status, "Loading playlist...");
        char cmd[64];
        snprintf(cmd, sizeof(cmd), "MEDIA_PL_OPEN|%s", pl_id);
        ble_manager_send_cmd(cmd);
    }
}

static void lib_pl_play_cb(lv_event_t *e) {
    uint32_t idx = (uint32_t)(uintptr_t)lv_event_get_user_data(e);
    char pl_id[48] = {0};
    if (s_data_mux && s_yt_pl_list && xSemaphoreTake(s_data_mux, pdMS_TO_TICKS(10)) == pdTRUE) {
        if (idx < s_yt_pl_count) snprintf(pl_id, sizeof(pl_id), "%s", s_yt_pl_list[idx].playlist_id);
        xSemaphoreGive(s_data_mux);
    }
    if (pl_id[0]) {
        char cmd[64];
        snprintf(cmd, sizeof(cmd), "MEDIA_PL_PLAY|%s", pl_id);
        ble_manager_send_cmd(cmd);
        ui_apps_go_back();
    }
}

static bool page_can_request(void) {
    if (!s_page_loading) return true;
    int64_t elapsed = esp_timer_get_time() - s_page_load_start_us;
    return (elapsed > 5000000ULL);
}

static void lib_page_cmd_cb(lv_event_t *e) {
    const char *cmd = (const char *)lv_event_get_user_data(e);
    if (!cmd || !page_can_request()) return;
    s_page_loading = true;
    s_page_load_start_us = esp_timer_get_time();
    if (s_lib_status) lv_label_set_text(s_lib_status, "Loading...");
    ble_manager_send_cmd(cmd);
}

static void lib_refresh_list(void) {
    if (!s_lib_list) return;
    if (!s_data_mux) return;

    if (s_lib_show_playlists) {
        if (s_yt_pl_gen == s_ui_pl_gen) return;
        if (!s_yt_pl_list) return;
        yt_playlist_t snap[YT_LIST_MAX];
        uint8_t cnt = 0;
        if (xSemaphoreTake(s_data_mux, pdMS_TO_TICKS(10)) != pdTRUE) return;
        cnt = s_yt_pl_count;
        if (cnt > YT_LIST_MAX) cnt = YT_LIST_MAX;
        memcpy(snap, s_yt_pl_list, cnt * sizeof(yt_playlist_t));
        s_ui_pl_gen = s_yt_pl_gen;
        xSemaphoreGive(s_data_mux);

        lv_obj_clean(s_lib_list);
        if (s_lib_status) {
            lv_label_set_text(s_lib_status, cnt > 0 ? "Tap to view  |  PLAY" : "No playlists");
        }
        for (uint8_t i = 0; i < cnt; i++) {
            lv_obj_t *row = lv_obj_create(s_lib_list);
            lv_obj_set_size(row, 378, 72);
            lv_obj_set_style_bg_color(row, lv_color_hex(0x141416), LV_PART_MAIN);
            lv_obj_set_style_bg_opa(row, LV_OPA_COVER, LV_PART_MAIN);
            lv_obj_set_style_radius(row, 14, LV_PART_MAIN);
            lv_obj_set_style_border_width(row, 0, LV_PART_MAIN);
            lv_obj_set_style_pad_all(row, 12, LV_PART_MAIN);
            lv_obj_clear_flag(row, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_add_flag(row, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_add_event_cb(row, lib_pl_open_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)i);

            lv_obj_t *lt = lv_label_create(row);
            lv_label_set_text(lt, snap[i].title);
            lv_obj_set_width(lt, 260);
            lv_label_set_long_mode(lt, LV_LABEL_LONG_DOT);
            lv_obj_set_style_text_font(lt, &ui_font_inter_med_22, LV_PART_MAIN);
            lv_obj_set_style_text_color(lt, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
            lv_obj_align(lt, LV_ALIGN_TOP_LEFT, 0, 0);
            lv_obj_add_flag(lt, LV_OBJ_FLAG_EVENT_BUBBLE);

            lv_obj_t *la = lv_label_create(row);
            lv_label_set_text(la, snap[i].track_count[0] ? snap[i].track_count : "Playlist");
            lv_obj_set_width(la, 260);
            lv_label_set_long_mode(la, LV_LABEL_LONG_DOT);
            lv_obj_set_style_text_font(la, &ui_font_inter_med_22, LV_PART_MAIN);
            lv_obj_set_style_text_color(la, lv_color_hex(0x8E8E93), LV_PART_MAIN);
            lv_obj_align(la, LV_ALIGN_BOTTOM_LEFT, 0, 0);
            lv_obj_add_flag(la, LV_OBJ_FLAG_EVENT_BUBBLE);

            lv_obj_t *pbtn = ui_mk_btn(row, 276, 2, 78, 44, "PLAY", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_22, 12);
            lv_obj_clear_flag(pbtn, LV_OBJ_FLAG_EVENT_BUBBLE);
            lv_obj_add_event_cb(pbtn, lib_pl_play_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
        }
        return;
    }

    if (s_yt_gen == s_ui_yt_gen) return;
    if (!s_yt_list) return;

    yt_item_t snap[YT_LIST_MAX];
    uint8_t cnt = 0;
    bool has_prev = false;
    bool has_more = false;
    if (xSemaphoreTake(s_data_mux, pdMS_TO_TICKS(10)) != pdTRUE) return;
    cnt = s_yt_count;
    if (cnt > YT_LIST_MAX) cnt = YT_LIST_MAX;
    memcpy(snap, s_yt_list, cnt * sizeof(yt_item_t));
    has_prev = s_page_has_prev;
    has_more = s_page_has_more;
    s_ui_yt_gen = s_yt_gen;
    xSemaphoreGive(s_data_mux);

    lv_obj_clean(s_lib_list);
    lv_obj_scroll_to_y(s_lib_list, 0, LV_ANIM_OFF);
    if (s_lib_status) {
        lv_label_set_text(s_lib_status, cnt > 0 ? "Tap to play" : "No results");
    }
    for (uint8_t i = 0; i < cnt; i++) {
        lv_obj_t *row = lv_obj_create(s_lib_list);
        lv_obj_set_size(row, 378, 72);
        lv_obj_set_style_bg_color(row, lv_color_hex(0x141416), LV_PART_MAIN);
        lv_obj_set_style_bg_opa(row, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_radius(row, 14, LV_PART_MAIN);
        lv_obj_set_style_border_width(row, 0, LV_PART_MAIN);
        lv_obj_set_style_pad_all(row, 12, LV_PART_MAIN);
        lv_obj_clear_flag(row, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_add_flag(row, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(row, lib_item_click_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)i);

        lv_obj_t *lt = lv_label_create(row);
        lv_label_set_text(lt, snap[i].title);
        lv_obj_set_width(lt, 350);
        lv_label_set_long_mode(lt, LV_LABEL_LONG_DOT);
        lv_obj_set_style_text_font(lt, &ui_font_inter_med_22, LV_PART_MAIN);
        lv_obj_set_style_text_color(lt, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
        lv_obj_align(lt, LV_ALIGN_TOP_LEFT, 0, 0);
        lv_obj_add_flag(lt, LV_OBJ_FLAG_EVENT_BUBBLE);

        lv_obj_t *la = lv_label_create(row);
        lv_label_set_text(la, snap[i].artist);
        lv_obj_set_width(la, 350);
        lv_label_set_long_mode(la, LV_LABEL_LONG_DOT);
        lv_obj_set_style_text_font(la, &ui_font_inter_med_22, LV_PART_MAIN);
        lv_obj_set_style_text_color(la, lv_color_hex(0x8E8E93), LV_PART_MAIN);
        lv_obj_align(la, LV_ALIGN_BOTTOM_LEFT, 0, 0);
        lv_obj_add_flag(la, LV_OBJ_FLAG_EVENT_BUBBLE);
    }
    if (has_prev || has_more) {
        lv_obj_t *nav_row = lv_obj_create(s_lib_list);
        lv_obj_remove_style_all(nav_row);
        lv_obj_set_size(nav_row, 378, 56);
        lv_obj_clear_flag(nav_row, LV_OBJ_FLAG_SCROLLABLE);
        if (has_prev) {
            lv_obj_t *bp = ui_mk_btn(nav_row, 0, 4, has_more ? 182 : 378, 48, "<< Prev",
                                     0x1E1E22, 0xFFFFFF, &ui_font_inter_med_22, 12);
            lv_obj_add_event_cb(bp, lib_page_cmd_cb, LV_EVENT_CLICKED, (void *)"MEDIA_PREV");
        }
        if (has_more) {
            lv_obj_t *bm = ui_mk_btn(nav_row, has_prev ? 196 : 0, 4, has_prev ? 182 : 378, 48, "Load More >>",
                                     0xFF4F00, 0xFFFFFF, &ui_font_inter_med_22, 12);
            lv_obj_add_event_cb(bm, lib_page_cmd_cb, LV_EVENT_CLICKED, (void *)"MEDIA_MORE");
        }
    }
}

void ui_music_refresh_all(void) {
    if (s_lib_list) lib_refresh_list();
    if (!s_w4_title && !s_mu_title) return;

    char title[32], artist[32];
    bool playing = false;
    uint32_t pos_s = 0, dur_s = 0;
    bool has_m = dm_get_music_ex(title, sizeof(title), artist, sizeof(artist), &playing, &pos_s, &dur_s);
    bool conn = dm_get_ble_connected();

    if (!conn) {
        snprintf(title, sizeof(title), "Nothing playing");
        snprintf(artist, sizeof(artist), "No device");
        playing = false;
        pos_s = 0;
        dur_s = 0;
    } else if (!has_m) {
        snprintf(title, sizeof(title), "Ready");
        snprintf(artist, sizeof(artist), "Phone connected");
    }

    int32_t bar_val = 0;
    if (dur_s > 0) {
        bar_val = (int32_t)((pos_s * 1000ULL) / dur_s);
        if (bar_val > 1000) bar_val = 1000;
    } else if (playing) {
        bar_val = 500;
    }

    if (s_w4_title) {
        lv_label_set_text(s_w4_title, title);
        if (s_w4_artist) lv_label_set_text(s_w4_artist, artist);
        if (s_w4_bar) lv_bar_set_value(s_w4_bar, bar_val, LV_ANIM_OFF);
        if (s_w4_play_i) lv_img_set_src(s_w4_play_i, playing ? &ui_ic_pause : &ui_ic_play);
    }

    if (s_mu_title) {
        lv_label_set_text(s_mu_title, title);
        if (s_mu_artist) lv_label_set_text(s_mu_artist, artist);
        if (s_mu_bar) lv_bar_set_value(s_mu_bar, bar_val, LV_ANIM_OFF);
        if (s_mu_play_i) lv_img_set_src(s_mu_play_i, playing ? &ui_ic_pause : &ui_ic_play);
        if (s_mu_t1 && s_mu_t2) {
            if (dur_s > 0) {
                char b1[12], b2[12];
                format_mmss(pos_s, b1, sizeof(b1));
                format_mmss(dur_s, b2, sizeof(b2));
                lv_label_set_text(s_mu_t1, b1);
                lv_label_set_text(s_mu_t2, b2);
            } else {
                lv_label_set_text(s_mu_t1, "--:--");
                lv_label_set_text(s_mu_t2, "--:--");
            }
        }
        if (s_art_gen != s_ui_art_gen && s_data_mux && xSemaphoreTake(s_data_mux, pdMS_TO_TICKS(5)) == pdTRUE) {
            bool art_ok = s_art_valid && (s_art_dsc.data != NULL);
            uint32_t acc = s_art_accent_hex;
            s_ui_art_gen = s_art_gen;
            xSemaphoreGive(s_data_mux);

            if (s_mu_play_r) lv_obj_set_style_bg_color(s_mu_play_r, lv_color_hex(acc), LV_PART_MAIN);
            if (s_mu_bar) lv_obj_set_style_bg_color(s_mu_bar, lv_color_hex(acc), LV_PART_INDICATOR);
            if (s_mu_art_card) lv_obj_set_style_border_color(s_mu_art_card, lv_color_hex(acc), LV_PART_MAIN);
            if (art_ok && s_mu_art_img) {
                lv_img_set_src(s_mu_art_img, &s_art_dsc);
                lv_obj_clear_flag(s_mu_art_img, LV_OBJ_FLAG_HIDDEN);
                if (s_mu_art_i) lv_obj_add_flag(s_mu_art_i, LV_OBJ_FLAG_HIDDEN);
            }
        }
        if (s_mu_art_i && (!s_art_valid)) {
            lv_obj_set_style_img_recolor(s_mu_art_i, lv_color_hex(conn ? 0xFF4F00 : 0x525258), LV_PART_MAIN);
        }
    }
}

void ui_music_build_widget(lv_obj_t *tile_widgets) {
    lv_obj_t *card = ui_mk_rect(tile_widgets, 16, 518, 378, 176, 0x141416, 14, true);
    lv_obj_add_event_cb(card, w4_open_app_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(card, w4_del_cb, LV_EVENT_DELETE, NULL);

    s_w4_title = ui_mk_label(tile_widgets, 36, 526, 338, 34, "Nothing playing", &ui_font_inter_med_28, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_label_set_long_mode(s_w4_title, LV_LABEL_LONG_DOT);
    s_w4_artist = ui_mk_label(tile_widgets, 36, 560, 338, 26, "No device", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    lv_label_set_long_mode(s_w4_artist, LV_LABEL_LONG_DOT);

    s_w4_bar = ui_mk_bar(tile_widgets, 36, 592, 338, 6, 0, 0x1E1E22, 0xFF4F00, 3);
    lv_bar_set_range(s_w4_bar, 0, 1000);

    lv_obj_t *b1 = ui_mk_rect(tile_widgets, 36, 606, 80, 74, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(b1, music_cmd_cb, LV_EVENT_CLICKED, (void *)"MEDIA|PREV");
    lv_obj_t *b1_i = ui_mk_img(tile_widgets, 52, 619, &ui_ic_prev, 0xFFFFFF, true);
    lv_obj_add_flag(b1_i, LV_OBJ_FLAG_EVENT_BUBBLE);

    lv_obj_t *b2 = ui_mk_rect(tile_widgets, 126, 606, 80, 74, 0xFF4F00, 14, true);
    lv_obj_add_event_cb(b2, music_cmd_cb, LV_EVENT_CLICKED, (void *)"MEDIA|PLAY_PAUSE");
    s_w4_play_i = ui_mk_img(tile_widgets, 142, 619, &ui_ic_play, 0xFFFFFF, true);
    lv_obj_add_flag(s_w4_play_i, LV_OBJ_FLAG_EVENT_BUBBLE);

    lv_obj_t *b3 = ui_mk_rect(tile_widgets, 216, 606, 80, 74, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(b3, music_cmd_cb, LV_EVENT_CLICKED, (void *)"MEDIA|NEXT");
    lv_obj_t *b3_i = ui_mk_img(tile_widgets, 232, 619, &ui_ic_next, 0xFFFFFF, true);
    lv_obj_add_flag(b3_i, LV_OBJ_FLAG_EVENT_BUBBLE);

    lv_obj_t *b4 = ui_mk_rect(tile_widgets, 306, 606, 80, 74, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(b4, music_cmd_cb, LV_EVENT_CLICKED, (void *)"MEDIA|STOP");
    lv_obj_t *b4_i = ui_mk_img(tile_widgets, 322, 619, &ui_ic_stop, 0xFFFFFF, true);
    lv_obj_add_flag(b4_i, LV_OBJ_FLAG_EVENT_BUBBLE);

    ensure_music_timer();
    ui_music_refresh_all();
}

void ui_music_build_app(lv_obj_t *scr) {
    ensure_psram_buffers();
    lv_obj_add_event_cb(scr, mu_del_cb, LV_EVENT_DELETE, NULL);

    ui_mk_label(scr, 20, 16, 200, 34, "Music", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *lib_btn = ui_mk_btn(scr, 260, 14, 134, 42, "LIBRARY", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_22, 12);
    lv_obj_add_event_cb(lib_btn, open_library_cb, LV_EVENT_CLICKED, NULL);

    // Album art container with dominant accent border
    s_mu_art_card = ui_mk_rect(scr, 133, 66, 144, 144, 0x141416, 18, false);
    lv_obj_set_style_border_width(s_mu_art_card, 2, LV_PART_MAIN);
    lv_obj_set_style_border_color(s_mu_art_card, lv_color_hex(s_art_accent_hex), LV_PART_MAIN);
    lv_obj_set_style_clip_corner(s_mu_art_card, true, LV_PART_MAIN);

    s_mu_art_img = lv_img_create(s_mu_art_card);
    lv_obj_center(s_mu_art_img);
    lv_img_set_zoom(s_mu_art_img, 512); // 64x64 * 2.0 = 128x128
    lv_obj_add_flag(s_mu_art_img, LV_OBJ_FLAG_HIDDEN);

    s_mu_art_i = ui_mk_img(s_mu_art_card, 48, 48, &ui_ic_play, 0x525258, true);

    s_mu_title = ui_mk_label(scr, 24, 224, 362, 36, "Nothing playing", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_CENTER);
    lv_label_set_long_mode(s_mu_title, LV_LABEL_LONG_DOT);
    s_mu_artist = ui_mk_label(scr, 24, 264, 362, 26, "No device", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_CENTER);
    lv_label_set_long_mode(s_mu_artist, LV_LABEL_LONG_DOT);

    s_mu_bar = ui_mk_bar(scr, 36, 304, 338, 10, 0, 0x141416, s_art_accent_hex, 5);
    lv_bar_set_range(s_mu_bar, 0, 1000);

    s_mu_t1 = ui_mk_label(scr, 36, 320, 120, 24, "--:--", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);
    s_mu_t2 = ui_mk_label(scr, 254, 320, 120, 24, "--:--", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_RIGHT);

    lv_obj_t *vol_m = ui_mk_btn(scr, 16, 366, 56, 74, "-", 0x141416, 0x8E8E93, &ui_font_inter_sb_32, 14);
    lv_obj_add_event_cb(vol_m, music_cmd_cb, LV_EVENT_CLICKED, (void *)"CMD|VOL_DOWN");

    lv_obj_t *prev_r = ui_mk_rect(scr, 82, 366, 74, 74, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(prev_r, music_cmd_cb, LV_EVENT_CLICKED, (void *)"MEDIA|PREV");
    ui_mk_img(scr, 95, 379, &ui_ic_prev, 0xFFFFFF, true);

    s_mu_play_r = ui_mk_rect(scr, 168, 366, 74, 74, s_art_accent_hex, 14, true);
    lv_obj_add_event_cb(s_mu_play_r, music_cmd_cb, LV_EVENT_CLICKED, (void *)"MEDIA|PLAY_PAUSE");
    s_mu_play_i = ui_mk_img(scr, 181, 379, &ui_ic_play, 0xFFFFFF, true);

    lv_obj_t *next_r = ui_mk_rect(scr, 254, 366, 74, 74, 0x1E1E22, 14, true);
    lv_obj_add_event_cb(next_r, music_cmd_cb, LV_EVENT_CLICKED, (void *)"MEDIA|NEXT");
    ui_mk_img(scr, 267, 379, &ui_ic_next, 0xFFFFFF, true);

    lv_obj_t *vol_p = ui_mk_btn(scr, 338, 366, 56, 74, "+", 0x141416, 0x8E8E93, &ui_font_inter_sb_32, 14);
    lv_obj_add_event_cb(vol_p, music_cmd_cb, LV_EVENT_CLICKED, (void *)"CMD|VOL_UP");

    ensure_music_timer();
    ui_music_refresh_all();
}

static void lib_query_cb(lv_event_t *e) {
    const char *cmd = (const char *)lv_event_get_user_data(e);
    if (!cmd) return;
    s_lib_show_playlists = (strcmp(cmd, "MEDIA_PLAYLISTS") == 0);
    if (s_lib_show_playlists) s_ui_pl_gen = 0xFFFFFFFFU;
    else s_ui_yt_gen = 0xFFFFFFFFU;
    if (s_lib_status) lv_label_set_text(s_lib_status, "Loading...");
    ble_manager_send_cmd(cmd);
}

void ui_music_build_library(lv_obj_t *scr) {
    ensure_psram_buffers();
    lv_obj_add_event_cb(scr, lib_del_cb, LV_EVENT_DELETE, NULL);

    ui_mk_label(scr, 20, 16, 180, 34, "YT Music", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *srch_btn = ui_mk_btn(scr, 260, 14, 134, 42, "SEARCH", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_22, 12);
    lv_obj_add_event_cb(srch_btn, open_search_kb_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *b_qk = ui_mk_btn(scr, 16, 66, 88, 44, "Picks", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_22, 12);
    lv_obj_add_event_cb(b_qk, lib_query_cb, LV_EVENT_CLICKED, (void *)"MEDIA_BROWSE|QUICK");
    lv_obj_t *b_lk = ui_mk_btn(scr, 112, 66, 88, 44, "Liked", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_22, 12);
    lv_obj_add_event_cb(b_lk, lib_query_cb, LV_EVENT_CLICKED, (void *)"MEDIA_BROWSE|LIKED");
    lv_obj_t *b_pl = ui_mk_btn(scr, 208, 66, 94, 44, "P.Lists", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_22, 12);
    lv_obj_add_event_cb(b_pl, lib_query_cb, LV_EVENT_CLICKED, (void *)"MEDIA_PLAYLISTS");
    lv_obj_t *b_lf = ui_mk_btn(scr, 310, 66, 84, 44, "Lo-Fi", 0x1E1E22, 0xFFFFFF, &ui_font_inter_med_22, 12);
    lv_obj_add_event_cb(b_lf, lib_query_cb, LV_EVENT_CLICKED, (void *)"MEDIA_SEARCH|lofi chill");

    s_lib_status = ui_mk_label(scr, 20, 118, 370, 24, "Tap Picks / Search", &ui_font_inter_med_22, 0x8E8E93, LV_TEXT_ALIGN_LEFT);

    s_lib_list = lv_obj_create(scr);
    lv_obj_set_pos(s_lib_list, 0, 146);
    lv_obj_set_size(s_lib_list, 410, 356);
    lv_obj_set_style_bg_opa(s_lib_list, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(s_lib_list, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_left(s_lib_list, 16, LV_PART_MAIN);
    lv_obj_set_style_pad_right(s_lib_list, 16, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(s_lib_list, 44, LV_PART_MAIN);
    lv_obj_set_style_pad_row(s_lib_list, 8, LV_PART_MAIN);
    lv_obj_set_flex_flow(s_lib_list, LV_FLEX_FLOW_COLUMN);
    lv_obj_add_flag(s_lib_list, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scroll_dir(s_lib_list, LV_DIR_VER);

    s_ui_yt_gen = 0xFFFFFFFFU;
    lib_refresh_list();
}

static void kb_search_send_cb(lv_event_t *e) {
    (void)e;
    if (!s_kb_ta) return;
    const char *txt = lv_textarea_get_text(s_kb_ta);
    if (!txt || !txt[0]) return;
    char cmd[96];
    snprintf(cmd, sizeof(cmd), "MEDIA_SEARCH|%s", txt);
    s_lib_show_playlists = false;
    ble_manager_send_cmd(cmd);
    ui_apps_go_back();
}

void ui_music_on_playlist_list(uint8_t total, uint8_t idx, const char *playlist_id, const char *title, const char *track_count) {
    ensure_psram_buffers();
    if (!s_data_mux || !s_yt_pl_list) return;
    if (xSemaphoreTake(s_data_mux, pdMS_TO_TICKS(10)) != pdTRUE) return;
    if (idx == 0) {
        s_yt_pl_count = 0;
        memset(s_yt_pl_list, 0, YT_LIST_MAX * sizeof(yt_playlist_t));
    }
    if (total > 0 && idx < YT_LIST_MAX && playlist_id && playlist_id[0]) {
        snprintf(s_yt_pl_list[idx].playlist_id, sizeof(s_yt_pl_list[idx].playlist_id), "%s", playlist_id);
        snprintf(s_yt_pl_list[idx].title, sizeof(s_yt_pl_list[idx].title), "%s", title ? title : "Playlist");
        snprintf(s_yt_pl_list[idx].track_count, sizeof(s_yt_pl_list[idx].track_count), "%s", track_count ? track_count : "");
        if ((idx + 1U) > s_yt_pl_count) s_yt_pl_count = (uint8_t)(idx + 1U);
    }
    if (total == 0 || (idx + 1U) >= total || (idx + 1U) >= YT_LIST_MAX) {
        s_yt_pl_gen++;
        ui_request_music_refresh();
    }
    xSemaphoreGive(s_data_mux);
}

void ui_music_build_search_kb(lv_obj_t *scr) {
    lv_obj_add_event_cb(scr, kb_del_cb, LV_EVENT_DELETE, NULL);
    lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

    ui_mk_label(scr, 20, 16, 220, 34, "Search YTM", &ui_font_inter_sb_32, 0xFFFFFF, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *go_btn = ui_mk_btn(scr, 294, 14, 100, 44, "GO", 0xFF4F00, 0xFFFFFF, &ui_font_inter_med_22, 12);
    lv_obj_add_event_cb(go_btn, kb_search_send_cb, LV_EVENT_CLICKED, NULL);

    s_kb_ta = lv_textarea_create(scr);
    lv_obj_set_pos(s_kb_ta, 16, 68);
    lv_obj_set_size(s_kb_ta, 378, 86);
    lv_textarea_set_max_length(s_kb_ta, 60);
    lv_textarea_set_placeholder_text(s_kb_ta, "Song or artist...");
    lv_obj_set_style_bg_color(s_kb_ta, lv_color_hex(0x141416), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s_kb_ta, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_color(s_kb_ta, lv_color_hex(0x2C2C30), LV_PART_MAIN);
    lv_obj_set_style_border_width(s_kb_ta, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(s_kb_ta, 12, LV_PART_MAIN);
    lv_obj_set_style_text_color(s_kb_ta, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(s_kb_ta, &ui_font_inter_med_22, LV_PART_MAIN);

    lv_obj_t *kb = lv_keyboard_create(scr);
    lv_obj_set_pos(kb, 8, 166);
    lv_obj_set_size(kb, 394, 296);
    lv_obj_set_style_bg_color(kb, lv_color_hex(0x0A0A0C), LV_PART_MAIN);
    lv_obj_set_style_pad_all(kb, 4, LV_PART_MAIN);
    lv_obj_set_style_pad_row(kb, 6, LV_PART_MAIN);
    lv_obj_set_style_pad_column(kb, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(kb, lv_color_hex(0x1E1E22), LV_PART_ITEMS);
    lv_obj_set_style_bg_color(kb, lv_color_hex(0xFF4F00), LV_PART_ITEMS | LV_STATE_PRESSED);
    lv_obj_set_style_text_color(kb, lv_color_hex(0xFFFFFF), LV_PART_ITEMS);
    lv_obj_set_style_text_font(kb, &lv_font_montserrat_22, LV_PART_ITEMS);
    lv_obj_set_style_radius(kb, 8, LV_PART_ITEMS);
    lv_obj_clear_flag(kb, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_keyboard_set_popovers(kb, true);
    lv_keyboard_set_textarea(kb, s_kb_ta);
    lv_obj_add_event_cb(kb, kb_search_send_cb, LV_EVENT_READY, NULL);
}
