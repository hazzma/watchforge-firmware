#include "ui.h"

// Font mappings
#define ui_font_montserrat_16 lv_font_montserrat_16
#define ui_font_montserrat_12 lv_font_montserrat_12
#define ui_font_montserrat_14 lv_font_montserrat_14
#define ui_font_montserrat_48 lv_font_montserrat_48
#define ui_font_montserrat_24 lv_font_montserrat_24
#define ui_font_montserrat_18 lv_font_montserrat_18
#define ui_font_montserrat_17 ui_font_montserrat_16
#define ui_font_montserrat_11 ui_font_montserrat_12
#define ui_font_montserrat_15 ui_font_montserrat_14
#define ui_font_montserrat_10 ui_font_montserrat_12
#define ui_font_montserrat_44 ui_font_montserrat_48
#define ui_font_montserrat_28 ui_font_montserrat_24
#define ui_font_montserrat_20 ui_font_montserrat_18
#define ui_font_montserrat_13 ui_font_montserrat_12
#define ui_font_montserrat_22 ui_font_montserrat_24
#define ui_font_montserrat_26 ui_font_montserrat_24


// Event Callback Forward Declarations
void ui_event_widget_1788368692619(lv_event_t * e);
void ui_event_widget_1788446254269_navbar(lv_event_t * e);
void ui_event_screen_1784282057501_screen(lv_event_t * e);
void ui_tileview_scroll_cb_screen_1784282057501(lv_event_t * e);
void ui_event_proxy_widget_1788372031828_7(lv_event_t * e);
void ui_event_proxy_widget_1788372031828_29(lv_event_t * e);
void ui_event_proxy_widget_1788372031828_43(lv_event_t * e);
void ui_event_proxy_widget_1788372031828_51(lv_event_t * e);
void ui_event_proxy_widget_1788372031828_58(lv_event_t * e);
void ui_event_proxy_widget_1788372031828_94(lv_event_t * e);
void ui_event_widget_1788372031828_18(lv_event_t * e);
void ui_event_widget_1788446248373_navbar(lv_event_t * e);
void ui_event_screen_1788372024143_screen(lv_event_t * e);
void ui_event_widget_1788404156899_2(lv_event_t * e);
void ui_event_widget_1788446256876_navbar(lv_event_t * e);
void ui_event_screen_1788404135972_screen(lv_event_t * e);
void ui_event_widget_1788364206337_2(lv_event_t * e);
void ui_event_state_widget_1788364206337_13(lv_event_t * e);
void ui_event_state_widget_1788364206337_14(lv_event_t * e);
void ui_event_state_widget_1788364206337_15(lv_event_t * e);
void ui_event_state_widget_1788364206337_9(lv_event_t * e);
void ui_event_widget_1788446259908_navbar(lv_event_t * e);
void ui_event_screen_1788364204721_screen(lv_event_t * e);
void ui_event_widget_1788364240559_2(lv_event_t * e);
void ui_event_state_widget_1788364240559_22(lv_event_t * e);
void ui_event_state_widget_1788364240559_23(lv_event_t * e);
void ui_event_state_widget_1788364240559_24(lv_event_t * e);
void ui_event_widget_1788446262740_navbar(lv_event_t * e);
void ui_event_screen_1788364230995_screen(lv_event_t * e);
void ui_event_widget_1788364295835_2(lv_event_t * e);
void ui_event_widget_1788446265684_navbar(lv_event_t * e);
void ui_event_screen_1788364292989_screen(lv_event_t * e);
void ui_event_widget_1788364302270_2(lv_event_t * e);
void ui_event_state_widget_1788364302270_31(lv_event_t * e);
void ui_event_state_widget_1788364302270_38(lv_event_t * e);
void ui_event_widget_1788446272188_navbar(lv_event_t * e);
void ui_event_screen_1788364299082_screen(lv_event_t * e);
void ui_event_widget_1788364315943_2(lv_event_t * e);
void ui_event_screen_1788364312243_screen(lv_event_t * e);
void ui_event_widget_1788364340834_2(lv_event_t * e);
void ui_event_widget_1788446277604_navbar(lv_event_t * e);
void ui_event_screen_1788364338798_screen(lv_event_t * e);

// Globals
lv_obj_t *ui_screen_1784282057501 = NULL;
lv_obj_t *ui_screen_1784282057501_tileview = NULL;
lv_obj_t *ui_screen_1784282057501_tile_1_1 = NULL;
lv_obj_t *ui_screen_1784282057501_tile_2_1 = NULL;
lv_obj_t *ui_screen_1784282057501_tile_3_1 = NULL;
lv_obj_t *ui_screen_1784282057501_tile_1_0 = NULL;
lv_obj_t *ui_screen_1784282057501_tile_0_1 = NULL;
lv_obj_t *ui_csplit_1784713731846_hour;
lv_obj_t *ui_csplit_1784713731846_min;
lv_obj_t *ui_widget_1784714134494;
lv_obj_t *ui_sbsplit_1784791335829_clock;
lv_obj_t *ui_sbsplit_1784791335829_wifi;
lv_obj_t *ui_sbsplit_1784791335829_battery;
lv_obj_t *ui_sbsplit_1784791335829_battery_bar;
lv_obj_t *ui_sbsplit_1784791335829_battery_lbl;
lv_obj_t *ui_widget_1788150637703_1;
lv_obj_t *ui_widget_1788150637703_2;
lv_obj_t *ui_widget_1788150637703_3;
lv_obj_t *ui_widget_1788150637703_4;
lv_obj_t *ui_widget_1788150637703_5;
lv_obj_t *ui_widget_1788150637703_6;
lv_obj_t *ui_widget_1788150637703_7;
lv_obj_t *ui_widget_1788150661250;
lv_obj_t *ui_widget_1788153613119;
lv_obj_t *ui_widget_1788153643049;
lv_obj_t *ui_widget_1788153658670_1;
lv_obj_t *ui_widget_1788153658670_2;
lv_obj_t *ui_widget_1788153658670_3;
lv_obj_t *ui_widget_1788153658670_4;
lv_obj_t *ui_widget_1788153658670_5;
lv_obj_t *ui_widget_1788153658670_6;
lv_obj_t *ui_widget_1788153673036_1;
lv_obj_t *ui_widget_1788153673036_2;
lv_obj_t *ui_widget_1788153673036_3;
lv_obj_t *ui_widget_1788153673036_4;
lv_obj_t *ui_widget_1788153673036_5;
lv_obj_t *ui_widget_1788153673036_6;
lv_obj_t *ui_widget_1788153673036_7;
lv_obj_t *ui_widget_1788153673036_8;
lv_obj_t *ui_widget_1788153673036_9;
lv_obj_t *ui_widget_1788153673036_10;
lv_obj_t *ui_widget_1788153673036_11;
lv_obj_t *ui_widget_1788153673036_12;
lv_obj_t *ui_widget_1788153673036_13;
lv_obj_t *ui_widget_1788153673036_14;
lv_obj_t *ui_widget_1788153683900_1;
lv_obj_t *ui_widget_1788153683900_2;
lv_obj_t *ui_widget_1788153683900_3;
lv_obj_t *ui_widget_1788153683900_4;
lv_obj_t *ui_widget_1788153683900_5;
lv_obj_t *ui_widget_1788153683900_6;
lv_obj_t *ui_widget_1788153683900_7;
lv_obj_t *ui_widget_1788153683900_8;
lv_obj_t *ui_widget_1788153683900_9;
lv_obj_t *ui_widget_1788153683900_10;
lv_obj_t *ui_widget_1788153683900_11;
lv_obj_t *ui_widget_1788368710091;
lv_obj_t *ui_widget_1788368692619;
lv_obj_t *ui_widget_1788368973054;
lv_obj_t *ui_widget_1788369001033;
lv_obj_t *ui_widget_1788369031316;
lv_obj_t *ui_widget_1788446254269;

void ui_screen_1784282057501_screen_init(void) {
    ui_screen_1784282057501 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_screen_1784282057501, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_screen_1784282057501, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1784282057501, 255, LV_PART_MAIN);

    lv_obj_set_style_bg_img_src(ui_screen_1784282057501, &ui_koloro_1716820713807, LV_PART_MAIN);

    lv_obj_add_event_cb(ui_screen_1784282057501, ui_event_screen_1784282057501_screen, LV_EVENT_ALL, NULL);

    lv_obj_t *parent = ui_screen_1784282057501;

    ui_screen_1784282057501_tileview = lv_tileview_create(ui_screen_1784282057501);
    lv_obj_set_size(ui_screen_1784282057501_tileview, LV_PCT(100), LV_PCT(100));
    lv_obj_set_style_bg_opa(ui_screen_1784282057501_tileview, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_clear_flag(ui_screen_1784282057501_tileview, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_scrollbar_mode(ui_screen_1784282057501_tileview, LV_SCROLLBAR_MODE_OFF);

    // Page: Main Page (grid undefined, undefined) → col=1, row=1
    ui_screen_1784282057501_tile_1_1 = lv_tileview_add_tile(ui_screen_1784282057501_tileview, 1, 1, LV_DIR_HOR | LV_DIR_VER);
    lv_obj_clear_flag(ui_screen_1784282057501_tile_1_1, LV_OBJ_FLAG_SCROLLABLE);
    parent = ui_screen_1784282057501_tile_1_1;
    ui_csplit_1784713731846_hour = lv_label_create(parent);
    lv_obj_clear_flag(ui_csplit_1784713731846_hour, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_csplit_1784713731846_hour, "10");
    lv_obj_set_style_text_color(ui_csplit_1784713731846_hour, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_csplit_1784713731846_hour, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_csplit_1784713731846_hour, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_csplit_1784713731846_hour, &ui_font_montserrat_118, LV_PART_MAIN);
    lv_obj_set_width(ui_csplit_1784713731846_hour, 190);
    lv_obj_set_height(ui_csplit_1784713731846_hour, 152);
    lv_obj_set_pos(ui_csplit_1784713731846_hour, 104, 110);
    ui_csplit_1784713731846_min = lv_label_create(parent);
    lv_obj_clear_flag(ui_csplit_1784713731846_min, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_csplit_1784713731846_min, "09");
    lv_obj_set_style_text_color(ui_csplit_1784713731846_min, lv_color_hex(0xFF00D0), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_csplit_1784713731846_min, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_csplit_1784713731846_min, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_csplit_1784713731846_min, &ui_font_montserrat_120, LV_PART_MAIN);
    lv_obj_set_width(ui_csplit_1784713731846_min, 174);
    lv_obj_set_height(ui_csplit_1784713731846_min, 154);
    lv_obj_set_pos(ui_csplit_1784713731846_min, 112, 214);
    ui_widget_1784714134494 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1784714134494, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1784714134494, "Wednesday, 15 Jul");
    lv_obj_set_style_text_color(ui_widget_1784714134494, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1784714134494, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1784714134494, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1784714134494, &ui_font_montserrat_16, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1784714134494, 172);
    lv_obj_set_height(ui_widget_1784714134494, 46);
    lv_obj_set_pos(ui_widget_1784714134494, 118, 318);
    ui_sbsplit_1784791335829_clock = lv_label_create(parent);
    lv_label_set_text(ui_sbsplit_1784791335829_clock, "10:09");
    lv_obj_set_style_text_color(ui_sbsplit_1784791335829_clock, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_sbsplit_1784791335829_clock, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_sbsplit_1784791335829_clock, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_sbsplit_1784791335829_clock, &ui_font_montserrat_11, LV_PART_MAIN);
    lv_obj_set_width(ui_sbsplit_1784791335829_clock, 50);
    lv_obj_set_height(ui_sbsplit_1784791335829_clock, 24);
    lv_obj_set_pos(ui_sbsplit_1784791335829_clock, 80, 4);
    // -- Status Wi-Fi Indicator --
    ui_sbsplit_1784791335829_wifi = lv_label_create(parent);
    lv_obj_clear_flag(ui_sbsplit_1784791335829_wifi, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_label_set_text(ui_sbsplit_1784791335829_wifi, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_sbsplit_1784791335829_wifi, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_sbsplit_1784791335829_wifi, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_sbsplit_1784791335829_wifi, 34);
    lv_obj_set_height(ui_sbsplit_1784791335829_wifi, 44);
    lv_obj_set_pos(ui_sbsplit_1784791335829_wifi, 242, -6);
    // -- Status Battery Pill Badge --
    ui_sbsplit_1784791335829_battery = lv_obj_create(parent);
    lv_obj_clear_flag(ui_sbsplit_1784791335829_battery, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_opa(ui_sbsplit_1784791335829_battery, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);

    // 1. Percentage Text Label
    ui_sbsplit_1784791335829_battery_lbl = lv_label_create(ui_sbsplit_1784791335829_battery);
    lv_label_set_text(ui_sbsplit_1784791335829_battery_lbl, "80%");
    lv_obj_set_style_text_color(ui_sbsplit_1784791335829_battery_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_sbsplit_1784791335829_battery_lbl, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_align(ui_sbsplit_1784791335829_battery_lbl, LV_ALIGN_LEFT_MID);

    // 2. Battery Pill Outer Frame
    lv_obj_t *ui_sbsplit_1784791335829_battery_pill = lv_obj_create(ui_sbsplit_1784791335829_battery);
    lv_obj_clear_flag(ui_sbsplit_1784791335829_battery_pill, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(ui_sbsplit_1784791335829_battery_pill, 24, 13);
    lv_obj_set_align(ui_sbsplit_1784791335829_battery_pill, LV_ALIGN_RIGHT_MID);
    lv_obj_set_style_bg_opa(ui_sbsplit_1784791335829_battery_pill, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_sbsplit_1784791335829_battery_pill, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_sbsplit_1784791335829_battery_pill, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_sbsplit_1784791335829_battery_pill, 3, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_sbsplit_1784791335829_battery_pill, 2, LV_PART_MAIN);

    // 3. Battery Inner Fill Level (Bar)
    ui_sbsplit_1784791335829_battery_bar = lv_bar_create(ui_sbsplit_1784791335829_battery_pill);
    lv_obj_set_size(ui_sbsplit_1784791335829_battery_bar, LV_PCT(100), LV_PCT(100));
    lv_bar_set_range(ui_sbsplit_1784791335829_battery_bar, 0, 100);
    lv_bar_set_value(ui_sbsplit_1784791335829_battery_bar, 80, LV_ANIM_OFF);
    lv_obj_set_style_bg_opa(ui_sbsplit_1784791335829_battery_bar, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_pad_all(ui_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_sbsplit_1784791335829_battery_bar, lv_color_hex(0x10B981), LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_sbsplit_1784791335829_battery_bar, 1, LV_PART_INDICATOR);
    lv_obj_set_width(ui_sbsplit_1784791335829_battery, 50);
    lv_obj_set_height(ui_sbsplit_1784791335829_battery, 24);
    lv_obj_set_pos(ui_sbsplit_1784791335829_battery, 268, 4);
    ui_widget_1788446254269 = lv_obj_create(parent);
    lv_obj_add_flag(ui_widget_1788446254269, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_widget_1788446254269, LV_OBJ_FLAG_FLOATING);
    lv_obj_clear_flag(ui_widget_1788446254269, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788446254269, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_ext_click_area(ui_widget_1788446254269, 15);
    lv_obj_set_style_bg_color(ui_widget_1788446254269, lv_color_hex(0xCBD5E1), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788446254269, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788446254269, 3, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788446254269, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788446254269, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_widget_1788446254269, ui_event_widget_1788446254269_navbar, LV_EVENT_ALL, NULL);
    lv_obj_set_width(ui_widget_1788446254269, 140);
    lv_obj_set_height(ui_widget_1788446254269, 6);
    lv_obj_align(ui_widget_1788446254269, LV_ALIGN_BOTTOM_MID, 0, -8);
    lv_obj_move_foreground(ui_widget_1788446254269);
    // Page: Page (1, 0) (grid 1, 0) → col=2, row=1
    ui_screen_1784282057501_tile_2_1 = lv_tileview_add_tile(ui_screen_1784282057501_tileview, 2, 1, LV_DIR_HOR);
    lv_obj_clear_flag(ui_screen_1784282057501_tile_2_1, LV_OBJ_FLAG_SCROLLABLE);
    parent = ui_screen_1784282057501_tile_2_1;
    // -- Smart Bake: pre-rendered rect (zero CPU math on ESP32-S3) --
    ui_widget_1788150637703_1 = lv_img_create(parent);
    lv_img_set_src(ui_widget_1788150637703_1, &ui_baked_rect_music_card_bg_7703_1);
    lv_obj_clear_flag(ui_widget_1788150637703_1, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788150637703_1, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_opa(ui_widget_1788150637703_1, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788150637703_1, 330);
    lv_obj_set_height(ui_widget_1788150637703_1, 244);
    lv_obj_set_pos(ui_widget_1788150637703_1, 40, 128);
    // Reparented to Music Card (ui_widget_1788150637703_1)
    ui_widget_1788150637703_2 = lv_img_create(ui_widget_1788150637703_1);
    lv_img_set_src(ui_widget_1788150637703_2, &ui_baked_rect_album_art_7703_2);
    lv_obj_clear_flag(ui_widget_1788150637703_2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788150637703_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_width(ui_widget_1788150637703_2, 68);
    lv_obj_set_height(ui_widget_1788150637703_2, 68);
    lv_obj_set_pos(ui_widget_1788150637703_2, 20, 18);
    ui_widget_1788150637703_3 = lv_label_create(ui_widget_1788150637703_1);
    lv_obj_clear_flag(ui_widget_1788150637703_3, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788150637703_3, "Midnight City");
    lv_obj_set_style_text_color(ui_widget_1788150637703_3, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788150637703_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788150637703_3, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788150637703_3, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788150637703_3, 210);
    lv_obj_set_height(ui_widget_1788150637703_3, 24);
    lv_obj_set_pos(ui_widget_1788150637703_3, 100, 22);
    ui_widget_1788150637703_4 = lv_label_create(ui_widget_1788150637703_1);
    lv_obj_clear_flag(ui_widget_1788150637703_4, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788150637703_4, "M83 - Hurry Up, We're Dreaming");
    lv_obj_set_style_text_color(ui_widget_1788150637703_4, lv_color_hex(0x8B5CF6), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788150637703_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788150637703_4, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788150637703_4, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788150637703_4, 210);
    lv_obj_set_height(ui_widget_1788150637703_4, 20);
    lv_obj_set_pos(ui_widget_1788150637703_4, 100, 48);
    ui_widget_1788150637703_5 = lv_slider_create(ui_widget_1788150637703_1);
    lv_slider_set_range(ui_widget_1788150637703_5, 0, 100);
    lv_slider_set_value(ui_widget_1788150637703_5, 42, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(ui_widget_1788150637703_5, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788150637703_5, lv_color_hex(0x8B5CF6), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_widget_1788150637703_5, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788150637703_5, 290);
    lv_obj_set_height(ui_widget_1788150637703_5, 18);
    lv_obj_set_pos(ui_widget_1788150637703_5, 20, 102);
    ui_widget_1788150637703_6 = lv_label_create(ui_widget_1788150637703_1);
    lv_obj_clear_flag(ui_widget_1788150637703_6, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788150637703_6, "1:48");
    lv_obj_set_style_text_color(ui_widget_1788150637703_6, lv_color_hex(0x475569), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788150637703_6, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788150637703_6, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788150637703_6, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788150637703_6, 60);
    lv_obj_set_height(ui_widget_1788150637703_6, 16);
    lv_obj_set_pos(ui_widget_1788150637703_6, 20, 124);
    ui_widget_1788150637703_7 = lv_label_create(ui_widget_1788150637703_1);
    lv_obj_clear_flag(ui_widget_1788150637703_7, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788150637703_7, "4:04");
    lv_obj_set_style_text_color(ui_widget_1788150637703_7, lv_color_hex(0x475569), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788150637703_7, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788150637703_7, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788150637703_7, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788150637703_7, 60);
    lv_obj_set_height(ui_widget_1788150637703_7, 16);
    lv_obj_set_pos(ui_widget_1788150637703_7, 250, 124);
    ui_widget_1788150661250 = lv_img_create(parent);
    lv_img_set_src(ui_widget_1788150661250, &ui_icon_next);
    lv_obj_set_width(ui_widget_1788150661250, 36);
    lv_obj_set_height(ui_widget_1788150661250, 36);
    lv_obj_set_pos(ui_widget_1788150661250, 268, 292);
    ui_widget_1788153613119 = lv_img_create(parent);
    lv_img_set_src(ui_widget_1788153613119, &ui_icon_prev);
    lv_obj_set_width(ui_widget_1788153613119, 36);
    lv_obj_set_height(ui_widget_1788153613119, 36);
    lv_obj_set_pos(ui_widget_1788153613119, 96, 292);
    ui_widget_1788153643049 = lv_img_create(parent);
    lv_img_set_src(ui_widget_1788153643049, &ui_icon_play);
    lv_obj_set_width(ui_widget_1788153643049, 36);
    lv_obj_set_height(ui_widget_1788153643049, 36);
    lv_obj_set_pos(ui_widget_1788153643049, 182, 292);
    // Page: Page (2, 0) (grid 2, 0) → col=3, row=1
    ui_screen_1784282057501_tile_3_1 = lv_tileview_add_tile(ui_screen_1784282057501_tileview, 3, 1, LV_DIR_HOR);
    lv_obj_clear_flag(ui_screen_1784282057501_tile_3_1, LV_OBJ_FLAG_SCROLLABLE);
    parent = ui_screen_1784282057501_tile_3_1;
    // -- Test H2: Fully Opaque Card (zero alpha blending math) --
    ui_widget_1788153673036_1 = lv_obj_create(parent);
    lv_obj_set_style_bg_color(ui_widget_1788153673036_1, lv_color_hex(0x18181B), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153673036_1, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153673036_1, 16, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153673036_1, 0, LV_PART_MAIN);
    lv_obj_clear_flag(ui_widget_1788153673036_1, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788153673036_1, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_width(ui_widget_1788153673036_1, 330);
    lv_obj_set_height(ui_widget_1788153673036_1, 140);
    lv_obj_set_pos(ui_widget_1788153673036_1, 40, 80);
    // Reparented to HR Card (ui_widget_1788153673036_1) at (40, 80)
    lv_obj_set_style_pad_all(ui_widget_1788153673036_1, 0, LV_PART_MAIN);
    ui_widget_1788153673036_2 = lv_label_create(ui_widget_1788153673036_1);
    lv_obj_clear_flag(ui_widget_1788153673036_2, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153673036_2, "HEART RATE");
    lv_obj_set_style_text_color(ui_widget_1788153673036_2, lv_color_hex(0xF43F5E), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153673036_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153673036_2, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153673036_2, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153673036_2, 200);
    lv_obj_set_height(ui_widget_1788153673036_2, 20);
    lv_obj_set_pos(ui_widget_1788153673036_2, 20, 14);
    ui_widget_1788153673036_3 = lv_label_create(ui_widget_1788153673036_1);
    lv_obj_clear_flag(ui_widget_1788153673036_3, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153673036_3, "78");
    lv_obj_set_style_text_color(ui_widget_1788153673036_3, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153673036_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153673036_3, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153673036_3, &ui_font_montserrat_48, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153673036_3, 120);
    lv_obj_set_height(ui_widget_1788153673036_3, 48);
    lv_obj_set_pos(ui_widget_1788153673036_3, 20, 36);
    ui_widget_1788153673036_4 = lv_label_create(ui_widget_1788153673036_1);
    lv_obj_clear_flag(ui_widget_1788153673036_4, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153673036_4, "BPM");
    lv_obj_set_style_text_color(ui_widget_1788153673036_4, lv_color_hex(0xF43F5E), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153673036_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153673036_4, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153673036_4, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153673036_4, 60);
    lv_obj_set_height(ui_widget_1788153673036_4, 24);
    lv_obj_set_pos(ui_widget_1788153673036_4, 146, 56);
    ui_widget_1788153673036_5 = lv_label_create(ui_widget_1788153673036_1);
    lv_obj_clear_flag(ui_widget_1788153673036_5, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153673036_5, "Resting: 62 BPM - Normal Sinus");
    lv_obj_set_style_text_color(ui_widget_1788153673036_5, lv_color_hex(0x94A3B8), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153673036_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153673036_5, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153673036_5, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153673036_5, 280);
    lv_obj_set_height(ui_widget_1788153673036_5, 20);
    lv_obj_set_pos(ui_widget_1788153673036_5, 20, 96);
    // -- Test H2: Fully Opaque Card (zero alpha blending math) --
    ui_widget_1788153673036_6 = lv_obj_create(parent);
    lv_obj_set_style_bg_color(ui_widget_1788153673036_6, lv_color_hex(0x18181B), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153673036_6, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153673036_6, 16, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153673036_6, 0, LV_PART_MAIN);
    lv_obj_clear_flag(ui_widget_1788153673036_6, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788153673036_6, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_width(ui_widget_1788153673036_6, 156);
    lv_obj_set_height(ui_widget_1788153673036_6, 104);
    lv_obj_set_pos(ui_widget_1788153673036_6, 40, 234);
    // Reparented to SpO2 Card (ui_widget_1788153673036_6) at (40, 234)
    lv_obj_set_style_pad_all(ui_widget_1788153673036_6, 0, LV_PART_MAIN);
    ui_widget_1788153673036_7 = lv_label_create(ui_widget_1788153673036_6);
    lv_obj_clear_flag(ui_widget_1788153673036_7, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153673036_7, "SpO2 BLOOD");
    lv_obj_set_style_text_color(ui_widget_1788153673036_7, lv_color_hex(0x06B6D4), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153673036_7, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153673036_7, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153673036_7, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153673036_7, 130);
    lv_obj_set_height(ui_widget_1788153673036_7, 18);
    lv_obj_set_pos(ui_widget_1788153673036_7, 14, 10);
    ui_widget_1788153673036_8 = lv_label_create(ui_widget_1788153673036_6);
    lv_obj_clear_flag(ui_widget_1788153673036_8, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153673036_8, "98%");
    lv_obj_set_style_text_color(ui_widget_1788153673036_8, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153673036_8, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153673036_8, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153673036_8, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153673036_8, 130);
    lv_obj_set_height(ui_widget_1788153673036_8, 36);
    lv_obj_set_pos(ui_widget_1788153673036_8, 14, 32);
    ui_widget_1788153673036_9 = lv_label_create(ui_widget_1788153673036_6);
    lv_obj_clear_flag(ui_widget_1788153673036_9, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153673036_9, "Optimal Level");
    lv_obj_set_style_text_color(ui_widget_1788153673036_9, lv_color_hex(0x10B981), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153673036_9, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153673036_9, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153673036_9, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153673036_9, 130);
    lv_obj_set_height(ui_widget_1788153673036_9, 18);
    lv_obj_set_pos(ui_widget_1788153673036_9, 14, 72);
    // -- Test H2: Fully Opaque Card (zero alpha blending math) --
    ui_widget_1788153673036_10 = lv_obj_create(parent);
    lv_obj_set_style_bg_color(ui_widget_1788153673036_10, lv_color_hex(0x18181B), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153673036_10, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153673036_10, 16, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153673036_10, 0, LV_PART_MAIN);
    lv_obj_clear_flag(ui_widget_1788153673036_10, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788153673036_10, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_width(ui_widget_1788153673036_10, 156);
    lv_obj_set_height(ui_widget_1788153673036_10, 104);
    lv_obj_set_pos(ui_widget_1788153673036_10, 214, 234);
    // Reparented to Stress Card (ui_widget_1788153673036_10) at (214, 234)
    lv_obj_set_style_pad_all(ui_widget_1788153673036_10, 0, LV_PART_MAIN);
    ui_widget_1788153673036_11 = lv_label_create(ui_widget_1788153673036_10);
    lv_obj_clear_flag(ui_widget_1788153673036_11, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153673036_11, "STRESS LVL");
    lv_obj_set_style_text_color(ui_widget_1788153673036_11, lv_color_hex(0xF59E0B), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153673036_11, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153673036_11, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153673036_11, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153673036_11, 130);
    lv_obj_set_height(ui_widget_1788153673036_11, 18);
    lv_obj_set_pos(ui_widget_1788153673036_11, 14, 10);
    ui_widget_1788153673036_12 = lv_label_create(ui_widget_1788153673036_10);
    lv_obj_clear_flag(ui_widget_1788153673036_12, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153673036_12, "28");
    lv_obj_set_style_text_color(ui_widget_1788153673036_12, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153673036_12, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153673036_12, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153673036_12, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153673036_12, 130);
    lv_obj_set_height(ui_widget_1788153673036_12, 36);
    lv_obj_set_pos(ui_widget_1788153673036_12, 14, 32);
    ui_widget_1788153673036_13 = lv_label_create(ui_widget_1788153673036_10);
    lv_obj_clear_flag(ui_widget_1788153673036_13, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153673036_13, "Relaxed - Low");
    lv_obj_set_style_text_color(ui_widget_1788153673036_13, lv_color_hex(0x10B981), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153673036_13, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153673036_13, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153673036_13, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153673036_13, 130);
    lv_obj_set_height(ui_widget_1788153673036_13, 18);
    lv_obj_set_pos(ui_widget_1788153673036_13, 14, 72);
    ui_widget_1788153673036_14 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788153673036_14, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788153673036_14, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788153673036_14, lv_color_hex(0x0C221A), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153673036_14, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153673036_14, 18, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788153673036_14, lv_color_hex(0x10B981), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153673036_14, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788153673036_14_label = lv_label_create(ui_widget_1788153673036_14);
    lv_obj_add_flag(ui_widget_1788153673036_14_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788153673036_14_label, "Air Quality: 34 AQI - Good");
    lv_obj_set_style_text_color(ui_widget_1788153673036_14_label, lv_color_hex(0x10B981), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788153673036_14_label);
    lv_obj_set_width(ui_widget_1788153673036_14, 330);
    lv_obj_set_height(ui_widget_1788153673036_14, 48);
    lv_obj_set_pos(ui_widget_1788153673036_14, 40, 350);
    // Page: Page (0, -1) (grid 0, -1) → col=1, row=0
    ui_screen_1784282057501_tile_1_0 = lv_tileview_add_tile(ui_screen_1784282057501_tileview, 1, 0, LV_DIR_VER);
    lv_obj_clear_flag(ui_screen_1784282057501_tile_1_0, LV_OBJ_FLAG_SCROLLABLE);
    parent = ui_screen_1784282057501_tile_1_0;
    ui_widget_1788153683900_1 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788153683900_1, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153683900_1, "CONTROL CENTER");
    lv_obj_set_style_text_color(ui_widget_1788153683900_1, lv_color_hex(0x38BDF8), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153683900_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153683900_1, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153683900_1, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153683900_1, 310);
    lv_obj_set_height(ui_widget_1788153683900_1, 22);
    lv_obj_set_pos(ui_widget_1788153683900_1, 50, 60);
    ui_widget_1788153683900_2 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788153683900_2, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153683900_2, "Brightness");
    lv_obj_set_style_text_color(ui_widget_1788153683900_2, lv_color_hex(0xF59E0B), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153683900_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153683900_2, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153683900_2, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153683900_2, 140);
    lv_obj_set_height(ui_widget_1788153683900_2, 20);
    lv_obj_set_pos(ui_widget_1788153683900_2, 50, 88);
    ui_widget_1788153683900_3 = lv_slider_create(parent);
    lv_slider_set_range(ui_widget_1788153683900_3, 0, 100);
    lv_slider_set_value(ui_widget_1788153683900_3, 75, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(ui_widget_1788153683900_3, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788153683900_3, lv_color_hex(0xF59E0B), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_widget_1788153683900_3, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788153683900_3, 310);
    lv_obj_set_height(ui_widget_1788153683900_3, 24);
    lv_obj_set_pos(ui_widget_1788153683900_3, 50, 112);
    ui_widget_1788153683900_4 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788153683900_4, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153683900_4, "Sound & Volume");
    lv_obj_set_style_text_color(ui_widget_1788153683900_4, lv_color_hex(0x06B6D4), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153683900_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153683900_4, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153683900_4, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153683900_4, 140);
    lv_obj_set_height(ui_widget_1788153683900_4, 20);
    lv_obj_set_pos(ui_widget_1788153683900_4, 50, 146);
    ui_widget_1788153683900_5 = lv_slider_create(parent);
    lv_slider_set_range(ui_widget_1788153683900_5, 0, 100);
    lv_slider_set_value(ui_widget_1788153683900_5, 65, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(ui_widget_1788153683900_5, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788153683900_5, lv_color_hex(0x06B6D4), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_widget_1788153683900_5, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788153683900_5, 310);
    lv_obj_set_height(ui_widget_1788153683900_5, 24);
    lv_obj_set_pos(ui_widget_1788153683900_5, 50, 170);
    ui_widget_1788153683900_6 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788153683900_6, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788153683900_6, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788153683900_6, lv_color_hex(0x0C2236), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153683900_6, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153683900_6, 20, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788153683900_6, lv_color_hex(0x38BDF8), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153683900_6, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788153683900_6_label = lv_label_create(ui_widget_1788153683900_6);
    lv_obj_add_flag(ui_widget_1788153683900_6_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788153683900_6_label, "Button");
    lv_obj_set_style_text_color(ui_widget_1788153683900_6_label, lv_color_hex(0x38BDF8), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788153683900_6_label);
    lv_obj_set_width(ui_widget_1788153683900_6, 102);
    lv_obj_set_height(ui_widget_1788153683900_6, 80);
    lv_obj_set_pos(ui_widget_1788153683900_6, 40, 214);
    ui_widget_1788153683900_7 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788153683900_7, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788153683900_7, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788153683900_7, lv_color_hex(0x0D1E38), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153683900_7, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153683900_7, 20, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788153683900_7, lv_color_hex(0x3B82F6), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153683900_7, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788153683900_7_label = lv_label_create(ui_widget_1788153683900_7);
    lv_obj_add_flag(ui_widget_1788153683900_7_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788153683900_7_label, "Button");
    lv_obj_set_style_text_color(ui_widget_1788153683900_7_label, lv_color_hex(0x3B82F6), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788153683900_7_label);
    lv_obj_set_width(ui_widget_1788153683900_7, 102);
    lv_obj_set_height(ui_widget_1788153683900_7, 80);
    lv_obj_set_pos(ui_widget_1788153683900_7, 154, 214);
    ui_widget_1788153683900_8 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788153683900_8, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788153683900_8, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788153683900_8, lv_color_hex(0x1B1236), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153683900_8, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153683900_8, 20, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788153683900_8, lv_color_hex(0x8B5CF6), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153683900_8, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788153683900_8_label = lv_label_create(ui_widget_1788153683900_8);
    lv_obj_add_flag(ui_widget_1788153683900_8_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788153683900_8_label, "Button");
    lv_obj_set_style_text_color(ui_widget_1788153683900_8_label, lv_color_hex(0x8B5CF6), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788153683900_8_label);
    lv_obj_set_width(ui_widget_1788153683900_8, 102);
    lv_obj_set_height(ui_widget_1788153683900_8, 80);
    lv_obj_set_pos(ui_widget_1788153683900_8, 268, 214);
    ui_widget_1788153683900_9 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788153683900_9, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788153683900_9, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788153683900_9, lv_color_hex(0x0C261E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153683900_9, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153683900_9, 20, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788153683900_9, lv_color_hex(0x10B981), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153683900_9, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788153683900_9_label = lv_label_create(ui_widget_1788153683900_9);
    lv_obj_add_flag(ui_widget_1788153683900_9_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788153683900_9_label, "Rotate");
    lv_obj_set_style_text_color(ui_widget_1788153683900_9_label, lv_color_hex(0x10B981), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788153683900_9_label);
    lv_obj_set_width(ui_widget_1788153683900_9, 102);
    lv_obj_set_height(ui_widget_1788153683900_9, 80);
    lv_obj_set_pos(ui_widget_1788153683900_9, 40, 308);
    ui_widget_1788153683900_10 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788153683900_10, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788153683900_10, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788153683900_10, lv_color_hex(0x281C0C), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153683900_10, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153683900_10, 20, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788153683900_10, lv_color_hex(0xF59E0B), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153683900_10, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788153683900_10_label = lv_label_create(ui_widget_1788153683900_10);
    lv_obj_add_flag(ui_widget_1788153683900_10_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788153683900_10_label, "Torch");
    lv_obj_set_style_text_color(ui_widget_1788153683900_10_label, lv_color_hex(0xF59E0B), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788153683900_10_label);
    lv_obj_set_width(ui_widget_1788153683900_10, 102);
    lv_obj_set_height(ui_widget_1788153683900_10, 80);
    lv_obj_set_pos(ui_widget_1788153683900_10, 154, 308);
    ui_widget_1788153683900_11 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788153683900_11, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788153683900_11, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788153683900_11, lv_color_hex(0x1E293B), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153683900_11, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153683900_11, 20, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788153683900_11, lv_color_hex(0x64748B), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153683900_11, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788153683900_11_label = lv_label_create(ui_widget_1788153683900_11);
    lv_obj_add_flag(ui_widget_1788153683900_11_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788153683900_11_label, "DND");
    lv_obj_set_style_text_color(ui_widget_1788153683900_11_label, lv_color_hex(0x94A3B8), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788153683900_11_label);
    lv_obj_set_width(ui_widget_1788153683900_11, 102);
    lv_obj_set_height(ui_widget_1788153683900_11, 80);
    lv_obj_set_pos(ui_widget_1788153683900_11, 268, 308);
    // -- Smart Bake: pre-rendered rect (zero CPU math on ESP32-S3) --
    ui_widget_1788368710091 = lv_img_create(parent);
    lv_img_set_src(ui_widget_1788368710091, &ui_baked_rect_rect_49);
    lv_obj_clear_flag(ui_widget_1788368710091, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788368710091, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_width(ui_widget_1788368710091, 56);
    lv_obj_set_height(ui_widget_1788368710091, 56);
    lv_obj_set_pos(ui_widget_1788368710091, 324, 36);
    ui_widget_1788368692619 = lv_img_create(parent);
    lv_obj_add_flag(ui_widget_1788368692619, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui_widget_1788368692619, &ui_icon_gear);
    lv_obj_set_width(ui_widget_1788368692619, 36);
    lv_obj_set_height(ui_widget_1788368692619, 36);
    lv_obj_set_pos(ui_widget_1788368692619, 334, 46);
    lv_obj_add_flag(ui_widget_1788368692619, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788368692619, ui_event_widget_1788368692619, LV_EVENT_CLICKED, NULL);
    ui_widget_1788368973054 = lv_img_create(parent);
    lv_img_set_src(ui_widget_1788368973054, &ui_icon_wifi);
    lv_obj_set_width(ui_widget_1788368973054, 36);
    lv_obj_set_height(ui_widget_1788368973054, 36);
    lv_obj_set_pos(ui_widget_1788368973054, 72, 234);
    ui_widget_1788369001033 = lv_img_create(parent);
    lv_img_set_src(ui_widget_1788369001033, &ui_icon_bluetooth);
    lv_obj_set_width(ui_widget_1788369001033, 36);
    lv_obj_set_height(ui_widget_1788369001033, 36);
    lv_obj_set_pos(ui_widget_1788369001033, 184, 234);
    ui_widget_1788369031316 = lv_img_create(parent);
    lv_img_set_src(ui_widget_1788369031316, &ui_icon_ble);
    lv_obj_set_width(ui_widget_1788369031316, 36);
    lv_obj_set_height(ui_widget_1788369031316, 36);
    lv_obj_set_pos(ui_widget_1788369031316, 300, 236);
    // Page: Page (-1, 0) (grid -1, 0) → col=0, row=1
    ui_screen_1784282057501_tile_0_1 = lv_tileview_add_tile(ui_screen_1784282057501_tileview, 0, 1, LV_DIR_HOR);
    lv_obj_clear_flag(ui_screen_1784282057501_tile_0_1, LV_OBJ_FLAG_SCROLLABLE);
    parent = ui_screen_1784282057501_tile_0_1;
    ui_widget_1788153658670_1 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788153658670_1, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153658670_1, "ACTIVITY RINGS");
    lv_obj_set_style_text_color(ui_widget_1788153658670_1, lv_color_hex(0x10B981), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788153658670_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788153658670_1, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788153658670_1, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788153658670_1, 310);
    lv_obj_set_height(ui_widget_1788153658670_1, 24);
    lv_obj_set_pos(ui_widget_1788153658670_1, 50, 60);
    // -- Activity Rings Container --
    ui_widget_1788153658670_2 = lv_obj_create(parent);
    lv_obj_clear_flag(ui_widget_1788153658670_2, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_opa(ui_widget_1788153658670_2, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153658670_2, 0, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788153658670_2_r1 = lv_arc_create(ui_widget_1788153658670_2);
    lv_obj_set_size(ui_widget_1788153658670_2_r1, 200, 200);
    lv_obj_center(ui_widget_1788153658670_2_r1);
    lv_arc_set_range(ui_widget_1788153658670_2_r1, 0, 100);
    lv_arc_set_value(ui_widget_1788153658670_2_r1, 84);
    lv_arc_set_bg_angles(ui_widget_1788153658670_2_r1, 135, 45);
    lv_obj_set_style_arc_color(ui_widget_1788153658670_2_r1, lv_color_hex(0x132E22), LV_PART_MAIN);
    lv_obj_set_style_arc_color(ui_widget_1788153658670_2_r1, lv_color_hex(0x10B981), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(ui_widget_1788153658670_2_r1, 0, LV_PART_MAIN);
    lv_obj_set_style_arc_width(ui_widget_1788153658670_2_r1, 14, LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(ui_widget_1788153658670_2_r1, false, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(ui_widget_1788153658670_2_r1, false, LV_PART_INDICATOR);
    lv_obj_remove_style(ui_widget_1788153658670_2_r1, NULL, LV_PART_KNOB);
    lv_obj_clear_flag(ui_widget_1788153658670_2_r1, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *ui_widget_1788153658670_2_r2 = lv_arc_create(ui_widget_1788153658670_2);
    lv_obj_set_size(ui_widget_1788153658670_2_r2, 164, 164);
    lv_obj_center(ui_widget_1788153658670_2_r2);
    lv_arc_set_range(ui_widget_1788153658670_2_r2, 0, 100);
    lv_arc_set_value(ui_widget_1788153658670_2_r2, 68);
    lv_arc_set_bg_angles(ui_widget_1788153658670_2_r2, 135, 45);
    lv_obj_set_style_arc_color(ui_widget_1788153658670_2_r2, lv_color_hex(0x2E230E), LV_PART_MAIN);
    lv_obj_set_style_arc_color(ui_widget_1788153658670_2_r2, lv_color_hex(0xF59E0B), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(ui_widget_1788153658670_2_r2, 0, LV_PART_MAIN);
    lv_obj_set_style_arc_width(ui_widget_1788153658670_2_r2, 12, LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(ui_widget_1788153658670_2_r2, false, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(ui_widget_1788153658670_2_r2, false, LV_PART_INDICATOR);
    lv_obj_remove_style(ui_widget_1788153658670_2_r2, NULL, LV_PART_KNOB);
    lv_obj_clear_flag(ui_widget_1788153658670_2_r2, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *ui_widget_1788153658670_2_r3 = lv_arc_create(ui_widget_1788153658670_2);
    lv_obj_set_size(ui_widget_1788153658670_2_r3, 132, 132);
    lv_obj_center(ui_widget_1788153658670_2_r3);
    lv_arc_set_range(ui_widget_1788153658670_2_r3, 0, 100);
    lv_arc_set_value(ui_widget_1788153658670_2_r3, 75);
    lv_arc_set_bg_angles(ui_widget_1788153658670_2_r3, 135, 45);
    lv_obj_set_style_arc_color(ui_widget_1788153658670_2_r3, lv_color_hex(0x0D2733), LV_PART_MAIN);
    lv_obj_set_style_arc_color(ui_widget_1788153658670_2_r3, lv_color_hex(0x06B6D4), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(ui_widget_1788153658670_2_r3, 0, LV_PART_MAIN);
    lv_obj_set_style_arc_width(ui_widget_1788153658670_2_r3, 10, LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(ui_widget_1788153658670_2_r3, false, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(ui_widget_1788153658670_2_r3, false, LV_PART_INDICATOR);
    lv_obj_remove_style(ui_widget_1788153658670_2_r3, NULL, LV_PART_KNOB);
    lv_obj_clear_flag(ui_widget_1788153658670_2_r3, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *ui_widget_1788153658670_2_center_lbl = lv_label_create(ui_widget_1788153658670_2);
    lv_obj_clear_flag(ui_widget_1788153658670_2_center_lbl, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788153658670_2_center_lbl, "84%");
    lv_obj_set_style_text_color(ui_widget_1788153658670_2_center_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788153658670_2_center_lbl);
    lv_obj_set_width(ui_widget_1788153658670_2, 200);
    lv_obj_set_height(ui_widget_1788153658670_2, 200);
    lv_obj_set_pos(ui_widget_1788153658670_2, 104, 90);
    ui_widget_1788153658670_3 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788153658670_3, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788153658670_3, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788153658670_3, lv_color_hex(0x0C1E2E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153658670_3, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153658670_3, 18, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788153658670_3, lv_color_hex(0x10B981), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153658670_3, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788153658670_3_label = lv_label_create(ui_widget_1788153658670_3);
    lv_obj_add_flag(ui_widget_1788153658670_3_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788153658670_3_label, "540 kcal\nActive");
    lv_obj_set_style_text_color(ui_widget_1788153658670_3_label, lv_color_hex(0x10B981), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788153658670_3_label);
    lv_obj_set_width(ui_widget_1788153658670_3, 102);
    lv_obj_set_height(ui_widget_1788153658670_3, 76);
    lv_obj_set_pos(ui_widget_1788153658670_3, 40, 300);
    ui_widget_1788153658670_4 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788153658670_4, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788153658670_4, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788153658670_4, lv_color_hex(0x1E1A0C), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153658670_4, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153658670_4, 18, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788153658670_4, lv_color_hex(0xF59E0B), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153658670_4, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788153658670_4_label = lv_label_create(ui_widget_1788153658670_4);
    lv_obj_add_flag(ui_widget_1788153658670_4_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788153658670_4_label, "42 min\nExercise");
    lv_obj_set_style_text_color(ui_widget_1788153658670_4_label, lv_color_hex(0xF59E0B), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788153658670_4_label);
    lv_obj_set_width(ui_widget_1788153658670_4, 102);
    lv_obj_set_height(ui_widget_1788153658670_4, 76);
    lv_obj_set_pos(ui_widget_1788153658670_4, 154, 300);
    ui_widget_1788153658670_5 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788153658670_5, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788153658670_5, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788153658670_5, lv_color_hex(0x0C1A2E), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153658670_5, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153658670_5, 18, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788153658670_5, lv_color_hex(0x06B6D4), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788153658670_5, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788153658670_5_label = lv_label_create(ui_widget_1788153658670_5);
    lv_obj_add_flag(ui_widget_1788153658670_5_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788153658670_5_label, "9 / 12 h\nStand");
    lv_obj_set_style_text_color(ui_widget_1788153658670_5_label, lv_color_hex(0x06B6D4), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788153658670_5_label);
    lv_obj_set_width(ui_widget_1788153658670_5, 102);
    lv_obj_set_height(ui_widget_1788153658670_5, 76);
    lv_obj_set_pos(ui_widget_1788153658670_5, 268, 300);
    ui_widget_1788153658670_6 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788153658670_6, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788153658670_6, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788153658670_6, lv_color_hex(0x3B82F6), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788153658670_6, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788153658670_6, lv_color_hex(0x059669), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(ui_widget_1788153658670_6, lv_color_hex(0x047857), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(ui_widget_1788153658670_6, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788153658670_6, 24, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788153658670_6_label = lv_label_create(ui_widget_1788153658670_6);
    lv_obj_add_flag(ui_widget_1788153658670_6_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788153658670_6_label, "Start Workout");
    lv_obj_set_style_text_color(ui_widget_1788153658670_6_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788153658670_6_label);
    lv_obj_set_width(ui_widget_1788153658670_6, 300);
    lv_obj_set_height(ui_widget_1788153658670_6, 48);
    lv_obj_set_pos(ui_widget_1788153658670_6, 54, 386);
    // Set initial focus tile to main page
    lv_obj_update_layout(ui_screen_1784282057501);
    lv_obj_set_tile_id(ui_screen_1784282057501_tileview, 1, 1, LV_ANIM_OFF);
    lv_obj_add_event_cb(ui_screen_1784282057501_tileview, ui_tileview_scroll_cb_screen_1784282057501, LV_EVENT_SCROLL_END, NULL);
    lv_obj_add_event_cb(ui_screen_1784282057501_tileview, ui_tileview_scroll_cb_screen_1784282057501, LV_EVENT_SCROLL_BEGIN, NULL);

    // Persistent / Overlay widgets
    parent = ui_screen_1784282057501;
    ui_widget_1788446254269 = lv_obj_create(parent);
    lv_obj_add_flag(ui_widget_1788446254269, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_widget_1788446254269, LV_OBJ_FLAG_FLOATING);
    lv_obj_clear_flag(ui_widget_1788446254269, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788446254269, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_ext_click_area(ui_widget_1788446254269, 15);
    lv_obj_set_style_bg_color(ui_widget_1788446254269, lv_color_hex(0xCBD5E1), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788446254269, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788446254269, 3, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788446254269, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788446254269, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_widget_1788446254269, ui_event_widget_1788446254269_navbar, LV_EVENT_ALL, NULL);
    lv_obj_set_width(ui_widget_1788446254269, 140);
    lv_obj_set_height(ui_widget_1788446254269, 6);
    lv_obj_align(ui_widget_1788446254269, LV_ALIGN_BOTTOM_MID, 0, -8);
    lv_obj_move_foreground(ui_widget_1788446254269);
}

lv_obj_t *ui_screen_1788372024143 = NULL;
lv_obj_t *ui_widget_1788372031828_1;
lv_obj_t *ui_widget_1788372031828_6;
lv_obj_t *ui_widget_1788372031828_7;
lv_obj_t *ui_widget_1788372031828_14;
lv_obj_t *ui_widget_1788372031828_28;
lv_obj_t *ui_widget_1788372031828_29;
lv_obj_t *ui_widget_1788372031828_36;
lv_obj_t *ui_widget_1788372031828_43;
lv_obj_t *ui_widget_1788372031828_50;
lv_obj_t *ui_widget_1788372031828_51;
lv_obj_t *ui_widget_1788372031828_58;
lv_obj_t *ui_widget_1788372031828_65;
lv_obj_t *ui_widget_1788372031828_72;
lv_obj_t *ui_widget_1788372031828_73;
lv_obj_t *ui_widget_1788372031828_80;
lv_obj_t *ui_widget_1788372031828_87;
lv_obj_t *ui_widget_1788372031828_94;
lv_obj_t *ui_widget_1788372031828_101;
lv_obj_t *ui_widget_1788372031828_2;
lv_obj_t *ui_widget_1788372031828_8;
lv_obj_t *ui_widget_1788372031828_15;
lv_obj_t *ui_widget_1788372031828_30;
lv_obj_t *ui_widget_1788372031828_37;
lv_obj_t *ui_widget_1788372031828_44;
lv_obj_t *ui_widget_1788372031828_52;
lv_obj_t *ui_widget_1788372031828_59;
lv_obj_t *ui_widget_1788372031828_66;
lv_obj_t *ui_widget_1788372031828_74;
lv_obj_t *ui_widget_1788372031828_81;
lv_obj_t *ui_widget_1788372031828_88;
lv_obj_t *ui_widget_1788372031828_95;
lv_obj_t *ui_widget_1788372031828_3;
lv_obj_t *ui_widget_1788372031828_9;
lv_obj_t *ui_widget_1788372031828_16;
lv_obj_t *ui_widget_1788372031828_31;
lv_obj_t *ui_widget_1788372031828_38;
lv_obj_t *ui_widget_1788372031828_45;
lv_obj_t *ui_widget_1788372031828_53;
lv_obj_t *ui_widget_1788372031828_60;
lv_obj_t *ui_widget_1788372031828_67;
lv_obj_t *ui_widget_1788372031828_75;
lv_obj_t *ui_widget_1788372031828_82;
lv_obj_t *ui_widget_1788372031828_89;
lv_obj_t *ui_widget_1788372031828_96;
lv_obj_t *ui_widget_1788372031828_4;
lv_obj_t *ui_widget_1788372031828_10;
lv_obj_t *ui_widget_1788372031828_17;
lv_obj_t *ui_widget_1788372031828_32;
lv_obj_t *ui_widget_1788372031828_39;
lv_obj_t *ui_widget_1788372031828_46;
lv_obj_t *ui_widget_1788372031828_54;
lv_obj_t *ui_widget_1788372031828_61;
lv_obj_t *ui_widget_1788372031828_68;
lv_obj_t *ui_widget_1788372031828_76;
lv_obj_t *ui_widget_1788372031828_83;
lv_obj_t *ui_widget_1788372031828_90;
lv_obj_t *ui_widget_1788372031828_97;
lv_obj_t *ui_widget_1788372031828_5;
lv_obj_t *ui_widget_1788372031828_11;
lv_obj_t *ui_widget_1788372031828_18;
lv_obj_t *ui_widget_1788372031828_33;
lv_obj_t *ui_widget_1788372031828_40;
lv_obj_t *ui_widget_1788372031828_47;
lv_obj_t *ui_widget_1788372031828_55;
lv_obj_t *ui_widget_1788372031828_62;
lv_obj_t *ui_widget_1788372031828_69;
lv_obj_t *ui_widget_1788372031828_77;
lv_obj_t *ui_widget_1788372031828_84;
lv_obj_t *ui_widget_1788372031828_91;
lv_obj_t *ui_widget_1788372031828_98;
lv_obj_t *ui_widget_1788372031828_12;
lv_obj_t *ui_widget_1788372031828_19;
lv_obj_t *ui_widget_1788372031828_34;
lv_obj_t *ui_widget_1788372031828_41;
lv_obj_t *ui_widget_1788372031828_48;
lv_obj_t *ui_widget_1788372031828_56;
lv_obj_t *ui_widget_1788372031828_63;
lv_obj_t *ui_widget_1788372031828_70;
lv_obj_t *ui_widget_1788372031828_78;
lv_obj_t *ui_widget_1788372031828_85;
lv_obj_t *ui_widget_1788372031828_92;
lv_obj_t *ui_widget_1788372031828_99;
lv_obj_t *ui_widget_1788372031828_13;
lv_obj_t *ui_widget_1788372031828_20;
lv_obj_t *ui_widget_1788372031828_35;
lv_obj_t *ui_widget_1788372031828_42;
lv_obj_t *ui_widget_1788372031828_49;
lv_obj_t *ui_widget_1788372031828_57;
lv_obj_t *ui_widget_1788372031828_64;
lv_obj_t *ui_widget_1788372031828_71;
lv_obj_t *ui_widget_1788372031828_79;
lv_obj_t *ui_widget_1788372031828_86;
lv_obj_t *ui_widget_1788372031828_93;
lv_obj_t *ui_widget_1788372031828_100;
lv_obj_t *ui_widget_1788446248373;
lv_obj_t *ui_screen_1788372024143_sbsplit_1784791335829_clock;
lv_obj_t *ui_screen_1788372024143_sbsplit_1784791335829_wifi;
lv_obj_t *ui_screen_1788372024143_sbsplit_1784791335829_battery;
lv_obj_t *ui_screen_1788372024143_sbsplit_1784791335829_battery_bar;
lv_obj_t *ui_screen_1788372024143_sbsplit_1784791335829_battery_lbl;

void ui_screen_1788372024143_screen_init(void) {
    ui_screen_1788372024143 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_screen_1788372024143, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_screen_1788372024143, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788372024143, 255, LV_PART_MAIN);

    lv_obj_add_event_cb(ui_screen_1788372024143, ui_event_screen_1788372024143_screen, LV_EVENT_ALL, NULL);

    lv_obj_t *parent = ui_screen_1788372024143;

    // Inner scroll container for body content (strictly clipped below status bar)
    lv_obj_t *ui_screen_1788372024143_scroll_cont = lv_obj_create(ui_screen_1788372024143);
    lv_obj_set_pos(ui_screen_1788372024143_scroll_cont, 0, 28);
    lv_obj_set_size(ui_screen_1788372024143_scroll_cont, LV_PCT(100), LV_PCT(100));
    lv_obj_add_flag(ui_screen_1788372024143_scroll_cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(ui_screen_1788372024143_scroll_cont, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_scroll_dir(ui_screen_1788372024143_scroll_cont, LV_DIR_VER);
    lv_obj_add_flag(ui_screen_1788372024143_scroll_cont, LV_OBJ_FLAG_SCROLL_ELASTIC);
    lv_obj_set_scroll_snap_y(ui_screen_1788372024143_scroll_cont, LV_SCROLL_SNAP_NONE);
    lv_obj_set_style_bg_opa(ui_screen_1788372024143_scroll_cont, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788372024143_scroll_cont, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788372024143_scroll_cont, 0, LV_PART_MAIN);
    parent = ui_screen_1788372024143_scroll_cont;
    ui_widget_1788372031828_6 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_6, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_6, "CONNECTIVITY");
    lv_obj_set_style_text_color(ui_widget_1788372031828_6, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_6, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_6, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_6, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_6, 300);
    lv_obj_set_height(ui_widget_1788372031828_6, 20);
    lv_obj_set_pos(ui_widget_1788372031828_6, 16, 140);
    // Phase 5: Transparent hitbox proxy for baked widget "settings_wifi_bg_1828_7"
    lv_obj_t *proxy_ui_widget_1788372031828_7 = lv_obj_create(parent);
    lv_obj_set_pos(proxy_ui_widget_1788372031828_7, 0, 164);
    lv_obj_set_size(proxy_ui_widget_1788372031828_7, 410, 52);
    lv_obj_set_style_bg_opa(proxy_ui_widget_1788372031828_7, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(proxy_ui_widget_1788372031828_7, 0, LV_PART_MAIN);
    lv_obj_add_flag(proxy_ui_widget_1788372031828_7, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(proxy_ui_widget_1788372031828_7, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(proxy_ui_widget_1788372031828_7, ui_event_proxy_widget_1788372031828_7, LV_EVENT_ALL, NULL);

    // Phase 5: Transparent hitbox proxy for baked widget "settings_bt_bg_1828_14"
    lv_obj_t *proxy_ui_widget_1788372031828_14 = lv_obj_create(parent);
    lv_obj_set_pos(proxy_ui_widget_1788372031828_14, 0, 216);
    lv_obj_set_size(proxy_ui_widget_1788372031828_14, 410, 52);
    lv_obj_set_style_bg_opa(proxy_ui_widget_1788372031828_14, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(proxy_ui_widget_1788372031828_14, 0, LV_PART_MAIN);
    lv_obj_add_flag(proxy_ui_widget_1788372031828_14, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(proxy_ui_widget_1788372031828_14, LV_OBJ_FLAG_SCROLLABLE);

    ui_widget_1788372031828_28 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_28, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_28, "DEVICE");
    lv_obj_set_style_text_color(ui_widget_1788372031828_28, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_28, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_28, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_28, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_28, 300);
    lv_obj_set_height(ui_widget_1788372031828_28, 20);
    lv_obj_set_pos(ui_widget_1788372031828_28, 14, 280);
    // Phase 5: Transparent hitbox proxy for baked widget "settings_battery_bg_1828_29"
    lv_obj_t *proxy_ui_widget_1788372031828_29 = lv_obj_create(parent);
    lv_obj_set_pos(proxy_ui_widget_1788372031828_29, -1, 305);
    lv_obj_set_size(proxy_ui_widget_1788372031828_29, 410, 52);
    lv_obj_set_style_bg_opa(proxy_ui_widget_1788372031828_29, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(proxy_ui_widget_1788372031828_29, 0, LV_PART_MAIN);
    lv_obj_add_flag(proxy_ui_widget_1788372031828_29, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(proxy_ui_widget_1788372031828_29, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(proxy_ui_widget_1788372031828_29, ui_event_proxy_widget_1788372031828_29, LV_EVENT_ALL, NULL);

    // Phase 5: Transparent hitbox proxy for baked widget "settings_sound_bg_1828_43"
    lv_obj_t *proxy_ui_widget_1788372031828_43 = lv_obj_create(parent);
    lv_obj_set_pos(proxy_ui_widget_1788372031828_43, -1, 409);
    lv_obj_set_size(proxy_ui_widget_1788372031828_43, 410, 52);
    lv_obj_set_style_bg_opa(proxy_ui_widget_1788372031828_43, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(proxy_ui_widget_1788372031828_43, 0, LV_PART_MAIN);
    lv_obj_add_flag(proxy_ui_widget_1788372031828_43, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(proxy_ui_widget_1788372031828_43, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(proxy_ui_widget_1788372031828_43, ui_event_proxy_widget_1788372031828_43, LV_EVENT_ALL, NULL);

    ui_widget_1788372031828_50 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_50, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_50, "PERSONALIZATION");
    lv_obj_set_style_text_color(ui_widget_1788372031828_50, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_50, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_50, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_50, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_50, 300);
    lv_obj_set_height(ui_widget_1788372031828_50, 20);
    lv_obj_set_pos(ui_widget_1788372031828_50, 18, 472);
    // Phase 5: Transparent hitbox proxy for baked widget "settings_theme_bg_1828_51"
    lv_obj_t *proxy_ui_widget_1788372031828_51 = lv_obj_create(parent);
    lv_obj_set_pos(proxy_ui_widget_1788372031828_51, 2, 496);
    lv_obj_set_size(proxy_ui_widget_1788372031828_51, 410, 52);
    lv_obj_set_style_bg_opa(proxy_ui_widget_1788372031828_51, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(proxy_ui_widget_1788372031828_51, 0, LV_PART_MAIN);
    lv_obj_add_flag(proxy_ui_widget_1788372031828_51, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(proxy_ui_widget_1788372031828_51, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(proxy_ui_widget_1788372031828_51, ui_event_proxy_widget_1788372031828_51, LV_EVENT_ALL, NULL);

    // Phase 5: Transparent hitbox proxy for baked widget "settings_wallpaper_bg_1828_58"
    lv_obj_t *proxy_ui_widget_1788372031828_58 = lv_obj_create(parent);
    lv_obj_set_pos(proxy_ui_widget_1788372031828_58, 2, 548);
    lv_obj_set_size(proxy_ui_widget_1788372031828_58, 410, 52);
    lv_obj_set_style_bg_opa(proxy_ui_widget_1788372031828_58, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(proxy_ui_widget_1788372031828_58, 0, LV_PART_MAIN);
    lv_obj_add_flag(proxy_ui_widget_1788372031828_58, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(proxy_ui_widget_1788372031828_58, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(proxy_ui_widget_1788372031828_58, ui_event_proxy_widget_1788372031828_58, LV_EVENT_ALL, NULL);

    ui_widget_1788372031828_72 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_72, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_72, "SYSTEM");
    lv_obj_set_style_text_color(ui_widget_1788372031828_72, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_72, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_72, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_72, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_72, 300);
    lv_obj_set_height(ui_widget_1788372031828_72, 20);
    lv_obj_set_pos(ui_widget_1788372031828_72, 16, 656);
    // Phase 5: Transparent hitbox proxy for baked widget "settings_about_bg_1828_94"
    lv_obj_t *proxy_ui_widget_1788372031828_94 = lv_obj_create(parent);
    lv_obj_set_pos(proxy_ui_widget_1788372031828_94, 1, 836);
    lv_obj_set_size(proxy_ui_widget_1788372031828_94, 410, 52);
    lv_obj_set_style_bg_opa(proxy_ui_widget_1788372031828_94, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(proxy_ui_widget_1788372031828_94, 0, LV_PART_MAIN);
    lv_obj_add_flag(proxy_ui_widget_1788372031828_94, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(proxy_ui_widget_1788372031828_94, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(proxy_ui_widget_1788372031828_94, ui_event_proxy_widget_1788372031828_94, LV_EVENT_ALL, NULL);

    ui_widget_1788372031828_101 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_101, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_101, "WatchForge OS 1.0  -  LVGL v8");
    lv_obj_set_style_text_color(ui_widget_1788372031828_101, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_101, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_101, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_101, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_101, 410);
    lv_obj_set_height(ui_widget_1788372031828_101, 20);
    lv_obj_set_pos(ui_widget_1788372031828_101, 0, 906);
    ui_widget_1788372031828_2 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_2, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_2, "Settings");
    lv_obj_set_style_text_color(ui_widget_1788372031828_2, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_2, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_2, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_2, 200);
    lv_obj_set_height(ui_widget_1788372031828_2, 32);
    lv_obj_set_pos(ui_widget_1788372031828_2, 42, 40);
    ui_widget_1788372031828_9 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_9, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_9, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_widget_1788372031828_9, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_9, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_9, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_9, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_9, 30);
    lv_obj_set_height(ui_widget_1788372031828_9, 20);
    lv_obj_set_pos(ui_widget_1788372031828_9, 16, 180);
    ui_widget_1788372031828_16 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_16, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_16, LV_SYMBOL_BLUETOOTH);
    lv_obj_set_style_text_color(ui_widget_1788372031828_16, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_16, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_16, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_16, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_16, 30);
    lv_obj_set_height(ui_widget_1788372031828_16, 20);
    lv_obj_set_pos(ui_widget_1788372031828_16, 16, 232);
    ui_widget_1788372031828_31 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_31, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_31, LV_SYMBOL_BATTERY_FULL);
    lv_obj_set_style_text_color(ui_widget_1788372031828_31, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_31, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_31, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_31, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_31, 30);
    lv_obj_set_height(ui_widget_1788372031828_31, 20);
    lv_obj_set_pos(ui_widget_1788372031828_31, 14, 320);
    ui_widget_1788372031828_38 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_38, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_38, LV_SYMBOL_EYE_OPEN);
    lv_obj_set_style_text_color(ui_widget_1788372031828_38, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_38, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_38, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_38, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_38, 30);
    lv_obj_set_height(ui_widget_1788372031828_38, 20);
    lv_obj_set_pos(ui_widget_1788372031828_38, 14, 372);
    ui_widget_1788372031828_45 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_45, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_45, LV_SYMBOL_BELL);
    lv_obj_set_style_text_color(ui_widget_1788372031828_45, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_45, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_45, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_45, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_45, 30);
    lv_obj_set_height(ui_widget_1788372031828_45, 20);
    lv_obj_set_pos(ui_widget_1788372031828_45, 14, 424);
    ui_widget_1788372031828_53 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_53, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_53, LV_SYMBOL_IMAGE);
    lv_obj_set_style_text_color(ui_widget_1788372031828_53, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_53, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_53, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_53, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_53, 30);
    lv_obj_set_height(ui_widget_1788372031828_53, 20);
    lv_obj_set_pos(ui_widget_1788372031828_53, 18, 512);
    ui_widget_1788372031828_60 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_60, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_60, LV_SYMBOL_IMAGE);
    lv_obj_set_style_text_color(ui_widget_1788372031828_60, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_60, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_60, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_60, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_60, 30);
    lv_obj_set_height(ui_widget_1788372031828_60, 20);
    lv_obj_set_pos(ui_widget_1788372031828_60, 18, 564);
    ui_widget_1788372031828_67 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_67, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_67, LV_SYMBOL_BELL);
    lv_obj_set_style_text_color(ui_widget_1788372031828_67, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_67, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_67, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_67, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_67, 30);
    lv_obj_set_height(ui_widget_1788372031828_67, 20);
    lv_obj_set_pos(ui_widget_1788372031828_67, 18, 616);
    ui_widget_1788372031828_75 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_75, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_75, LV_SYMBOL_DRIVE);
    lv_obj_set_style_text_color(ui_widget_1788372031828_75, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_75, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_75, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_75, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_75, 30);
    lv_obj_set_height(ui_widget_1788372031828_75, 20);
    lv_obj_set_pos(ui_widget_1788372031828_75, 16, 696);
    ui_widget_1788372031828_82 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_82, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_82, "");
    lv_obj_set_style_text_color(ui_widget_1788372031828_82, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_82, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_82, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_82, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_82, 30);
    lv_obj_set_height(ui_widget_1788372031828_82, 20);
    lv_obj_set_pos(ui_widget_1788372031828_82, 16, 748);
    ui_widget_1788372031828_89 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_89, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_89, "");
    lv_obj_set_style_text_color(ui_widget_1788372031828_89, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_89, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_89, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_89, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_89, 30);
    lv_obj_set_height(ui_widget_1788372031828_89, 20);
    lv_obj_set_pos(ui_widget_1788372031828_89, 16, 800);
    ui_widget_1788372031828_96 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_96, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_96, LV_SYMBOL_WARNING);
    lv_obj_set_style_text_color(ui_widget_1788372031828_96, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_96, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_96, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_96, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_96, 30);
    lv_obj_set_height(ui_widget_1788372031828_96, 20);
    lv_obj_set_pos(ui_widget_1788372031828_96, 16, 852);
    ui_widget_1788372031828_4 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_4, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_4, LV_SYMBOL_SEARCH);
    lv_obj_set_style_text_color(ui_widget_1788372031828_4, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_4, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_4, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_4, 30);
    lv_obj_set_height(ui_widget_1788372031828_4, 28);
    lv_obj_set_pos(ui_widget_1788372031828_4, 26, 94);
    ui_widget_1788372031828_10 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_10, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_10, "Wi-Fi");
    lv_obj_set_style_text_color(ui_widget_1788372031828_10, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_10, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_10, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_10, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_10, 240);
    lv_obj_set_height(ui_widget_1788372031828_10, 18);
    lv_obj_set_pos(ui_widget_1788372031828_10, 58, 174);
    ui_widget_1788372031828_17 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_17, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_17, "Bluetooth");
    lv_obj_set_style_text_color(ui_widget_1788372031828_17, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_17, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_17, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_17, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_17, 240);
    lv_obj_set_height(ui_widget_1788372031828_17, 18);
    lv_obj_set_pos(ui_widget_1788372031828_17, 58, 226);
    ui_widget_1788372031828_32 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_32, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_32, "Battery & Power");
    lv_obj_set_style_text_color(ui_widget_1788372031828_32, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_32, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_32, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_32, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_32, 240);
    lv_obj_set_height(ui_widget_1788372031828_32, 18);
    lv_obj_set_pos(ui_widget_1788372031828_32, 56, 314);
    ui_widget_1788372031828_39 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_39, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_39, "Display");
    lv_obj_set_style_text_color(ui_widget_1788372031828_39, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_39, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_39, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_39, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_39, 240);
    lv_obj_set_height(ui_widget_1788372031828_39, 18);
    lv_obj_set_pos(ui_widget_1788372031828_39, 56, 366);
    ui_widget_1788372031828_46 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_46, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_46, "Sound & Vibration");
    lv_obj_set_style_text_color(ui_widget_1788372031828_46, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_46, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_46, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_46, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_46, 240);
    lv_obj_set_height(ui_widget_1788372031828_46, 18);
    lv_obj_set_pos(ui_widget_1788372031828_46, 56, 418);
    ui_widget_1788372031828_54 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_54, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_54, "Theme & Display");
    lv_obj_set_style_text_color(ui_widget_1788372031828_54, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_54, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_54, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_54, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_54, 240);
    lv_obj_set_height(ui_widget_1788372031828_54, 18);
    lv_obj_set_pos(ui_widget_1788372031828_54, 60, 506);
    ui_widget_1788372031828_61 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_61, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_61, "Wallpaper");
    lv_obj_set_style_text_color(ui_widget_1788372031828_61, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_61, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_61, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_61, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_61, 240);
    lv_obj_set_height(ui_widget_1788372031828_61, 18);
    lv_obj_set_pos(ui_widget_1788372031828_61, 60, 558);
    ui_widget_1788372031828_68 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_68, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_68, "Lock Screen");
    lv_obj_set_style_text_color(ui_widget_1788372031828_68, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_68, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_68, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_68, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_68, 240);
    lv_obj_set_height(ui_widget_1788372031828_68, 18);
    lv_obj_set_pos(ui_widget_1788372031828_68, 60, 610);
    ui_widget_1788372031828_76 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_76, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_76, "Storage");
    lv_obj_set_style_text_color(ui_widget_1788372031828_76, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_76, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_76, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_76, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_76, 240);
    lv_obj_set_height(ui_widget_1788372031828_76, 18);
    lv_obj_set_pos(ui_widget_1788372031828_76, 58, 690);
    ui_widget_1788372031828_83 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_83, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_83, "Privacy & Security");
    lv_obj_set_style_text_color(ui_widget_1788372031828_83, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_83, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_83, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_83, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_83, 240);
    lv_obj_set_height(ui_widget_1788372031828_83, 18);
    lv_obj_set_pos(ui_widget_1788372031828_83, 58, 742);
    ui_widget_1788372031828_90 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_90, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_90, "Accessibility");
    lv_obj_set_style_text_color(ui_widget_1788372031828_90, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_90, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_90, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_90, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_90, 240);
    lv_obj_set_height(ui_widget_1788372031828_90, 18);
    lv_obj_set_pos(ui_widget_1788372031828_90, 58, 794);
    ui_widget_1788372031828_97 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_97, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_97, "About Device");
    lv_obj_set_style_text_color(ui_widget_1788372031828_97, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_97, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_97, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_97, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_97, 240);
    lv_obj_set_height(ui_widget_1788372031828_97, 18);
    lv_obj_set_pos(ui_widget_1788372031828_97, 58, 846);
    ui_widget_1788372031828_5 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_5, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_5, "Search settings");
    lv_obj_set_style_text_color(ui_widget_1788372031828_5, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_5, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_5, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_5, 250);
    lv_obj_set_height(ui_widget_1788372031828_5, 24);
    lv_obj_set_pos(ui_widget_1788372031828_5, 58, 96);
    ui_widget_1788372031828_11 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_11, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_11, "Starlink-5G - Connected");
    lv_obj_set_style_text_color(ui_widget_1788372031828_11, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_11, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_11, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_11, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_11, 240);
    lv_obj_set_height(ui_widget_1788372031828_11, 14);
    lv_obj_set_pos(ui_widget_1788372031828_11, 58, 192);
    ui_widget_1788372031828_18 = lv_label_create(parent);
    lv_label_set_text(ui_widget_1788372031828_18, "On - 2 connected devices");
    lv_obj_set_style_text_color(ui_widget_1788372031828_18, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_18, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_18, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_18, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_18, 240);
    lv_obj_set_height(ui_widget_1788372031828_18, 14);
    lv_obj_set_pos(ui_widget_1788372031828_18, 58, 244);
    lv_obj_add_flag(ui_widget_1788372031828_18, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788372031828_18, ui_event_widget_1788372031828_18, LV_EVENT_CLICKED, NULL);
    ui_widget_1788372031828_33 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_33, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_33, "88% - Ultra Saving off");
    lv_obj_set_style_text_color(ui_widget_1788372031828_33, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_33, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_33, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_33, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_33, 240);
    lv_obj_set_height(ui_widget_1788372031828_33, 14);
    lv_obj_set_pos(ui_widget_1788372031828_33, 56, 332);
    ui_widget_1788372031828_40 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_40, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_40, "Always On - Auto-brightness");
    lv_obj_set_style_text_color(ui_widget_1788372031828_40, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_40, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_40, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_40, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_40, 240);
    lv_obj_set_height(ui_widget_1788372031828_40, 14);
    lv_obj_set_pos(ui_widget_1788372031828_40, 56, 384);
    ui_widget_1788372031828_47 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_47, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_47, "Ring - Vol 70%");
    lv_obj_set_style_text_color(ui_widget_1788372031828_47, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_47, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_47, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_47, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_47, 240);
    lv_obj_set_height(ui_widget_1788372031828_47, 14);
    lv_obj_set_pos(ui_widget_1788372031828_47, 56, 436);
    ui_widget_1788372031828_55 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_55, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_55, "Dark - Blue accent");
    lv_obj_set_style_text_color(ui_widget_1788372031828_55, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_55, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_55, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_55, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_55, 240);
    lv_obj_set_height(ui_widget_1788372031828_55, 14);
    lv_obj_set_pos(ui_widget_1788372031828_55, 60, 524);
    ui_widget_1788372031828_62 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_62, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_62, "Dynamic - Space");
    lv_obj_set_style_text_color(ui_widget_1788372031828_62, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_62, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_62, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_62, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_62, 240);
    lv_obj_set_height(ui_widget_1788372031828_62, 14);
    lv_obj_set_pos(ui_widget_1788372031828_62, 60, 576);
    ui_widget_1788372031828_69 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_69, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_69, "Pattern - FaceID on");
    lv_obj_set_style_text_color(ui_widget_1788372031828_69, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_69, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_69, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_69, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_69, 240);
    lv_obj_set_height(ui_widget_1788372031828_69, 14);
    lv_obj_set_pos(ui_widget_1788372031828_69, 60, 628);
    ui_widget_1788372031828_77 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_77, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_77, "64 GB used of 256 GB");
    lv_obj_set_style_text_color(ui_widget_1788372031828_77, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_77, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_77, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_77, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_77, 240);
    lv_obj_set_height(ui_widget_1788372031828_77, 14);
    lv_obj_set_pos(ui_widget_1788372031828_77, 58, 708);
    ui_widget_1788372031828_84 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_84, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_84, "App permissions");
    lv_obj_set_style_text_color(ui_widget_1788372031828_84, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_84, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_84, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_84, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_84, 240);
    lv_obj_set_height(ui_widget_1788372031828_84, 14);
    lv_obj_set_pos(ui_widget_1788372031828_84, 58, 760);
    ui_widget_1788372031828_91 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_91, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_91, "Font size, Display size");
    lv_obj_set_style_text_color(ui_widget_1788372031828_91, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_91, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_91, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_91, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_91, 240);
    lv_obj_set_height(ui_widget_1788372031828_91, 14);
    lv_obj_set_pos(ui_widget_1788372031828_91, 58, 812);
    ui_widget_1788372031828_98 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_98, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_98, "WatchForge Smartwatch OS 1.0");
    lv_obj_set_style_text_color(ui_widget_1788372031828_98, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_98, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_98, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_98, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_98, 240);
    lv_obj_set_height(ui_widget_1788372031828_98, 14);
    lv_obj_set_pos(ui_widget_1788372031828_98, 58, 864);
    ui_widget_1788372031828_12 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_12, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_12, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788372031828_12, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_12, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_12, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_12, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_12, 20);
    lv_obj_set_height(ui_widget_1788372031828_12, 20);
    lv_obj_set_pos(ui_widget_1788372031828_12, 370, 180);
    ui_widget_1788372031828_19 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_19, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_19, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788372031828_19, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_19, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_19, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_19, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_19, 20);
    lv_obj_set_height(ui_widget_1788372031828_19, 20);
    lv_obj_set_pos(ui_widget_1788372031828_19, 370, 232);
    ui_widget_1788372031828_34 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_34, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_34, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788372031828_34, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_34, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_34, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_34, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_34, 20);
    lv_obj_set_height(ui_widget_1788372031828_34, 20);
    lv_obj_set_pos(ui_widget_1788372031828_34, 368, 320);
    ui_widget_1788372031828_41 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_41, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_41, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788372031828_41, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_41, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_41, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_41, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_41, 20);
    lv_obj_set_height(ui_widget_1788372031828_41, 20);
    lv_obj_set_pos(ui_widget_1788372031828_41, 368, 372);
    ui_widget_1788372031828_48 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_48, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_48, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788372031828_48, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_48, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_48, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_48, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_48, 20);
    lv_obj_set_height(ui_widget_1788372031828_48, 20);
    lv_obj_set_pos(ui_widget_1788372031828_48, 368, 424);
    ui_widget_1788372031828_56 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_56, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_56, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788372031828_56, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_56, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_56, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_56, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_56, 20);
    lv_obj_set_height(ui_widget_1788372031828_56, 20);
    lv_obj_set_pos(ui_widget_1788372031828_56, 372, 512);
    ui_widget_1788372031828_63 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_63, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_63, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788372031828_63, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_63, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_63, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_63, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_63, 20);
    lv_obj_set_height(ui_widget_1788372031828_63, 20);
    lv_obj_set_pos(ui_widget_1788372031828_63, 372, 564);
    ui_widget_1788372031828_70 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_70, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_70, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788372031828_70, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_70, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_70, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_70, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_70, 20);
    lv_obj_set_height(ui_widget_1788372031828_70, 20);
    lv_obj_set_pos(ui_widget_1788372031828_70, 372, 616);
    ui_widget_1788372031828_78 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_78, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_78, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788372031828_78, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_78, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_78, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_78, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_78, 20);
    lv_obj_set_height(ui_widget_1788372031828_78, 20);
    lv_obj_set_pos(ui_widget_1788372031828_78, 370, 696);
    ui_widget_1788372031828_85 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_85, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_85, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788372031828_85, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_85, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_85, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_85, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_85, 20);
    lv_obj_set_height(ui_widget_1788372031828_85, 20);
    lv_obj_set_pos(ui_widget_1788372031828_85, 370, 748);
    ui_widget_1788372031828_92 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_92, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_92, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788372031828_92, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_92, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_92, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_92, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_92, 20);
    lv_obj_set_height(ui_widget_1788372031828_92, 20);
    lv_obj_set_pos(ui_widget_1788372031828_92, 370, 800);
    ui_widget_1788372031828_99 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788372031828_99, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788372031828_99, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788372031828_99, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788372031828_99, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788372031828_99, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788372031828_99, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788372031828_99, 20);
    lv_obj_set_height(ui_widget_1788372031828_99, 20);
    lv_obj_set_pos(ui_widget_1788372031828_99, 370, 852);
    // Status Bar Mask Shield (prevents scrolling bleed-through & eliminates overdraw)
    lv_obj_t *ui_screen_1788372024143_status_bar_shield = lv_obj_create(ui_screen_1788372024143);
    lv_obj_set_pos(ui_screen_1788372024143_status_bar_shield, 0, 0);
    lv_obj_set_size(ui_screen_1788372024143_status_bar_shield, LV_PCT(100), 28);
    lv_obj_clear_flag(ui_screen_1788372024143_status_bar_shield, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_screen_1788372024143_status_bar_shield, LV_OBJ_FLAG_FLOATING);
    lv_obj_set_style_bg_color(ui_screen_1788372024143_status_bar_shield, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788372024143_status_bar_shield, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788372024143_status_bar_shield, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788372024143_status_bar_shield, 0, LV_PART_MAIN);

    // Fixed Top-Layer Status Bar & Persistent Overlays
    parent = ui_screen_1788372024143;
    ui_widget_1788446248373 = lv_obj_create(parent);
    lv_obj_add_flag(ui_widget_1788446248373, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_widget_1788446248373, LV_OBJ_FLAG_FLOATING);
    lv_obj_clear_flag(ui_widget_1788446248373, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788446248373, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_ext_click_area(ui_widget_1788446248373, 15);
    lv_obj_set_style_bg_color(ui_widget_1788446248373, lv_color_hex(0xCBD5E1), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788446248373, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788446248373, 3, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788446248373, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788446248373, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_widget_1788446248373, ui_event_widget_1788446248373_navbar, LV_EVENT_ALL, NULL);
    lv_obj_set_width(ui_widget_1788446248373, 140);
    lv_obj_set_height(ui_widget_1788446248373, 6);
    lv_obj_align(ui_widget_1788446248373, LV_ALIGN_BOTTOM_MID, 0, -8);
    lv_obj_move_foreground(ui_widget_1788446248373);
    ui_screen_1788372024143_sbsplit_1784791335829_clock = lv_label_create(parent);
    lv_label_set_text(ui_screen_1788372024143_sbsplit_1784791335829_clock, "10:09");
    lv_obj_set_style_text_color(ui_screen_1788372024143_sbsplit_1784791335829_clock, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_screen_1788372024143_sbsplit_1784791335829_clock, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788372024143_sbsplit_1784791335829_clock, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788372024143_sbsplit_1784791335829_clock, &ui_font_montserrat_11, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788372024143_sbsplit_1784791335829_clock, 50);
    lv_obj_set_height(ui_screen_1788372024143_sbsplit_1784791335829_clock, 24);
    lv_obj_set_pos(ui_screen_1788372024143_sbsplit_1784791335829_clock, 80, 4);
    // -- Status Wi-Fi Indicator --
    ui_screen_1788372024143_sbsplit_1784791335829_wifi = lv_label_create(parent);
    lv_obj_clear_flag(ui_screen_1788372024143_sbsplit_1784791335829_wifi, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_label_set_text(ui_screen_1788372024143_sbsplit_1784791335829_wifi, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_screen_1788372024143_sbsplit_1784791335829_wifi, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788372024143_sbsplit_1784791335829_wifi, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788372024143_sbsplit_1784791335829_wifi, 34);
    lv_obj_set_height(ui_screen_1788372024143_sbsplit_1784791335829_wifi, 44);
    lv_obj_set_pos(ui_screen_1788372024143_sbsplit_1784791335829_wifi, 242, -6);
    // -- Status Battery Pill Badge --
    ui_screen_1788372024143_sbsplit_1784791335829_battery = lv_obj_create(parent);
    lv_obj_clear_flag(ui_screen_1788372024143_sbsplit_1784791335829_battery, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_opa(ui_screen_1788372024143_sbsplit_1784791335829_battery, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788372024143_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788372024143_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);

    // 1. Percentage Text Label
    ui_screen_1788372024143_sbsplit_1784791335829_battery_lbl = lv_label_create(ui_screen_1788372024143_sbsplit_1784791335829_battery);
    lv_label_set_text(ui_screen_1788372024143_sbsplit_1784791335829_battery_lbl, "80%");
    lv_obj_set_style_text_color(ui_screen_1788372024143_sbsplit_1784791335829_battery_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788372024143_sbsplit_1784791335829_battery_lbl, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_align(ui_screen_1788372024143_sbsplit_1784791335829_battery_lbl, LV_ALIGN_LEFT_MID);

    // 2. Battery Pill Outer Frame
    lv_obj_t *ui_screen_1788372024143_sbsplit_1784791335829_battery_pill = lv_obj_create(ui_screen_1788372024143_sbsplit_1784791335829_battery);
    lv_obj_clear_flag(ui_screen_1788372024143_sbsplit_1784791335829_battery_pill, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(ui_screen_1788372024143_sbsplit_1784791335829_battery_pill, 24, 13);
    lv_obj_set_align(ui_screen_1788372024143_sbsplit_1784791335829_battery_pill, LV_ALIGN_RIGHT_MID);
    lv_obj_set_style_bg_opa(ui_screen_1788372024143_sbsplit_1784791335829_battery_pill, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_screen_1788372024143_sbsplit_1784791335829_battery_pill, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788372024143_sbsplit_1784791335829_battery_pill, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788372024143_sbsplit_1784791335829_battery_pill, 3, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788372024143_sbsplit_1784791335829_battery_pill, 2, LV_PART_MAIN);

    // 3. Battery Inner Fill Level (Bar)
    ui_screen_1788372024143_sbsplit_1784791335829_battery_bar = lv_bar_create(ui_screen_1788372024143_sbsplit_1784791335829_battery_pill);
    lv_obj_set_size(ui_screen_1788372024143_sbsplit_1784791335829_battery_bar, LV_PCT(100), LV_PCT(100));
    lv_bar_set_range(ui_screen_1788372024143_sbsplit_1784791335829_battery_bar, 0, 100);
    lv_bar_set_value(ui_screen_1788372024143_sbsplit_1784791335829_battery_bar, 80, LV_ANIM_OFF);
    lv_obj_set_style_bg_opa(ui_screen_1788372024143_sbsplit_1784791335829_battery_bar, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788372024143_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788372024143_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788372024143_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_pad_all(ui_screen_1788372024143_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_screen_1788372024143_sbsplit_1784791335829_battery_bar, lv_color_hex(0x10B981), LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_screen_1788372024143_sbsplit_1784791335829_battery_bar, 1, LV_PART_INDICATOR);
    lv_obj_set_width(ui_screen_1788372024143_sbsplit_1784791335829_battery, 50);
    lv_obj_set_height(ui_screen_1788372024143_sbsplit_1784791335829_battery, 24);
    lv_obj_set_pos(ui_screen_1788372024143_sbsplit_1784791335829_battery, 268, 4);
}

lv_obj_t *ui_screen_1788404135972 = NULL;
lv_obj_t *ui_widget_1788404156899_1;
lv_obj_t *ui_widget_1788404156899_4;
lv_obj_t *ui_widget_1788404156899_11;
lv_obj_t *ui_widget_1788404156899_15;
lv_obj_t *ui_widget_1788404156899_16;
lv_obj_t *ui_widget_1788404156899_23;
lv_obj_t *ui_widget_1788404156899_30;
lv_obj_t *ui_widget_1788404156899_37;
lv_obj_t *ui_widget_1788404156899_44;
lv_obj_t *ui_widget_1788404156899_2;
lv_obj_t *ui_widget_1788404156899_5;
lv_obj_t *ui_widget_1788404156899_12;
lv_obj_t *ui_widget_1788404156899_17;
lv_obj_t *ui_widget_1788404156899_24;
lv_obj_t *ui_widget_1788404156899_31;
lv_obj_t *ui_widget_1788404156899_38;
lv_obj_t *ui_widget_1788404156899_3;
lv_obj_t *ui_widget_1788404156899_6;
lv_obj_t *ui_widget_1788404156899_13;
lv_obj_t *ui_widget_1788404156899_18;
lv_obj_t *ui_widget_1788404156899_25;
lv_obj_t *ui_widget_1788404156899_32;
lv_obj_t *ui_widget_1788404156899_39;
lv_obj_t *ui_widget_1788404156899_7;
lv_obj_t *ui_widget_1788404156899_14;
lv_obj_t *ui_widget_1788404156899_19;
lv_obj_t *ui_widget_1788404156899_26;
lv_obj_t *ui_widget_1788404156899_33;
lv_obj_t *ui_widget_1788404156899_40;
lv_obj_t *ui_widget_1788404156899_8;
lv_obj_t *ui_widget_1788404156899_20;
lv_obj_t *ui_widget_1788404156899_27;
lv_obj_t *ui_widget_1788404156899_34;
lv_obj_t *ui_widget_1788404156899_41;
lv_obj_t *ui_widget_1788404156899_9;
lv_obj_t *ui_widget_1788404156899_21;
lv_obj_t *ui_widget_1788404156899_28;
lv_obj_t *ui_widget_1788404156899_35;
lv_obj_t *ui_widget_1788404156899_42;
lv_obj_t *ui_widget_1788404156899_10;
lv_obj_t *ui_widget_1788404156899_22;
lv_obj_t *ui_widget_1788404156899_29;
lv_obj_t *ui_widget_1788404156899_36;
lv_obj_t *ui_widget_1788404156899_43;
lv_obj_t *ui_widget_1788446256876;
lv_obj_t *ui_screen_1788404135972_sbsplit_1784791335829_clock;
lv_obj_t *ui_screen_1788404135972_sbsplit_1784791335829_wifi;
lv_obj_t *ui_screen_1788404135972_sbsplit_1784791335829_battery;
lv_obj_t *ui_screen_1788404135972_sbsplit_1784791335829_battery_bar;
lv_obj_t *ui_screen_1788404135972_sbsplit_1784791335829_battery_lbl;

void ui_screen_1788404135972_screen_init(void) {
    ui_screen_1788404135972 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_screen_1788404135972, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_screen_1788404135972, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788404135972, 255, LV_PART_MAIN);

    lv_obj_add_event_cb(ui_screen_1788404135972, ui_event_screen_1788404135972_screen, LV_EVENT_ALL, NULL);

    lv_obj_t *parent = ui_screen_1788404135972;

    // Inner scroll container for body content (strictly clipped below status bar)
    lv_obj_t *ui_screen_1788404135972_scroll_cont = lv_obj_create(ui_screen_1788404135972);
    lv_obj_set_pos(ui_screen_1788404135972_scroll_cont, 0, 28);
    lv_obj_set_size(ui_screen_1788404135972_scroll_cont, LV_PCT(100), LV_PCT(100));
    lv_obj_add_flag(ui_screen_1788404135972_scroll_cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(ui_screen_1788404135972_scroll_cont, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_scroll_dir(ui_screen_1788404135972_scroll_cont, LV_DIR_VER);
    lv_obj_add_flag(ui_screen_1788404135972_scroll_cont, LV_OBJ_FLAG_SCROLL_ELASTIC);
    lv_obj_set_scroll_snap_y(ui_screen_1788404135972_scroll_cont, LV_SCROLL_SNAP_NONE);
    lv_obj_set_style_bg_opa(ui_screen_1788404135972_scroll_cont, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788404135972_scroll_cont, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788404135972_scroll_cont, 0, LV_PART_MAIN);
    parent = ui_screen_1788404135972_scroll_cont;
    ui_widget_1788404156899_15 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_15, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_15, "AVAILABLE NETWORKS");
    lv_obj_set_style_text_color(ui_widget_1788404156899_15, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_15, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_15, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_15, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_15, 300);
    lv_obj_set_height(ui_widget_1788404156899_15, 18);
    lv_obj_set_pos(ui_widget_1788404156899_15, 16, 244);
    ui_widget_1788404156899_44 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788404156899_44, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788404156899_44, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788404156899_44, lv_color_hex(0x04121e), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788404156899_44, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788404156899_44, 12, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788404156899_44, lv_color_hex(0x2196F3), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788404156899_44, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788404156899_44_label = lv_label_create(ui_widget_1788404156899_44);
    lv_obj_add_flag(ui_widget_1788404156899_44_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788404156899_44_label, "+ Add Network");
    lv_obj_set_style_text_color(ui_widget_1788404156899_44_label, lv_color_hex(0x4FC3F7), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788404156899_44_label);
    lv_obj_set_width(ui_widget_1788404156899_44, 378);
    lv_obj_set_height(ui_widget_1788404156899_44, 44);
    lv_obj_set_pos(ui_widget_1788404156899_44, 16, 500);
    ui_widget_1788404156899_2 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788404156899_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788404156899_2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788404156899_2, lv_color_hex(0x141016), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788404156899_2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788404156899_2, 18, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788404156899_2_label = lv_label_create(ui_widget_1788404156899_2);
    lv_obj_add_flag(ui_widget_1788404156899_2_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788404156899_2_label, "<-");
    lv_obj_set_style_text_color(ui_widget_1788404156899_2_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788404156899_2_label);
    lv_obj_set_width(ui_widget_1788404156899_2, 36);
    lv_obj_set_height(ui_widget_1788404156899_2, 36);
    lv_obj_set_pos(ui_widget_1788404156899_2, 46, 28);
    lv_obj_add_flag(ui_widget_1788404156899_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788404156899_2, ui_event_widget_1788404156899_2, LV_EVENT_CLICKED, NULL);
    ui_widget_1788404156899_12 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_12, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_12, "Starlink-5G");
    lv_obj_set_style_text_color(ui_widget_1788404156899_12, lv_color_hex(0x4FC3F7), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_12, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_12, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_12, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_12, 260);
    lv_obj_set_height(ui_widget_1788404156899_12, 20);
    lv_obj_set_pos(ui_widget_1788404156899_12, 24, 164);
    ui_widget_1788404156899_3 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_3, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_3, "Wi-Fi");
    lv_obj_set_style_text_color(ui_widget_1788404156899_3, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_3, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_3, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_3, 200);
    lv_obj_set_height(ui_widget_1788404156899_3, 26);
    lv_obj_set_pos(ui_widget_1788404156899_3, 96, 36);
    ui_widget_1788404156899_6 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_6, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_6, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_widget_1788404156899_6, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_6, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_6, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_6, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_6, 30);
    lv_obj_set_height(ui_widget_1788404156899_6, 20);
    lv_obj_set_pos(ui_widget_1788404156899_6, 16, 104);
    ui_widget_1788404156899_13 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_13, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_13, "  Connected - WPA3 - -48 dBm");
    lv_obj_set_style_text_color(ui_widget_1788404156899_13, lv_color_hex(0x4CAF50), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_13, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_13, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_13, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_13, 260);
    lv_obj_set_height(ui_widget_1788404156899_13, 16);
    lv_obj_set_pos(ui_widget_1788404156899_13, 24, 186);
    ui_widget_1788404156899_18 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_18, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_18, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_widget_1788404156899_18, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_18, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_18, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_18, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_18, 30);
    lv_obj_set_height(ui_widget_1788404156899_18, 20);
    lv_obj_set_pos(ui_widget_1788404156899_18, 16, 284);
    ui_widget_1788404156899_25 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_25, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_25, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_widget_1788404156899_25, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_25, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_25, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_25, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_25, 30);
    lv_obj_set_height(ui_widget_1788404156899_25, 20);
    lv_obj_set_pos(ui_widget_1788404156899_25, 16, 336);
    ui_widget_1788404156899_32 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_32, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_32, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_widget_1788404156899_32, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_32, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_32, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_32, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_32, 30);
    lv_obj_set_height(ui_widget_1788404156899_32, 20);
    lv_obj_set_pos(ui_widget_1788404156899_32, 16, 388);
    ui_widget_1788404156899_39 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_39, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_39, LV_SYMBOL_BELL);
    lv_obj_set_style_text_color(ui_widget_1788404156899_39, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_39, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_39, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_39, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_39, 30);
    lv_obj_set_height(ui_widget_1788404156899_39, 20);
    lv_obj_set_pos(ui_widget_1788404156899_39, 16, 440);
    ui_widget_1788404156899_7 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_7, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_7, "Wi-Fi");
    lv_obj_set_style_text_color(ui_widget_1788404156899_7, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_7, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_7, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_7, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_7, 240);
    lv_obj_set_height(ui_widget_1788404156899_7, 18);
    lv_obj_set_pos(ui_widget_1788404156899_7, 58, 98);
    ui_widget_1788404156899_14 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_14, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_14, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_widget_1788404156899_14, lv_color_hex(0x4FC3F7), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_14, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_14, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_14, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_14, 30);
    lv_obj_set_height(ui_widget_1788404156899_14, 30);
    lv_obj_set_pos(ui_widget_1788404156899_14, 354, 168);
    ui_widget_1788404156899_19 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_19, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_19, "HomeNet_Plus");
    lv_obj_set_style_text_color(ui_widget_1788404156899_19, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_19, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_19, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_19, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_19, 240);
    lv_obj_set_height(ui_widget_1788404156899_19, 18);
    lv_obj_set_pos(ui_widget_1788404156899_19, 58, 278);
    ui_widget_1788404156899_26 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_26, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_26, "MIFI_4G_Pro");
    lv_obj_set_style_text_color(ui_widget_1788404156899_26, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_26, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_26, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_26, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_26, 240);
    lv_obj_set_height(ui_widget_1788404156899_26, 18);
    lv_obj_set_pos(ui_widget_1788404156899_26, 58, 330);
    ui_widget_1788404156899_33 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_33, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_33, "Redmi-Guest");
    lv_obj_set_style_text_color(ui_widget_1788404156899_33, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_33, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_33, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_33, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_33, 240);
    lv_obj_set_height(ui_widget_1788404156899_33, 18);
    lv_obj_set_pos(ui_widget_1788404156899_33, 58, 382);
    ui_widget_1788404156899_40 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_40, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_40, "Enterprise_Corp");
    lv_obj_set_style_text_color(ui_widget_1788404156899_40, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_40, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_40, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_40, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_40, 240);
    lv_obj_set_height(ui_widget_1788404156899_40, 18);
    lv_obj_set_pos(ui_widget_1788404156899_40, 58, 434);
    ui_widget_1788404156899_8 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_8, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_8, "Turn on or off Wi-Fi");
    lv_obj_set_style_text_color(ui_widget_1788404156899_8, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_8, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_8, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_8, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_8, 240);
    lv_obj_set_height(ui_widget_1788404156899_8, 14);
    lv_obj_set_pos(ui_widget_1788404156899_8, 58, 116);
    ui_widget_1788404156899_20 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_20, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_20, "Saved - 5 GHz - -62 dBm");
    lv_obj_set_style_text_color(ui_widget_1788404156899_20, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_20, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_20, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_20, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_20, 240);
    lv_obj_set_height(ui_widget_1788404156899_20, 14);
    lv_obj_set_pos(ui_widget_1788404156899_20, 58, 296);
    ui_widget_1788404156899_27 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_27, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_27, "5 GHz - -71 dBm");
    lv_obj_set_style_text_color(ui_widget_1788404156899_27, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_27, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_27, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_27, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_27, 240);
    lv_obj_set_height(ui_widget_1788404156899_27, 14);
    lv_obj_set_pos(ui_widget_1788404156899_27, 58, 348);
    ui_widget_1788404156899_34 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_34, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_34, "2.4 GHz - -80 dBm");
    lv_obj_set_style_text_color(ui_widget_1788404156899_34, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_34, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_34, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_34, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_34, 240);
    lv_obj_set_height(ui_widget_1788404156899_34, 14);
    lv_obj_set_pos(ui_widget_1788404156899_34, 58, 400);
    ui_widget_1788404156899_41 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_41, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_41, "WPA2 Enterprise - -75 dBm");
    lv_obj_set_style_text_color(ui_widget_1788404156899_41, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_41, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_41, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_41, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_41, 240);
    lv_obj_set_height(ui_widget_1788404156899_41, 14);
    lv_obj_set_pos(ui_widget_1788404156899_41, 58, 452);
    ui_widget_1788404156899_9 = lv_switch_create(parent);
    lv_obj_add_state(ui_widget_1788404156899_9, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788404156899_9, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788404156899_9, lv_color_hex(0x2196F3), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788404156899_9, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788404156899_9, 44);
    lv_obj_set_height(ui_widget_1788404156899_9, 24);
    lv_obj_set_pos(ui_widget_1788404156899_9, 352, 102);
    ui_widget_1788404156899_21 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_21, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_21, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788404156899_21, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_21, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_21, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_21, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_21, 20);
    lv_obj_set_height(ui_widget_1788404156899_21, 20);
    lv_obj_set_pos(ui_widget_1788404156899_21, 370, 284);
    ui_widget_1788404156899_28 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_28, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_28, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788404156899_28, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_28, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_28, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_28, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_28, 20);
    lv_obj_set_height(ui_widget_1788404156899_28, 20);
    lv_obj_set_pos(ui_widget_1788404156899_28, 370, 336);
    ui_widget_1788404156899_35 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_35, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_35, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788404156899_35, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_35, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_35, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_35, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_35, 20);
    lv_obj_set_height(ui_widget_1788404156899_35, 20);
    lv_obj_set_pos(ui_widget_1788404156899_35, 370, 388);
    ui_widget_1788404156899_42 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788404156899_42, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788404156899_42, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788404156899_42, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788404156899_42, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788404156899_42, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788404156899_42, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788404156899_42, 20);
    lv_obj_set_height(ui_widget_1788404156899_42, 20);
    lv_obj_set_pos(ui_widget_1788404156899_42, 370, 440);
    // Status Bar Mask Shield (prevents scrolling bleed-through & eliminates overdraw)
    lv_obj_t *ui_screen_1788404135972_status_bar_shield = lv_obj_create(ui_screen_1788404135972);
    lv_obj_set_pos(ui_screen_1788404135972_status_bar_shield, 0, 0);
    lv_obj_set_size(ui_screen_1788404135972_status_bar_shield, LV_PCT(100), 28);
    lv_obj_clear_flag(ui_screen_1788404135972_status_bar_shield, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_screen_1788404135972_status_bar_shield, LV_OBJ_FLAG_FLOATING);
    lv_obj_set_style_bg_color(ui_screen_1788404135972_status_bar_shield, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788404135972_status_bar_shield, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788404135972_status_bar_shield, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788404135972_status_bar_shield, 0, LV_PART_MAIN);

    // Fixed Top-Layer Status Bar & Persistent Overlays
    parent = ui_screen_1788404135972;
    ui_widget_1788446256876 = lv_obj_create(parent);
    lv_obj_add_flag(ui_widget_1788446256876, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_widget_1788446256876, LV_OBJ_FLAG_FLOATING);
    lv_obj_clear_flag(ui_widget_1788446256876, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788446256876, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_ext_click_area(ui_widget_1788446256876, 15);
    lv_obj_set_style_bg_color(ui_widget_1788446256876, lv_color_hex(0xCBD5E1), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788446256876, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788446256876, 3, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788446256876, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788446256876, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_widget_1788446256876, ui_event_widget_1788446256876_navbar, LV_EVENT_ALL, NULL);
    lv_obj_set_width(ui_widget_1788446256876, 140);
    lv_obj_set_height(ui_widget_1788446256876, 6);
    lv_obj_align(ui_widget_1788446256876, LV_ALIGN_BOTTOM_MID, 0, -8);
    lv_obj_move_foreground(ui_widget_1788446256876);
    ui_screen_1788404135972_sbsplit_1784791335829_clock = lv_label_create(parent);
    lv_label_set_text(ui_screen_1788404135972_sbsplit_1784791335829_clock, "10:09");
    lv_obj_set_style_text_color(ui_screen_1788404135972_sbsplit_1784791335829_clock, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_screen_1788404135972_sbsplit_1784791335829_clock, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788404135972_sbsplit_1784791335829_clock, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788404135972_sbsplit_1784791335829_clock, &ui_font_montserrat_11, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788404135972_sbsplit_1784791335829_clock, 50);
    lv_obj_set_height(ui_screen_1788404135972_sbsplit_1784791335829_clock, 24);
    lv_obj_set_pos(ui_screen_1788404135972_sbsplit_1784791335829_clock, 80, 4);
    // -- Status Wi-Fi Indicator --
    ui_screen_1788404135972_sbsplit_1784791335829_wifi = lv_label_create(parent);
    lv_obj_clear_flag(ui_screen_1788404135972_sbsplit_1784791335829_wifi, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_label_set_text(ui_screen_1788404135972_sbsplit_1784791335829_wifi, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_screen_1788404135972_sbsplit_1784791335829_wifi, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788404135972_sbsplit_1784791335829_wifi, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788404135972_sbsplit_1784791335829_wifi, 34);
    lv_obj_set_height(ui_screen_1788404135972_sbsplit_1784791335829_wifi, 44);
    lv_obj_set_pos(ui_screen_1788404135972_sbsplit_1784791335829_wifi, 242, -6);
    // -- Status Battery Pill Badge --
    ui_screen_1788404135972_sbsplit_1784791335829_battery = lv_obj_create(parent);
    lv_obj_clear_flag(ui_screen_1788404135972_sbsplit_1784791335829_battery, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_opa(ui_screen_1788404135972_sbsplit_1784791335829_battery, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788404135972_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788404135972_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);

    // 1. Percentage Text Label
    ui_screen_1788404135972_sbsplit_1784791335829_battery_lbl = lv_label_create(ui_screen_1788404135972_sbsplit_1784791335829_battery);
    lv_label_set_text(ui_screen_1788404135972_sbsplit_1784791335829_battery_lbl, "80%");
    lv_obj_set_style_text_color(ui_screen_1788404135972_sbsplit_1784791335829_battery_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788404135972_sbsplit_1784791335829_battery_lbl, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_align(ui_screen_1788404135972_sbsplit_1784791335829_battery_lbl, LV_ALIGN_LEFT_MID);

    // 2. Battery Pill Outer Frame
    lv_obj_t *ui_screen_1788404135972_sbsplit_1784791335829_battery_pill = lv_obj_create(ui_screen_1788404135972_sbsplit_1784791335829_battery);
    lv_obj_clear_flag(ui_screen_1788404135972_sbsplit_1784791335829_battery_pill, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(ui_screen_1788404135972_sbsplit_1784791335829_battery_pill, 24, 13);
    lv_obj_set_align(ui_screen_1788404135972_sbsplit_1784791335829_battery_pill, LV_ALIGN_RIGHT_MID);
    lv_obj_set_style_bg_opa(ui_screen_1788404135972_sbsplit_1784791335829_battery_pill, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_screen_1788404135972_sbsplit_1784791335829_battery_pill, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788404135972_sbsplit_1784791335829_battery_pill, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788404135972_sbsplit_1784791335829_battery_pill, 3, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788404135972_sbsplit_1784791335829_battery_pill, 2, LV_PART_MAIN);

    // 3. Battery Inner Fill Level (Bar)
    ui_screen_1788404135972_sbsplit_1784791335829_battery_bar = lv_bar_create(ui_screen_1788404135972_sbsplit_1784791335829_battery_pill);
    lv_obj_set_size(ui_screen_1788404135972_sbsplit_1784791335829_battery_bar, LV_PCT(100), LV_PCT(100));
    lv_bar_set_range(ui_screen_1788404135972_sbsplit_1784791335829_battery_bar, 0, 100);
    lv_bar_set_value(ui_screen_1788404135972_sbsplit_1784791335829_battery_bar, 80, LV_ANIM_OFF);
    lv_obj_set_style_bg_opa(ui_screen_1788404135972_sbsplit_1784791335829_battery_bar, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788404135972_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788404135972_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788404135972_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_pad_all(ui_screen_1788404135972_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_screen_1788404135972_sbsplit_1784791335829_battery_bar, lv_color_hex(0x10B981), LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_screen_1788404135972_sbsplit_1784791335829_battery_bar, 1, LV_PART_INDICATOR);
    lv_obj_set_width(ui_screen_1788404135972_sbsplit_1784791335829_battery, 50);
    lv_obj_set_height(ui_screen_1788404135972_sbsplit_1784791335829_battery, 24);
    lv_obj_set_pos(ui_screen_1788404135972_sbsplit_1784791335829_battery, 268, 4);
}

lv_obj_t *ui_screen_1788364204721 = NULL;
lv_obj_t *ui_widget_1788364206337_1;
lv_obj_t *ui_widget_1788364206337_4;
lv_obj_t *ui_widget_1788364206337_11;
lv_obj_t *ui_widget_1788364206337_16;
lv_obj_t *ui_widget_1788364206337_17;
lv_obj_t *ui_widget_1788364206337_24;
lv_obj_t *ui_widget_1788364206337_31;
lv_obj_t *ui_widget_1788364206337_32;
lv_obj_t *ui_widget_1788364206337_39;
lv_obj_t *ui_widget_1788364206337_46;
lv_obj_t *ui_widget_1788364206337_53;
lv_obj_t *ui_widget_1788364206337_2;
lv_obj_t *ui_widget_1788364206337_5;
lv_obj_t *ui_widget_1788364206337_12;
lv_obj_t *ui_widget_1788364206337_18;
lv_obj_t *ui_widget_1788364206337_25;
lv_obj_t *ui_widget_1788364206337_33;
lv_obj_t *ui_widget_1788364206337_40;
lv_obj_t *ui_widget_1788364206337_47;
lv_obj_t *ui_widget_1788364206337_3;
lv_obj_t *ui_widget_1788364206337_6;
lv_obj_t *ui_widget_1788364206337_13;
lv_obj_t *ui_widget_1788364206337_19;
lv_obj_t *ui_widget_1788364206337_26;
lv_obj_t *ui_widget_1788364206337_34;
lv_obj_t *ui_widget_1788364206337_41;
lv_obj_t *ui_widget_1788364206337_48;
lv_obj_t *ui_widget_1788364206337_7;
lv_obj_t *ui_widget_1788364206337_14;
lv_obj_t *ui_widget_1788364206337_20;
lv_obj_t *ui_widget_1788364206337_27;
lv_obj_t *ui_widget_1788364206337_35;
lv_obj_t *ui_widget_1788364206337_42;
lv_obj_t *ui_widget_1788364206337_49;
lv_obj_t *ui_widget_1788364206337_8;
lv_obj_t *ui_widget_1788364206337_15;
lv_obj_t *ui_widget_1788364206337_21;
lv_obj_t *ui_widget_1788364206337_28;
lv_obj_t *ui_widget_1788364206337_36;
lv_obj_t *ui_widget_1788364206337_43;
lv_obj_t *ui_widget_1788364206337_50;
lv_obj_t *ui_widget_1788364206337_9;
lv_obj_t *ui_widget_1788364206337_22;
lv_obj_t *ui_widget_1788364206337_29;
lv_obj_t *ui_widget_1788364206337_37;
lv_obj_t *ui_widget_1788364206337_44;
lv_obj_t *ui_widget_1788364206337_51;
lv_obj_t *ui_widget_1788364206337_10;
lv_obj_t *ui_widget_1788364206337_23;
lv_obj_t *ui_widget_1788364206337_30;
lv_obj_t *ui_widget_1788364206337_38;
lv_obj_t *ui_widget_1788364206337_45;
lv_obj_t *ui_widget_1788364206337_52;
lv_obj_t *ui_widget_1788446259908;
lv_obj_t *ui_screen_1788364204721_sbsplit_1784791335829_clock;
lv_obj_t *ui_screen_1788364204721_sbsplit_1784791335829_wifi;
lv_obj_t *ui_screen_1788364204721_sbsplit_1784791335829_battery;
lv_obj_t *ui_screen_1788364204721_sbsplit_1784791335829_battery_bar;
lv_obj_t *ui_screen_1788364204721_sbsplit_1784791335829_battery_lbl;

void ui_screen_1788364204721_screen_init(void) {
    ui_screen_1788364204721 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_screen_1788364204721, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_screen_1788364204721, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788364204721, 255, LV_PART_MAIN);

    lv_obj_add_event_cb(ui_screen_1788364204721, ui_event_screen_1788364204721_screen, LV_EVENT_ALL, NULL);

    lv_obj_t *parent = ui_screen_1788364204721;

    // Inner scroll container for body content (strictly clipped below status bar)
    lv_obj_t *ui_screen_1788364204721_scroll_cont = lv_obj_create(ui_screen_1788364204721);
    lv_obj_set_pos(ui_screen_1788364204721_scroll_cont, 0, 28);
    lv_obj_set_size(ui_screen_1788364204721_scroll_cont, LV_PCT(100), LV_PCT(100));
    lv_obj_add_flag(ui_screen_1788364204721_scroll_cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(ui_screen_1788364204721_scroll_cont, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_scroll_dir(ui_screen_1788364204721_scroll_cont, LV_DIR_VER);
    lv_obj_add_flag(ui_screen_1788364204721_scroll_cont, LV_OBJ_FLAG_SCROLL_ELASTIC);
    lv_obj_set_scroll_snap_y(ui_screen_1788364204721_scroll_cont, LV_SCROLL_SNAP_NONE);
    lv_obj_set_style_bg_opa(ui_screen_1788364204721_scroll_cont, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364204721_scroll_cont, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364204721_scroll_cont, 0, LV_PART_MAIN);
    parent = ui_screen_1788364204721_scroll_cont;
    ui_widget_1788364206337_16 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_16, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_16, "PAIRED DEVICES");
    lv_obj_set_style_text_color(ui_widget_1788364206337_16, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_16, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_16, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_16, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_16, 300);
    lv_obj_set_height(ui_widget_1788364206337_16, 18);
    lv_obj_set_pos(ui_widget_1788364206337_16, 16, 254);
    ui_widget_1788364206337_31 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_31, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_31, "NEARBY DEVICES");
    lv_obj_set_style_text_color(ui_widget_1788364206337_31, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_31, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_31, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_31, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_31, 300);
    lv_obj_set_height(ui_widget_1788364206337_31, 18);
    lv_obj_set_pos(ui_widget_1788364206337_31, 16, 394);
    ui_widget_1788364206337_53 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364206337_53, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364206337_53, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364206337_53, lv_color_hex(0x09150a), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364206337_53, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364206337_53, 12, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788364206337_53, lv_color_hex(0x4CAF50), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788364206337_53, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364206337_53_label = lv_label_create(ui_widget_1788364206337_53);
    lv_obj_add_flag(ui_widget_1788364206337_53_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364206337_53_label, "  Scan for Devices");
    lv_obj_set_style_text_color(ui_widget_1788364206337_53_label, lv_color_hex(0x81C784), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364206337_53_label);
    lv_obj_set_width(ui_widget_1788364206337_53, 378);
    lv_obj_set_height(ui_widget_1788364206337_53, 44);
    lv_obj_set_pos(ui_widget_1788364206337_53, 16, 600);
    ui_widget_1788364206337_2 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364206337_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364206337_2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364206337_2, lv_color_hex(0x141016), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364206337_2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364206337_2, 18, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364206337_2_label = lv_label_create(ui_widget_1788364206337_2);
    lv_obj_add_flag(ui_widget_1788364206337_2_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364206337_2_label, "<-");
    lv_obj_set_style_text_color(ui_widget_1788364206337_2_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364206337_2_label);
    lv_obj_set_width(ui_widget_1788364206337_2, 36);
    lv_obj_set_height(ui_widget_1788364206337_2, 36);
    lv_obj_set_pos(ui_widget_1788364206337_2, 52, 30);
    lv_obj_add_flag(ui_widget_1788364206337_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364206337_2, ui_event_widget_1788364206337_2, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364206337_12 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_12, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_12, "Mode");
    lv_obj_set_style_text_color(ui_widget_1788364206337_12, lv_color_hex(0xB0B8C8), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_12, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_12, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_12, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_12, 150);
    lv_obj_set_height(ui_widget_1788364206337_12, 18);
    lv_obj_set_pos(ui_widget_1788364206337_12, 30, 160);
    ui_widget_1788364206337_3 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_3, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_3, "Bluetooth");
    lv_obj_set_style_text_color(ui_widget_1788364206337_3, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_3, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_3, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_3, 200);
    lv_obj_set_height(ui_widget_1788364206337_3, 26);
    lv_obj_set_pos(ui_widget_1788364206337_3, 112, 36);
    ui_widget_1788364206337_6 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_6, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_6, LV_SYMBOL_BLUETOOTH);
    lv_obj_set_style_text_color(ui_widget_1788364206337_6, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_6, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_6, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_6, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_6, 30);
    lv_obj_set_height(ui_widget_1788364206337_6, 20);
    lv_obj_set_pos(ui_widget_1788364206337_6, 16, 104);
    ui_widget_1788364206337_13 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364206337_13, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364206337_13, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364206337_13, lv_color_hex(0xE91E63), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364206337_13, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364206337_13, 6, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788364206337_13, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788364206337_13, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364206337_13_label = lv_label_create(ui_widget_1788364206337_13);
    lv_obj_add_flag(ui_widget_1788364206337_13_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364206337_13_label, "Classic (Active)");
    lv_obj_set_style_text_color(ui_widget_1788364206337_13_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364206337_13_label);
    lv_obj_set_width(ui_widget_1788364206337_13, 110);
    lv_obj_set_height(ui_widget_1788364206337_13, 36);
    lv_obj_set_pos(ui_widget_1788364206337_13, 30, 182);
    lv_obj_add_flag(ui_widget_1788364206337_13, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364206337_13, ui_event_state_widget_1788364206337_13, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364206337_19 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_19, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_19, "");
    lv_obj_set_style_text_color(ui_widget_1788364206337_19, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_19, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_19, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_19, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_19, 30);
    lv_obj_set_height(ui_widget_1788364206337_19, 20);
    lv_obj_set_pos(ui_widget_1788364206337_19, 16, 294);
    ui_widget_1788364206337_26 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_26, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_26, "");
    lv_obj_set_style_text_color(ui_widget_1788364206337_26, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_26, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_26, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_26, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_26, 30);
    lv_obj_set_height(ui_widget_1788364206337_26, 20);
    lv_obj_set_pos(ui_widget_1788364206337_26, 16, 346);
    ui_widget_1788364206337_34 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_34, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_34, LV_SYMBOL_KEYBOARD);
    lv_obj_set_style_text_color(ui_widget_1788364206337_34, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_34, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_34, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_34, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_34, 30);
    lv_obj_set_height(ui_widget_1788364206337_34, 20);
    lv_obj_set_pos(ui_widget_1788364206337_34, 16, 434);
    ui_widget_1788364206337_41 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_41, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_41, LV_SYMBOL_VOLUME_MAX);
    lv_obj_set_style_text_color(ui_widget_1788364206337_41, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_41, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_41, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_41, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_41, 30);
    lv_obj_set_height(ui_widget_1788364206337_41, 20);
    lv_obj_set_pos(ui_widget_1788364206337_41, 16, 486);
    ui_widget_1788364206337_48 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_48, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_48, "");
    lv_obj_set_style_text_color(ui_widget_1788364206337_48, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_48, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_48, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_48, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_48, 30);
    lv_obj_set_height(ui_widget_1788364206337_48, 20);
    lv_obj_set_pos(ui_widget_1788364206337_48, 16, 538);
    ui_widget_1788364206337_7 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_7, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_7, "Bluetooth");
    lv_obj_set_style_text_color(ui_widget_1788364206337_7, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_7, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_7, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_7, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_7, 240);
    lv_obj_set_height(ui_widget_1788364206337_7, 18);
    lv_obj_set_pos(ui_widget_1788364206337_7, 58, 98);
    ui_widget_1788364206337_14 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364206337_14, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364206337_14, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364206337_14, lv_color_hex(0xE91E63), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364206337_14, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364206337_14, 6, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364206337_14_label = lv_label_create(ui_widget_1788364206337_14);
    lv_obj_add_flag(ui_widget_1788364206337_14_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364206337_14_label, "BLE (Active)");
    lv_obj_set_style_text_color(ui_widget_1788364206337_14_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364206337_14_label);
    lv_obj_set_width(ui_widget_1788364206337_14, 110);
    lv_obj_set_height(ui_widget_1788364206337_14, 36);
    lv_obj_set_pos(ui_widget_1788364206337_14, 148, 182);
    lv_obj_add_flag(ui_widget_1788364206337_14, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364206337_14, ui_event_state_widget_1788364206337_14, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364206337_20 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_20, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_20, "WH-1000XM5");
    lv_obj_set_style_text_color(ui_widget_1788364206337_20, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_20, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_20, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_20, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_20, 240);
    lv_obj_set_height(ui_widget_1788364206337_20, 18);
    lv_obj_set_pos(ui_widget_1788364206337_20, 58, 288);
    ui_widget_1788364206337_27 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_27, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_27, "MK750 Keyboard");
    lv_obj_set_style_text_color(ui_widget_1788364206337_27, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_27, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_27, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_27, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_27, 240);
    lv_obj_set_height(ui_widget_1788364206337_27, 18);
    lv_obj_set_pos(ui_widget_1788364206337_27, 58, 340);
    ui_widget_1788364206337_35 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_35, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_35, "Xiaomi Watch S3");
    lv_obj_set_style_text_color(ui_widget_1788364206337_35, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_35, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_35, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_35, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_35, 240);
    lv_obj_set_height(ui_widget_1788364206337_35, 18);
    lv_obj_set_pos(ui_widget_1788364206337_35, 58, 428);
    ui_widget_1788364206337_42 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_42, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_42, "BT Speaker Pro");
    lv_obj_set_style_text_color(ui_widget_1788364206337_42, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_42, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_42, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_42, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_42, 240);
    lv_obj_set_height(ui_widget_1788364206337_42, 18);
    lv_obj_set_pos(ui_widget_1788364206337_42, 58, 480);
    ui_widget_1788364206337_49 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_49, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_49, "Unknown Device");
    lv_obj_set_style_text_color(ui_widget_1788364206337_49, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_49, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_49, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_49, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_49, 240);
    lv_obj_set_height(ui_widget_1788364206337_49, 18);
    lv_obj_set_pos(ui_widget_1788364206337_49, 58, 532);
    ui_widget_1788364206337_8 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_8, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_8, "Discoverable as \"WatchForge-1\"");
    lv_obj_set_style_text_color(ui_widget_1788364206337_8, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_8, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_8, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_8, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_8, 240);
    lv_obj_set_height(ui_widget_1788364206337_8, 14);
    lv_obj_set_pos(ui_widget_1788364206337_8, 58, 116);
    ui_widget_1788364206337_15 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364206337_15, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364206337_15, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364206337_15, lv_color_hex(0xE91E63), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364206337_15, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364206337_15, 6, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788364206337_15, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788364206337_15, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364206337_15_label = lv_label_create(ui_widget_1788364206337_15);
    lv_obj_add_flag(ui_widget_1788364206337_15_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364206337_15_label, "Dual (BT+BLE) (Active)");
    lv_obj_set_style_text_color(ui_widget_1788364206337_15_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364206337_15_label);
    lv_obj_set_width(ui_widget_1788364206337_15, 110);
    lv_obj_set_height(ui_widget_1788364206337_15, 36);
    lv_obj_set_pos(ui_widget_1788364206337_15, 266, 182);
    lv_obj_add_flag(ui_widget_1788364206337_15, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364206337_15, ui_event_state_widget_1788364206337_15, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364206337_21 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_21, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_21, "Headphones - Connected");
    lv_obj_set_style_text_color(ui_widget_1788364206337_21, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_21, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_21, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_21, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_21, 240);
    lv_obj_set_height(ui_widget_1788364206337_21, 14);
    lv_obj_set_pos(ui_widget_1788364206337_21, 58, 306);
    ui_widget_1788364206337_28 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_28, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_28, "Keyboard - Paired");
    lv_obj_set_style_text_color(ui_widget_1788364206337_28, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_28, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_28, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_28, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_28, 240);
    lv_obj_set_height(ui_widget_1788364206337_28, 14);
    lv_obj_set_pos(ui_widget_1788364206337_28, 58, 358);
    ui_widget_1788364206337_36 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_36, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_36, "Smartwatch");
    lv_obj_set_style_text_color(ui_widget_1788364206337_36, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_36, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_36, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_36, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_36, 240);
    lv_obj_set_height(ui_widget_1788364206337_36, 14);
    lv_obj_set_pos(ui_widget_1788364206337_36, 58, 446);
    ui_widget_1788364206337_43 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_43, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_43, "Audio Speaker");
    lv_obj_set_style_text_color(ui_widget_1788364206337_43, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_43, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_43, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_43, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_43, 240);
    lv_obj_set_height(ui_widget_1788364206337_43, 14);
    lv_obj_set_pos(ui_widget_1788364206337_43, 58, 498);
    ui_widget_1788364206337_50 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_50, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_50, "BLE Peripheral");
    lv_obj_set_style_text_color(ui_widget_1788364206337_50, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_50, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_50, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_50, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_50, 240);
    lv_obj_set_height(ui_widget_1788364206337_50, 14);
    lv_obj_set_pos(ui_widget_1788364206337_50, 58, 550);
    ui_widget_1788364206337_9 = lv_switch_create(parent);
    lv_obj_add_state(ui_widget_1788364206337_9, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364206337_9, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364206337_9, lv_color_hex(0x2196F3), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364206337_9, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364206337_9, 44);
    lv_obj_set_height(ui_widget_1788364206337_9, 24);
    lv_obj_set_pos(ui_widget_1788364206337_9, 350, 104);
    lv_obj_add_flag(ui_widget_1788364206337_9, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364206337_9, ui_event_state_widget_1788364206337_9, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364206337_22 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_22, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_22, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788364206337_22, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_22, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_22, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_22, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_22, 20);
    lv_obj_set_height(ui_widget_1788364206337_22, 20);
    lv_obj_set_pos(ui_widget_1788364206337_22, 370, 294);
    ui_widget_1788364206337_29 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_29, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_29, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788364206337_29, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_29, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_29, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_29, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_29, 20);
    lv_obj_set_height(ui_widget_1788364206337_29, 20);
    lv_obj_set_pos(ui_widget_1788364206337_29, 370, 346);
    ui_widget_1788364206337_37 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_37, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_37, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788364206337_37, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_37, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_37, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_37, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_37, 20);
    lv_obj_set_height(ui_widget_1788364206337_37, 20);
    lv_obj_set_pos(ui_widget_1788364206337_37, 370, 434);
    ui_widget_1788364206337_44 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_44, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_44, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788364206337_44, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_44, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_44, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_44, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_44, 20);
    lv_obj_set_height(ui_widget_1788364206337_44, 20);
    lv_obj_set_pos(ui_widget_1788364206337_44, 370, 486);
    ui_widget_1788364206337_51 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364206337_51, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364206337_51, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788364206337_51, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364206337_51, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364206337_51, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364206337_51, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364206337_51, 20);
    lv_obj_set_height(ui_widget_1788364206337_51, 20);
    lv_obj_set_pos(ui_widget_1788364206337_51, 370, 538);
    // Status Bar Mask Shield (prevents scrolling bleed-through & eliminates overdraw)
    lv_obj_t *ui_screen_1788364204721_status_bar_shield = lv_obj_create(ui_screen_1788364204721);
    lv_obj_set_pos(ui_screen_1788364204721_status_bar_shield, 0, 0);
    lv_obj_set_size(ui_screen_1788364204721_status_bar_shield, LV_PCT(100), 28);
    lv_obj_clear_flag(ui_screen_1788364204721_status_bar_shield, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_screen_1788364204721_status_bar_shield, LV_OBJ_FLAG_FLOATING);
    lv_obj_set_style_bg_color(ui_screen_1788364204721_status_bar_shield, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788364204721_status_bar_shield, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364204721_status_bar_shield, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788364204721_status_bar_shield, 0, LV_PART_MAIN);

    // Fixed Top-Layer Status Bar & Persistent Overlays
    parent = ui_screen_1788364204721;
    ui_widget_1788446259908 = lv_obj_create(parent);
    lv_obj_add_flag(ui_widget_1788446259908, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_widget_1788446259908, LV_OBJ_FLAG_FLOATING);
    lv_obj_clear_flag(ui_widget_1788446259908, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788446259908, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_ext_click_area(ui_widget_1788446259908, 15);
    lv_obj_set_style_bg_color(ui_widget_1788446259908, lv_color_hex(0xCBD5E1), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788446259908, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788446259908, 3, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788446259908, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788446259908, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_widget_1788446259908, ui_event_widget_1788446259908_navbar, LV_EVENT_ALL, NULL);
    lv_obj_set_width(ui_widget_1788446259908, 140);
    lv_obj_set_height(ui_widget_1788446259908, 6);
    lv_obj_align(ui_widget_1788446259908, LV_ALIGN_BOTTOM_MID, 0, -8);
    lv_obj_move_foreground(ui_widget_1788446259908);
    ui_screen_1788364204721_sbsplit_1784791335829_clock = lv_label_create(parent);
    lv_label_set_text(ui_screen_1788364204721_sbsplit_1784791335829_clock, "10:09");
    lv_obj_set_style_text_color(ui_screen_1788364204721_sbsplit_1784791335829_clock, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_screen_1788364204721_sbsplit_1784791335829_clock, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364204721_sbsplit_1784791335829_clock, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788364204721_sbsplit_1784791335829_clock, &ui_font_montserrat_11, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788364204721_sbsplit_1784791335829_clock, 50);
    lv_obj_set_height(ui_screen_1788364204721_sbsplit_1784791335829_clock, 24);
    lv_obj_set_pos(ui_screen_1788364204721_sbsplit_1784791335829_clock, 80, 4);
    // -- Status Wi-Fi Indicator --
    ui_screen_1788364204721_sbsplit_1784791335829_wifi = lv_label_create(parent);
    lv_obj_clear_flag(ui_screen_1788364204721_sbsplit_1784791335829_wifi, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_label_set_text(ui_screen_1788364204721_sbsplit_1784791335829_wifi, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_screen_1788364204721_sbsplit_1784791335829_wifi, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364204721_sbsplit_1784791335829_wifi, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788364204721_sbsplit_1784791335829_wifi, 34);
    lv_obj_set_height(ui_screen_1788364204721_sbsplit_1784791335829_wifi, 44);
    lv_obj_set_pos(ui_screen_1788364204721_sbsplit_1784791335829_wifi, 242, -6);
    // -- Status Battery Pill Badge --
    ui_screen_1788364204721_sbsplit_1784791335829_battery = lv_obj_create(parent);
    lv_obj_clear_flag(ui_screen_1788364204721_sbsplit_1784791335829_battery, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_opa(ui_screen_1788364204721_sbsplit_1784791335829_battery, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364204721_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364204721_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);

    // 1. Percentage Text Label
    ui_screen_1788364204721_sbsplit_1784791335829_battery_lbl = lv_label_create(ui_screen_1788364204721_sbsplit_1784791335829_battery);
    lv_label_set_text(ui_screen_1788364204721_sbsplit_1784791335829_battery_lbl, "80%");
    lv_obj_set_style_text_color(ui_screen_1788364204721_sbsplit_1784791335829_battery_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788364204721_sbsplit_1784791335829_battery_lbl, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_align(ui_screen_1788364204721_sbsplit_1784791335829_battery_lbl, LV_ALIGN_LEFT_MID);

    // 2. Battery Pill Outer Frame
    lv_obj_t *ui_screen_1788364204721_sbsplit_1784791335829_battery_pill = lv_obj_create(ui_screen_1788364204721_sbsplit_1784791335829_battery);
    lv_obj_clear_flag(ui_screen_1788364204721_sbsplit_1784791335829_battery_pill, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(ui_screen_1788364204721_sbsplit_1784791335829_battery_pill, 24, 13);
    lv_obj_set_align(ui_screen_1788364204721_sbsplit_1784791335829_battery_pill, LV_ALIGN_RIGHT_MID);
    lv_obj_set_style_bg_opa(ui_screen_1788364204721_sbsplit_1784791335829_battery_pill, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_screen_1788364204721_sbsplit_1784791335829_battery_pill, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364204721_sbsplit_1784791335829_battery_pill, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788364204721_sbsplit_1784791335829_battery_pill, 3, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364204721_sbsplit_1784791335829_battery_pill, 2, LV_PART_MAIN);

    // 3. Battery Inner Fill Level (Bar)
    ui_screen_1788364204721_sbsplit_1784791335829_battery_bar = lv_bar_create(ui_screen_1788364204721_sbsplit_1784791335829_battery_pill);
    lv_obj_set_size(ui_screen_1788364204721_sbsplit_1784791335829_battery_bar, LV_PCT(100), LV_PCT(100));
    lv_bar_set_range(ui_screen_1788364204721_sbsplit_1784791335829_battery_bar, 0, 100);
    lv_bar_set_value(ui_screen_1788364204721_sbsplit_1784791335829_battery_bar, 80, LV_ANIM_OFF);
    lv_obj_set_style_bg_opa(ui_screen_1788364204721_sbsplit_1784791335829_battery_bar, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364204721_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364204721_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364204721_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_pad_all(ui_screen_1788364204721_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_screen_1788364204721_sbsplit_1784791335829_battery_bar, lv_color_hex(0x10B981), LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_screen_1788364204721_sbsplit_1784791335829_battery_bar, 1, LV_PART_INDICATOR);
    lv_obj_set_width(ui_screen_1788364204721_sbsplit_1784791335829_battery, 50);
    lv_obj_set_height(ui_screen_1788364204721_sbsplit_1784791335829_battery, 24);
    lv_obj_set_pos(ui_screen_1788364204721_sbsplit_1784791335829_battery, 268, 4);
}

lv_obj_t *ui_screen_1788364230995 = NULL;
lv_obj_t *ui_widget_1788364240559_1;
lv_obj_t *ui_widget_1788364240559_4;
lv_obj_t *ui_widget_1788364240559_8;
lv_obj_t *ui_widget_1788364240559_13;
lv_obj_t *ui_widget_1788364240559_14;
lv_obj_t *ui_widget_1788364240559_21;
lv_obj_t *ui_widget_1788364240559_25;
lv_obj_t *ui_widget_1788364240559_26;
lv_obj_t *ui_widget_1788364240559_33;
lv_obj_t *ui_widget_1788364240559_2;
lv_obj_t *ui_widget_1788364240559_5;
lv_obj_t *ui_widget_1788364240559_9;
lv_obj_t *ui_widget_1788364240559_15;
lv_obj_t *ui_widget_1788364240559_22;
lv_obj_t *ui_widget_1788364240559_27;
lv_obj_t *ui_widget_1788364240559_34;
lv_obj_t *ui_widget_1788364240559_3;
lv_obj_t *ui_widget_1788364240559_6;
lv_obj_t *ui_widget_1788364240559_10;
lv_obj_t *ui_widget_1788364240559_16;
lv_obj_t *ui_widget_1788364240559_23;
lv_obj_t *ui_widget_1788364240559_28;
lv_obj_t *ui_widget_1788364240559_35;
lv_obj_t *ui_widget_1788364240559_7;
lv_obj_t *ui_widget_1788364240559_11;
lv_obj_t *ui_widget_1788364240559_17;
lv_obj_t *ui_widget_1788364240559_24;
lv_obj_t *ui_widget_1788364240559_29;
lv_obj_t *ui_widget_1788364240559_36;
lv_obj_t *ui_widget_1788364240559_12;
lv_obj_t *ui_widget_1788364240559_18;
lv_obj_t *ui_widget_1788364240559_30;
lv_obj_t *ui_widget_1788364240559_37;
lv_obj_t *ui_widget_1788364240559_19;
lv_obj_t *ui_widget_1788364240559_31;
lv_obj_t *ui_widget_1788364240559_38;
lv_obj_t *ui_widget_1788364240559_20;
lv_obj_t *ui_widget_1788364240559_32;
lv_obj_t *ui_widget_1788364240559_39;
lv_obj_t *ui_widget_1788446262740;
lv_obj_t *ui_screen_1788364230995_sbsplit_1784791335829_clock;
lv_obj_t *ui_screen_1788364230995_sbsplit_1784791335829_wifi;
lv_obj_t *ui_screen_1788364230995_sbsplit_1784791335829_battery;
lv_obj_t *ui_screen_1788364230995_sbsplit_1784791335829_battery_bar;
lv_obj_t *ui_screen_1788364230995_sbsplit_1784791335829_battery_lbl;

void ui_screen_1788364230995_screen_init(void) {
    ui_screen_1788364230995 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_screen_1788364230995, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_screen_1788364230995, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788364230995, 255, LV_PART_MAIN);

    lv_obj_add_event_cb(ui_screen_1788364230995, ui_event_screen_1788364230995_screen, LV_EVENT_ALL, NULL);

    lv_obj_t *parent = ui_screen_1788364230995;

    // Inner scroll container for body content (strictly clipped below status bar)
    lv_obj_t *ui_screen_1788364230995_scroll_cont = lv_obj_create(ui_screen_1788364230995);
    lv_obj_set_pos(ui_screen_1788364230995_scroll_cont, 0, 28);
    lv_obj_set_size(ui_screen_1788364230995_scroll_cont, LV_PCT(100), LV_PCT(100));
    lv_obj_add_flag(ui_screen_1788364230995_scroll_cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(ui_screen_1788364230995_scroll_cont, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_scroll_dir(ui_screen_1788364230995_scroll_cont, LV_DIR_VER);
    lv_obj_add_flag(ui_screen_1788364230995_scroll_cont, LV_OBJ_FLAG_SCROLL_ELASTIC);
    lv_obj_set_scroll_snap_y(ui_screen_1788364230995_scroll_cont, LV_SCROLL_SNAP_NONE);
    lv_obj_set_style_bg_opa(ui_screen_1788364230995_scroll_cont, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364230995_scroll_cont, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364230995_scroll_cont, 0, LV_PART_MAIN);
    parent = ui_screen_1788364230995_scroll_cont;
    ui_widget_1788364240559_8 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_8, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_8, "CHARGING THRESHOLD");
    lv_obj_set_style_text_color(ui_widget_1788364240559_8, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_8, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_8, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_8, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_8, 300);
    lv_obj_set_height(ui_widget_1788364240559_8, 18);
    lv_obj_set_pos(ui_widget_1788364240559_8, 18, 220);
    ui_widget_1788364240559_13 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_13, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_13, "SCREEN-ON TIME");
    lv_obj_set_style_text_color(ui_widget_1788364240559_13, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_13, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_13, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_13, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_13, 300);
    lv_obj_set_height(ui_widget_1788364240559_13, 18);
    lv_obj_set_pos(ui_widget_1788364240559_13, 18, 334);
    ui_widget_1788364240559_21 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_21, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_21, "POWER MODE");
    lv_obj_set_style_text_color(ui_widget_1788364240559_21, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_21, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_21, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_21, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_21, 300);
    lv_obj_set_height(ui_widget_1788364240559_21, 18);
    lv_obj_set_pos(ui_widget_1788364240559_21, 18, 424);
    ui_widget_1788364240559_25 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_25, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_25, "WAKE GESTURES");
    lv_obj_set_style_text_color(ui_widget_1788364240559_25, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_25, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_25, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_25, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_25, 300);
    lv_obj_set_height(ui_widget_1788364240559_25, 18);
    lv_obj_set_pos(ui_widget_1788364240559_25, 18, 540);
    ui_widget_1788364240559_2 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364240559_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364240559_2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_2, lv_color_hex(0x141016), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364240559_2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364240559_2, 18, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364240559_2_label = lv_label_create(ui_widget_1788364240559_2);
    lv_obj_add_flag(ui_widget_1788364240559_2_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364240559_2_label, "<-");
    lv_obj_set_style_text_color(ui_widget_1788364240559_2_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364240559_2_label);
    lv_obj_set_width(ui_widget_1788364240559_2, 36);
    lv_obj_set_height(ui_widget_1788364240559_2, 36);
    lv_obj_set_pos(ui_widget_1788364240559_2, 46, 26);
    lv_obj_add_flag(ui_widget_1788364240559_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364240559_2, ui_event_widget_1788364240559_2, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364240559_5 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_5, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_5, "88%");
    lv_obj_set_style_text_color(ui_widget_1788364240559_5, lv_color_hex(0x81C784), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_5, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_5, &ui_font_montserrat_48, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_5, 100);
    lv_obj_set_height(ui_widget_1788364240559_5, 56);
    lv_obj_set_pos(ui_widget_1788364240559_5, 26, 102);
    ui_widget_1788364240559_22 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364240559_22, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364240559_22, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_22, lv_color_hex(0xB71010), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364240559_22, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364240559_22, 14, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788364240559_22, lv_color_hex(0xF44336), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788364240559_22, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364240559_22_label = lv_label_create(ui_widget_1788364240559_22);
    lv_obj_add_flag(ui_widget_1788364240559_22_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364240559_22_label, LV_SYMBOL_CHARGE " Performance (Active)");
    lv_obj_set_style_text_color(ui_widget_1788364240559_22_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364240559_22_label);
    lv_obj_set_width(ui_widget_1788364240559_22, 120);
    lv_obj_set_height(ui_widget_1788364240559_22, 72);
    lv_obj_set_pos(ui_widget_1788364240559_22, 18, 448);
    lv_obj_add_flag(ui_widget_1788364240559_22, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364240559_22, ui_event_state_widget_1788364240559_22, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364240559_3 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_3, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_3, "Battery & Power");
    lv_obj_set_style_text_color(ui_widget_1788364240559_3, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_3, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_3, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_3, 200);
    lv_obj_set_height(ui_widget_1788364240559_3, 26);
    lv_obj_set_pos(ui_widget_1788364240559_3, 96, 34);
    ui_widget_1788364240559_6 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_6, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_6, LV_SYMBOL_CHARGE " Charging - ~1h 20m to full");
    lv_obj_set_style_text_color(ui_widget_1788364240559_6, lv_color_hex(0xFFB74D), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_6, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_6, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_6, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_6, 200);
    lv_obj_set_height(ui_widget_1788364240559_6, 18);
    lv_obj_set_pos(ui_widget_1788364240559_6, 26, 170);
    ui_widget_1788364240559_10 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_10, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_10, "Charge Limit");
    lv_obj_set_style_text_color(ui_widget_1788364240559_10, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_10, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_10, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_10, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_10, 250);
    lv_obj_set_height(ui_widget_1788364240559_10, 18);
    lv_obj_set_pos(ui_widget_1788364240559_10, 26, 250);
    ui_widget_1788364240559_16 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_16, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_16, "");
    lv_obj_set_style_text_color(ui_widget_1788364240559_16, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_16, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_16, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_16, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_16, 30);
    lv_obj_set_height(ui_widget_1788364240559_16, 20);
    lv_obj_set_pos(ui_widget_1788364240559_16, 18, 372);
    ui_widget_1788364240559_23 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364240559_23, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364240559_23, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_23, lv_color_hex(0x10B981), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364240559_23, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_23, lv_color_hex(0x1565C0), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(ui_widget_1788364240559_23, lv_color_hex(0x1976D2), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(ui_widget_1788364240559_23, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364240559_23, 14, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364240559_23_label = lv_label_create(ui_widget_1788364240559_23);
    lv_obj_add_flag(ui_widget_1788364240559_23_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364240559_23_label, " Balanced (Active)");
    lv_obj_set_style_text_color(ui_widget_1788364240559_23_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364240559_23_label);
    lv_obj_set_width(ui_widget_1788364240559_23, 120);
    lv_obj_set_height(ui_widget_1788364240559_23, 72);
    lv_obj_set_pos(ui_widget_1788364240559_23, 146, 448);
    lv_obj_add_flag(ui_widget_1788364240559_23, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364240559_23, ui_event_state_widget_1788364240559_23, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364240559_28 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_28, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_28, "");
    lv_obj_set_style_text_color(ui_widget_1788364240559_28, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_28, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_28, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_28, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_28, 30);
    lv_obj_set_height(ui_widget_1788364240559_28, 20);
    lv_obj_set_pos(ui_widget_1788364240559_28, 18, 578);
    ui_widget_1788364240559_35 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_35, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_35, "");
    lv_obj_set_style_text_color(ui_widget_1788364240559_35, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_35, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_35, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_35, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_35, 30);
    lv_obj_set_height(ui_widget_1788364240559_35, 20);
    lv_obj_set_pos(ui_widget_1788364240559_35, 18, 630);
    ui_widget_1788364240559_7 = lv_bar_create(parent);
    lv_bar_set_range(ui_widget_1788364240559_7, 0, 100);
    lv_bar_set_value(ui_widget_1788364240559_7, 88, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_7, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_7, lv_color_hex(0x000000), LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_widget_1788364240559_7, 6, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364240559_7, 6, LV_PART_INDICATOR);
    lv_obj_set_width(ui_widget_1788364240559_7, 362);
    lv_obj_set_height(ui_widget_1788364240559_7, 12);
    lv_obj_set_pos(ui_widget_1788364240559_7, 26, 152);
    ui_widget_1788364240559_11 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_11, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_11, "80%");
    lv_obj_set_style_text_color(ui_widget_1788364240559_11, lv_color_hex(0x81C784), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_11, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_11, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_11, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_11, 56);
    lv_obj_set_height(ui_widget_1788364240559_11, 18);
    lv_obj_set_pos(ui_widget_1788364240559_11, 332, 250);
    ui_widget_1788364240559_17 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_17, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_17, "Screen Timeout");
    lv_obj_set_style_text_color(ui_widget_1788364240559_17, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_17, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_17, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_17, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_17, 240);
    lv_obj_set_height(ui_widget_1788364240559_17, 18);
    lv_obj_set_pos(ui_widget_1788364240559_17, 60, 366);
    ui_widget_1788364240559_24 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364240559_24, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364240559_24, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_24, lv_color_hex(0x10B981), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364240559_24, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364240559_24, 14, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788364240559_24, lv_color_hex(0x4CAF50), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788364240559_24, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364240559_24_label = lv_label_create(ui_widget_1788364240559_24);
    lv_obj_add_flag(ui_widget_1788364240559_24_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364240559_24_label, " Eco Saving (Active)");
    lv_obj_set_style_text_color(ui_widget_1788364240559_24_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364240559_24_label);
    lv_obj_set_width(ui_widget_1788364240559_24, 120);
    lv_obj_set_height(ui_widget_1788364240559_24, 72);
    lv_obj_set_pos(ui_widget_1788364240559_24, 276, 448);
    lv_obj_add_flag(ui_widget_1788364240559_24, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364240559_24, ui_event_state_widget_1788364240559_24, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364240559_29 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_29, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_29, "Raise to Wake");
    lv_obj_set_style_text_color(ui_widget_1788364240559_29, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_29, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_29, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_29, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_29, 240);
    lv_obj_set_height(ui_widget_1788364240559_29, 18);
    lv_obj_set_pos(ui_widget_1788364240559_29, 60, 572);
    ui_widget_1788364240559_36 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_36, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_36, "Double Tap to Wake");
    lv_obj_set_style_text_color(ui_widget_1788364240559_36, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_36, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_36, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_36, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_36, 240);
    lv_obj_set_height(ui_widget_1788364240559_36, 18);
    lv_obj_set_pos(ui_widget_1788364240559_36, 60, 624);
    ui_widget_1788364240559_12 = lv_slider_create(parent);
    lv_slider_set_range(ui_widget_1788364240559_12, 60, 100);
    lv_slider_set_value(ui_widget_1788364240559_12, 80, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_12, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_12, lv_color_hex(0x66BB6A), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_12, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364240559_12, 362);
    lv_obj_set_height(ui_widget_1788364240559_12, 20);
    lv_obj_set_pos(ui_widget_1788364240559_12, 26, 274);
    ui_widget_1788364240559_18 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_18, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_18, "30 seconds");
    lv_obj_set_style_text_color(ui_widget_1788364240559_18, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_18, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_18, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_18, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_18, 240);
    lv_obj_set_height(ui_widget_1788364240559_18, 14);
    lv_obj_set_pos(ui_widget_1788364240559_18, 60, 384);
    ui_widget_1788364240559_30 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_30, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_30, "Lift wrist to turn on display");
    lv_obj_set_style_text_color(ui_widget_1788364240559_30, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_30, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_30, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_30, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_30, 240);
    lv_obj_set_height(ui_widget_1788364240559_30, 14);
    lv_obj_set_pos(ui_widget_1788364240559_30, 60, 590);
    ui_widget_1788364240559_37 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_37, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_37, "Double tap screen to wake");
    lv_obj_set_style_text_color(ui_widget_1788364240559_37, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_37, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_37, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_37, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_37, 240);
    lv_obj_set_height(ui_widget_1788364240559_37, 14);
    lv_obj_set_pos(ui_widget_1788364240559_37, 60, 642);
    ui_widget_1788364240559_19 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364240559_19, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364240559_19, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788364240559_19, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364240559_19, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364240559_19, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364240559_19, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364240559_19, 20);
    lv_obj_set_height(ui_widget_1788364240559_19, 20);
    lv_obj_set_pos(ui_widget_1788364240559_19, 372, 372);
    ui_widget_1788364240559_31 = lv_switch_create(parent);
    lv_obj_add_state(ui_widget_1788364240559_31, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_31, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_31, lv_color_hex(0x2196F3), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_31, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364240559_31, 44);
    lv_obj_set_height(ui_widget_1788364240559_31, 24);
    lv_obj_set_pos(ui_widget_1788364240559_31, 360, 576);
    ui_widget_1788364240559_38 = lv_switch_create(parent);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_38, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_38, lv_color_hex(0xFFFFFF), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364240559_38, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364240559_38, 44);
    lv_obj_set_height(ui_widget_1788364240559_38, 24);
    lv_obj_set_pos(ui_widget_1788364240559_38, 360, 628);
    // Status Bar Mask Shield (prevents scrolling bleed-through & eliminates overdraw)
    lv_obj_t *ui_screen_1788364230995_status_bar_shield = lv_obj_create(ui_screen_1788364230995);
    lv_obj_set_pos(ui_screen_1788364230995_status_bar_shield, 0, 0);
    lv_obj_set_size(ui_screen_1788364230995_status_bar_shield, LV_PCT(100), 28);
    lv_obj_clear_flag(ui_screen_1788364230995_status_bar_shield, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_screen_1788364230995_status_bar_shield, LV_OBJ_FLAG_FLOATING);
    lv_obj_set_style_bg_color(ui_screen_1788364230995_status_bar_shield, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788364230995_status_bar_shield, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364230995_status_bar_shield, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788364230995_status_bar_shield, 0, LV_PART_MAIN);

    // Fixed Top-Layer Status Bar & Persistent Overlays
    parent = ui_screen_1788364230995;
    ui_widget_1788446262740 = lv_obj_create(parent);
    lv_obj_add_flag(ui_widget_1788446262740, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_widget_1788446262740, LV_OBJ_FLAG_FLOATING);
    lv_obj_clear_flag(ui_widget_1788446262740, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788446262740, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_ext_click_area(ui_widget_1788446262740, 15);
    lv_obj_set_style_bg_color(ui_widget_1788446262740, lv_color_hex(0xCBD5E1), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788446262740, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788446262740, 3, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788446262740, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788446262740, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_widget_1788446262740, ui_event_widget_1788446262740_navbar, LV_EVENT_ALL, NULL);
    lv_obj_set_width(ui_widget_1788446262740, 140);
    lv_obj_set_height(ui_widget_1788446262740, 6);
    lv_obj_align(ui_widget_1788446262740, LV_ALIGN_BOTTOM_MID, 0, -8);
    lv_obj_move_foreground(ui_widget_1788446262740);
    ui_screen_1788364230995_sbsplit_1784791335829_clock = lv_label_create(parent);
    lv_label_set_text(ui_screen_1788364230995_sbsplit_1784791335829_clock, "10:09");
    lv_obj_set_style_text_color(ui_screen_1788364230995_sbsplit_1784791335829_clock, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_screen_1788364230995_sbsplit_1784791335829_clock, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364230995_sbsplit_1784791335829_clock, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788364230995_sbsplit_1784791335829_clock, &ui_font_montserrat_11, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788364230995_sbsplit_1784791335829_clock, 50);
    lv_obj_set_height(ui_screen_1788364230995_sbsplit_1784791335829_clock, 24);
    lv_obj_set_pos(ui_screen_1788364230995_sbsplit_1784791335829_clock, 80, 4);
    // -- Status Wi-Fi Indicator --
    ui_screen_1788364230995_sbsplit_1784791335829_wifi = lv_label_create(parent);
    lv_obj_clear_flag(ui_screen_1788364230995_sbsplit_1784791335829_wifi, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_label_set_text(ui_screen_1788364230995_sbsplit_1784791335829_wifi, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_screen_1788364230995_sbsplit_1784791335829_wifi, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364230995_sbsplit_1784791335829_wifi, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788364230995_sbsplit_1784791335829_wifi, 34);
    lv_obj_set_height(ui_screen_1788364230995_sbsplit_1784791335829_wifi, 44);
    lv_obj_set_pos(ui_screen_1788364230995_sbsplit_1784791335829_wifi, 242, -6);
    // -- Status Battery Pill Badge --
    ui_screen_1788364230995_sbsplit_1784791335829_battery = lv_obj_create(parent);
    lv_obj_clear_flag(ui_screen_1788364230995_sbsplit_1784791335829_battery, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_opa(ui_screen_1788364230995_sbsplit_1784791335829_battery, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364230995_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364230995_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);

    // 1. Percentage Text Label
    ui_screen_1788364230995_sbsplit_1784791335829_battery_lbl = lv_label_create(ui_screen_1788364230995_sbsplit_1784791335829_battery);
    lv_label_set_text(ui_screen_1788364230995_sbsplit_1784791335829_battery_lbl, "80%");
    lv_obj_set_style_text_color(ui_screen_1788364230995_sbsplit_1784791335829_battery_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788364230995_sbsplit_1784791335829_battery_lbl, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_align(ui_screen_1788364230995_sbsplit_1784791335829_battery_lbl, LV_ALIGN_LEFT_MID);

    // 2. Battery Pill Outer Frame
    lv_obj_t *ui_screen_1788364230995_sbsplit_1784791335829_battery_pill = lv_obj_create(ui_screen_1788364230995_sbsplit_1784791335829_battery);
    lv_obj_clear_flag(ui_screen_1788364230995_sbsplit_1784791335829_battery_pill, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(ui_screen_1788364230995_sbsplit_1784791335829_battery_pill, 24, 13);
    lv_obj_set_align(ui_screen_1788364230995_sbsplit_1784791335829_battery_pill, LV_ALIGN_RIGHT_MID);
    lv_obj_set_style_bg_opa(ui_screen_1788364230995_sbsplit_1784791335829_battery_pill, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_screen_1788364230995_sbsplit_1784791335829_battery_pill, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364230995_sbsplit_1784791335829_battery_pill, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788364230995_sbsplit_1784791335829_battery_pill, 3, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364230995_sbsplit_1784791335829_battery_pill, 2, LV_PART_MAIN);

    // 3. Battery Inner Fill Level (Bar)
    ui_screen_1788364230995_sbsplit_1784791335829_battery_bar = lv_bar_create(ui_screen_1788364230995_sbsplit_1784791335829_battery_pill);
    lv_obj_set_size(ui_screen_1788364230995_sbsplit_1784791335829_battery_bar, LV_PCT(100), LV_PCT(100));
    lv_bar_set_range(ui_screen_1788364230995_sbsplit_1784791335829_battery_bar, 0, 100);
    lv_bar_set_value(ui_screen_1788364230995_sbsplit_1784791335829_battery_bar, 80, LV_ANIM_OFF);
    lv_obj_set_style_bg_opa(ui_screen_1788364230995_sbsplit_1784791335829_battery_bar, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364230995_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364230995_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364230995_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_pad_all(ui_screen_1788364230995_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_screen_1788364230995_sbsplit_1784791335829_battery_bar, lv_color_hex(0x10B981), LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_screen_1788364230995_sbsplit_1784791335829_battery_bar, 1, LV_PART_INDICATOR);
    lv_obj_set_width(ui_screen_1788364230995_sbsplit_1784791335829_battery, 50);
    lv_obj_set_height(ui_screen_1788364230995_sbsplit_1784791335829_battery, 24);
    lv_obj_set_pos(ui_screen_1788364230995_sbsplit_1784791335829_battery, 268, 4);
}

lv_obj_t *ui_screen_1788364292989 = NULL;
lv_obj_t *ui_widget_1788364295835_1;
lv_obj_t *ui_widget_1788364295835_4;
lv_obj_t *ui_widget_1788364295835_8;
lv_obj_t *ui_widget_1788364295835_15;
lv_obj_t *ui_widget_1788364295835_22;
lv_obj_t *ui_widget_1788364295835_29;
lv_obj_t *ui_widget_1788364295835_36;
lv_obj_t *ui_widget_1788364295835_43;
lv_obj_t *ui_widget_1788364295835_2;
lv_obj_t *ui_widget_1788364295835_5;
lv_obj_t *ui_widget_1788364295835_9;
lv_obj_t *ui_widget_1788364295835_16;
lv_obj_t *ui_widget_1788364295835_23;
lv_obj_t *ui_widget_1788364295835_30;
lv_obj_t *ui_widget_1788364295835_37;
lv_obj_t *ui_widget_1788364295835_3;
lv_obj_t *ui_widget_1788364295835_6;
lv_obj_t *ui_widget_1788364295835_10;
lv_obj_t *ui_widget_1788364295835_17;
lv_obj_t *ui_widget_1788364295835_24;
lv_obj_t *ui_widget_1788364295835_31;
lv_obj_t *ui_widget_1788364295835_38;
lv_obj_t *ui_widget_1788364295835_7;
lv_obj_t *ui_widget_1788364295835_11;
lv_obj_t *ui_widget_1788364295835_18;
lv_obj_t *ui_widget_1788364295835_25;
lv_obj_t *ui_widget_1788364295835_32;
lv_obj_t *ui_widget_1788364295835_39;
lv_obj_t *ui_widget_1788364295835_12;
lv_obj_t *ui_widget_1788364295835_19;
lv_obj_t *ui_widget_1788364295835_26;
lv_obj_t *ui_widget_1788364295835_33;
lv_obj_t *ui_widget_1788364295835_40;
lv_obj_t *ui_widget_1788364295835_14;
lv_obj_t *ui_widget_1788364295835_21;
lv_obj_t *ui_widget_1788364295835_28;
lv_obj_t *ui_widget_1788364295835_35;
lv_obj_t *ui_widget_1788364295835_42;
lv_obj_t *ui_widget_1788446265684;
lv_obj_t *ui_screen_1788364292989_sbsplit_1784791335829_clock;
lv_obj_t *ui_screen_1788364292989_sbsplit_1784791335829_wifi;
lv_obj_t *ui_screen_1788364292989_sbsplit_1784791335829_battery;
lv_obj_t *ui_screen_1788364292989_sbsplit_1784791335829_battery_bar;
lv_obj_t *ui_screen_1788364292989_sbsplit_1784791335829_battery_lbl;

void ui_screen_1788364292989_screen_init(void) {
    ui_screen_1788364292989 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_screen_1788364292989, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_screen_1788364292989, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788364292989, 255, LV_PART_MAIN);

    lv_obj_add_event_cb(ui_screen_1788364292989, ui_event_screen_1788364292989_screen, LV_EVENT_ALL, NULL);

    lv_obj_t *parent = ui_screen_1788364292989;

    // Inner scroll container for body content (strictly clipped below status bar)
    lv_obj_t *ui_screen_1788364292989_scroll_cont = lv_obj_create(ui_screen_1788364292989);
    lv_obj_set_pos(ui_screen_1788364292989_scroll_cont, 0, 28);
    lv_obj_set_size(ui_screen_1788364292989_scroll_cont, LV_PCT(100), LV_PCT(100));
    lv_obj_add_flag(ui_screen_1788364292989_scroll_cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(ui_screen_1788364292989_scroll_cont, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_scroll_dir(ui_screen_1788364292989_scroll_cont, LV_DIR_VER);
    lv_obj_add_flag(ui_screen_1788364292989_scroll_cont, LV_OBJ_FLAG_SCROLL_ELASTIC);
    lv_obj_set_scroll_snap_y(ui_screen_1788364292989_scroll_cont, LV_SCROLL_SNAP_NONE);
    lv_obj_set_style_bg_opa(ui_screen_1788364292989_scroll_cont, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364292989_scroll_cont, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364292989_scroll_cont, 0, LV_PART_MAIN);
    parent = ui_screen_1788364292989_scroll_cont;
    ui_widget_1788364295835_43 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364295835_43, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364295835_43, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364295835_43, lv_color_hex(0x04121e), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364295835_43, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364295835_43, 14, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788364295835_43, lv_color_hex(0x2196F3), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788364295835_43, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364295835_43_label = lv_label_create(ui_widget_1788364295835_43);
    lv_obj_add_flag(ui_widget_1788364295835_43_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364295835_43_label, "  Check for Software Update");
    lv_obj_set_style_text_color(ui_widget_1788364295835_43_label, lv_color_hex(0x90CAF9), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364295835_43_label);
    lv_obj_set_width(ui_widget_1788364295835_43, 378);
    lv_obj_set_height(ui_widget_1788364295835_43, 48);
    lv_obj_set_pos(ui_widget_1788364295835_43, 16, 480);
    ui_widget_1788364295835_2 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364295835_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364295835_2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364295835_2, lv_color_hex(0x141016), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364295835_2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364295835_2, 18, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364295835_2_label = lv_label_create(ui_widget_1788364295835_2);
    lv_obj_add_flag(ui_widget_1788364295835_2_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364295835_2_label, "<-");
    lv_obj_set_style_text_color(ui_widget_1788364295835_2_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364295835_2_label);
    lv_obj_set_width(ui_widget_1788364295835_2, 36);
    lv_obj_set_height(ui_widget_1788364295835_2, 36);
    lv_obj_set_pos(ui_widget_1788364295835_2, 46, 32);
    lv_obj_add_flag(ui_widget_1788364295835_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364295835_2, ui_event_widget_1788364295835_2, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364295835_5 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_5, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_5, "WatchForge Pro S3");
    lv_obj_set_style_text_color(ui_widget_1788364295835_5, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_5, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_5, &ui_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_5, 362);
    lv_obj_set_height(ui_widget_1788364295835_5, 28);
    lv_obj_set_pos(ui_widget_1788364295835_5, 24, 102);
    ui_widget_1788364295835_3 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_3, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_3, "About Device");
    lv_obj_set_style_text_color(ui_widget_1788364295835_3, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_3, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_3, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_3, 300);
    lv_obj_set_height(ui_widget_1788364295835_3, 26);
    lv_obj_set_pos(ui_widget_1788364295835_3, 104, 36);
    ui_widget_1788364295835_6 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_6, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_6, "ESP32-S3 - CO5300 AMOLED 410*502");
    lv_obj_set_style_text_color(ui_widget_1788364295835_6, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_6, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_6, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_6, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_6, 362);
    lv_obj_set_height(ui_widget_1788364295835_6, 18);
    lv_obj_set_pos(ui_widget_1788364295835_6, 24, 132);
    ui_widget_1788364295835_10 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_10, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_10, LV_SYMBOL_DRIVE);
    lv_obj_set_style_text_color(ui_widget_1788364295835_10, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_10, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_10, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_10, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_10, 30);
    lv_obj_set_height(ui_widget_1788364295835_10, 20);
    lv_obj_set_pos(ui_widget_1788364295835_10, 16, 212);
    ui_widget_1788364295835_17 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_17, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_17, LV_SYMBOL_SETTINGS);
    lv_obj_set_style_text_color(ui_widget_1788364295835_17, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_17, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_17, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_17, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_17, 30);
    lv_obj_set_height(ui_widget_1788364295835_17, 20);
    lv_obj_set_pos(ui_widget_1788364295835_17, 16, 264);
    ui_widget_1788364295835_24 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_24, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_24, "");
    lv_obj_set_style_text_color(ui_widget_1788364295835_24, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_24, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_24, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_24, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_24, 30);
    lv_obj_set_height(ui_widget_1788364295835_24, 20);
    lv_obj_set_pos(ui_widget_1788364295835_24, 16, 316);
    ui_widget_1788364295835_31 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_31, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_31, LV_SYMBOL_DRIVE);
    lv_obj_set_style_text_color(ui_widget_1788364295835_31, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_31, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_31, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_31, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_31, 30);
    lv_obj_set_height(ui_widget_1788364295835_31, 20);
    lv_obj_set_pos(ui_widget_1788364295835_31, 16, 368);
    ui_widget_1788364295835_38 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_38, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_38, LV_SYMBOL_USB);
    lv_obj_set_style_text_color(ui_widget_1788364295835_38, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_38, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_38, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_38, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_38, 30);
    lv_obj_set_height(ui_widget_1788364295835_38, 20);
    lv_obj_set_pos(ui_widget_1788364295835_38, 16, 420);
    ui_widget_1788364295835_7 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_7, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_7, "WF OS 1.0");
    lv_obj_set_style_text_color(ui_widget_1788364295835_7, lv_color_hex(0x90CAF9), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_7, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_7, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_7, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_7, 82);
    lv_obj_set_height(ui_widget_1788364295835_7, 18);
    lv_obj_set_pos(ui_widget_1788364295835_7, 164, 154);
    ui_widget_1788364295835_11 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_11, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_11, "OS Version");
    lv_obj_set_style_text_color(ui_widget_1788364295835_11, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_11, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_11, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_11, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_11, 240);
    lv_obj_set_height(ui_widget_1788364295835_11, 18);
    lv_obj_set_pos(ui_widget_1788364295835_11, 58, 206);
    ui_widget_1788364295835_18 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_18, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_18, "Firmware");
    lv_obj_set_style_text_color(ui_widget_1788364295835_18, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_18, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_18, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_18, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_18, 240);
    lv_obj_set_height(ui_widget_1788364295835_18, 18);
    lv_obj_set_pos(ui_widget_1788364295835_18, 58, 258);
    ui_widget_1788364295835_25 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_25, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_25, "Serial Number");
    lv_obj_set_style_text_color(ui_widget_1788364295835_25, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_25, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_25, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_25, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_25, 240);
    lv_obj_set_height(ui_widget_1788364295835_25, 18);
    lv_obj_set_pos(ui_widget_1788364295835_25, 58, 310);
    ui_widget_1788364295835_32 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_32, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_32, "Storage");
    lv_obj_set_style_text_color(ui_widget_1788364295835_32, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_32, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_32, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_32, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_32, 240);
    lv_obj_set_height(ui_widget_1788364295835_32, 18);
    lv_obj_set_pos(ui_widget_1788364295835_32, 58, 362);
    ui_widget_1788364295835_39 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_39, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_39, "MAC Address");
    lv_obj_set_style_text_color(ui_widget_1788364295835_39, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_39, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_39, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_39, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_39, 240);
    lv_obj_set_height(ui_widget_1788364295835_39, 18);
    lv_obj_set_pos(ui_widget_1788364295835_39, 58, 414);
    ui_widget_1788364295835_12 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_12, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_12, "WatchForge OS 1.0.0 (stable)");
    lv_obj_set_style_text_color(ui_widget_1788364295835_12, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_12, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_12, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_12, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_12, 240);
    lv_obj_set_height(ui_widget_1788364295835_12, 14);
    lv_obj_set_pos(ui_widget_1788364295835_12, 58, 224);
    ui_widget_1788364295835_19 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_19, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_19, "LVGL v8.3.11 - ESP-IDF 5.2");
    lv_obj_set_style_text_color(ui_widget_1788364295835_19, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_19, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_19, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_19, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_19, 240);
    lv_obj_set_height(ui_widget_1788364295835_19, 14);
    lv_obj_set_pos(ui_widget_1788364295835_19, 58, 276);
    ui_widget_1788364295835_26 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_26, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_26, "WF-S3-2026-001A");
    lv_obj_set_style_text_color(ui_widget_1788364295835_26, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_26, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_26, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_26, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_26, 240);
    lv_obj_set_height(ui_widget_1788364295835_26, 14);
    lv_obj_set_pos(ui_widget_1788364295835_26, 58, 328);
    ui_widget_1788364295835_33 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_33, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_33, "4 MB Flash - 8 MB PSRAM");
    lv_obj_set_style_text_color(ui_widget_1788364295835_33, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_33, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_33, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_33, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_33, 240);
    lv_obj_set_height(ui_widget_1788364295835_33, 14);
    lv_obj_set_pos(ui_widget_1788364295835_33, 58, 380);
    ui_widget_1788364295835_40 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364295835_40, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364295835_40, "AA:BB:CC:DD:EE:FF");
    lv_obj_set_style_text_color(ui_widget_1788364295835_40, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364295835_40, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364295835_40, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364295835_40, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364295835_40, 240);
    lv_obj_set_height(ui_widget_1788364295835_40, 14);
    lv_obj_set_pos(ui_widget_1788364295835_40, 58, 432);
    // Status Bar Mask Shield (prevents scrolling bleed-through & eliminates overdraw)
    lv_obj_t *ui_screen_1788364292989_status_bar_shield = lv_obj_create(ui_screen_1788364292989);
    lv_obj_set_pos(ui_screen_1788364292989_status_bar_shield, 0, 0);
    lv_obj_set_size(ui_screen_1788364292989_status_bar_shield, LV_PCT(100), 28);
    lv_obj_clear_flag(ui_screen_1788364292989_status_bar_shield, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_screen_1788364292989_status_bar_shield, LV_OBJ_FLAG_FLOATING);
    lv_obj_set_style_bg_color(ui_screen_1788364292989_status_bar_shield, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788364292989_status_bar_shield, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364292989_status_bar_shield, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788364292989_status_bar_shield, 0, LV_PART_MAIN);

    // Fixed Top-Layer Status Bar & Persistent Overlays
    parent = ui_screen_1788364292989;
    ui_widget_1788446265684 = lv_obj_create(parent);
    lv_obj_add_flag(ui_widget_1788446265684, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_widget_1788446265684, LV_OBJ_FLAG_FLOATING);
    lv_obj_clear_flag(ui_widget_1788446265684, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788446265684, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_ext_click_area(ui_widget_1788446265684, 15);
    lv_obj_set_style_bg_color(ui_widget_1788446265684, lv_color_hex(0xCBD5E1), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788446265684, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788446265684, 3, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788446265684, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788446265684, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_widget_1788446265684, ui_event_widget_1788446265684_navbar, LV_EVENT_ALL, NULL);
    lv_obj_set_width(ui_widget_1788446265684, 140);
    lv_obj_set_height(ui_widget_1788446265684, 6);
    lv_obj_align(ui_widget_1788446265684, LV_ALIGN_BOTTOM_MID, 0, -8);
    lv_obj_move_foreground(ui_widget_1788446265684);
    ui_screen_1788364292989_sbsplit_1784791335829_clock = lv_label_create(parent);
    lv_label_set_text(ui_screen_1788364292989_sbsplit_1784791335829_clock, "10:09");
    lv_obj_set_style_text_color(ui_screen_1788364292989_sbsplit_1784791335829_clock, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_screen_1788364292989_sbsplit_1784791335829_clock, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364292989_sbsplit_1784791335829_clock, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788364292989_sbsplit_1784791335829_clock, &ui_font_montserrat_11, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788364292989_sbsplit_1784791335829_clock, 50);
    lv_obj_set_height(ui_screen_1788364292989_sbsplit_1784791335829_clock, 24);
    lv_obj_set_pos(ui_screen_1788364292989_sbsplit_1784791335829_clock, 80, 4);
    // -- Status Wi-Fi Indicator --
    ui_screen_1788364292989_sbsplit_1784791335829_wifi = lv_label_create(parent);
    lv_obj_clear_flag(ui_screen_1788364292989_sbsplit_1784791335829_wifi, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_label_set_text(ui_screen_1788364292989_sbsplit_1784791335829_wifi, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_screen_1788364292989_sbsplit_1784791335829_wifi, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364292989_sbsplit_1784791335829_wifi, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788364292989_sbsplit_1784791335829_wifi, 34);
    lv_obj_set_height(ui_screen_1788364292989_sbsplit_1784791335829_wifi, 44);
    lv_obj_set_pos(ui_screen_1788364292989_sbsplit_1784791335829_wifi, 242, -6);
    // -- Status Battery Pill Badge --
    ui_screen_1788364292989_sbsplit_1784791335829_battery = lv_obj_create(parent);
    lv_obj_clear_flag(ui_screen_1788364292989_sbsplit_1784791335829_battery, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_opa(ui_screen_1788364292989_sbsplit_1784791335829_battery, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364292989_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364292989_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);

    // 1. Percentage Text Label
    ui_screen_1788364292989_sbsplit_1784791335829_battery_lbl = lv_label_create(ui_screen_1788364292989_sbsplit_1784791335829_battery);
    lv_label_set_text(ui_screen_1788364292989_sbsplit_1784791335829_battery_lbl, "80%");
    lv_obj_set_style_text_color(ui_screen_1788364292989_sbsplit_1784791335829_battery_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788364292989_sbsplit_1784791335829_battery_lbl, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_align(ui_screen_1788364292989_sbsplit_1784791335829_battery_lbl, LV_ALIGN_LEFT_MID);

    // 2. Battery Pill Outer Frame
    lv_obj_t *ui_screen_1788364292989_sbsplit_1784791335829_battery_pill = lv_obj_create(ui_screen_1788364292989_sbsplit_1784791335829_battery);
    lv_obj_clear_flag(ui_screen_1788364292989_sbsplit_1784791335829_battery_pill, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(ui_screen_1788364292989_sbsplit_1784791335829_battery_pill, 24, 13);
    lv_obj_set_align(ui_screen_1788364292989_sbsplit_1784791335829_battery_pill, LV_ALIGN_RIGHT_MID);
    lv_obj_set_style_bg_opa(ui_screen_1788364292989_sbsplit_1784791335829_battery_pill, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_screen_1788364292989_sbsplit_1784791335829_battery_pill, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364292989_sbsplit_1784791335829_battery_pill, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788364292989_sbsplit_1784791335829_battery_pill, 3, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364292989_sbsplit_1784791335829_battery_pill, 2, LV_PART_MAIN);

    // 3. Battery Inner Fill Level (Bar)
    ui_screen_1788364292989_sbsplit_1784791335829_battery_bar = lv_bar_create(ui_screen_1788364292989_sbsplit_1784791335829_battery_pill);
    lv_obj_set_size(ui_screen_1788364292989_sbsplit_1784791335829_battery_bar, LV_PCT(100), LV_PCT(100));
    lv_bar_set_range(ui_screen_1788364292989_sbsplit_1784791335829_battery_bar, 0, 100);
    lv_bar_set_value(ui_screen_1788364292989_sbsplit_1784791335829_battery_bar, 80, LV_ANIM_OFF);
    lv_obj_set_style_bg_opa(ui_screen_1788364292989_sbsplit_1784791335829_battery_bar, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364292989_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364292989_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364292989_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_pad_all(ui_screen_1788364292989_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_screen_1788364292989_sbsplit_1784791335829_battery_bar, lv_color_hex(0x10B981), LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_screen_1788364292989_sbsplit_1784791335829_battery_bar, 1, LV_PART_INDICATOR);
    lv_obj_set_width(ui_screen_1788364292989_sbsplit_1784791335829_battery, 50);
    lv_obj_set_height(ui_screen_1788364292989_sbsplit_1784791335829_battery, 24);
    lv_obj_set_pos(ui_screen_1788364292989_sbsplit_1784791335829_battery, 268, 4);
}

lv_obj_t *ui_screen_1788364299082 = NULL;
lv_obj_t *ui_widget_1788364302270_1;
lv_obj_t *ui_widget_1788364302270_4;
lv_obj_t *ui_widget_1788364302270_7;
lv_obj_t *ui_widget_1788364302270_14;
lv_obj_t *ui_widget_1788364302270_18;
lv_obj_t *ui_widget_1788364302270_19;
lv_obj_t *ui_widget_1788364302270_26;
lv_obj_t *ui_widget_1788364302270_33;
lv_obj_t *ui_widget_1788364302270_2;
lv_obj_t *ui_widget_1788364302270_5;
lv_obj_t *ui_widget_1788364302270_8;
lv_obj_t *ui_widget_1788364302270_9;
lv_obj_t *ui_widget_1788364302270_10;
lv_obj_t *ui_widget_1788364302270_11;
lv_obj_t *ui_widget_1788364302270_12;
lv_obj_t *ui_widget_1788364302270_13;
lv_obj_t *ui_widget_1788364302270_15;
lv_obj_t *ui_widget_1788364302270_20;
lv_obj_t *ui_widget_1788364302270_27;
lv_obj_t *ui_widget_1788364302270_34;
lv_obj_t *ui_widget_1788364302270_3;
lv_obj_t *ui_widget_1788364302270_6;
lv_obj_t *ui_widget_1788364302270_16;
lv_obj_t *ui_widget_1788364302270_21;
lv_obj_t *ui_widget_1788364302270_28;
lv_obj_t *ui_widget_1788364302270_35;
lv_obj_t *ui_widget_1788364302270_17;
lv_obj_t *ui_widget_1788364302270_22;
lv_obj_t *ui_widget_1788364302270_29;
lv_obj_t *ui_widget_1788364302270_36;
lv_obj_t *ui_widget_1788364302270_23;
lv_obj_t *ui_widget_1788364302270_30;
lv_obj_t *ui_widget_1788364302270_37;
lv_obj_t *ui_widget_1788364302270_24;
lv_obj_t *ui_widget_1788364302270_31;
lv_obj_t *ui_widget_1788364302270_38;
lv_obj_t *ui_widget_1788364302270_25;
lv_obj_t *ui_widget_1788364302270_32;
lv_obj_t *ui_widget_1788364302270_39;
lv_obj_t *ui_widget_1788446272188;
lv_obj_t *ui_screen_1788364299082_sbsplit_1784791335829_clock;
lv_obj_t *ui_screen_1788364299082_sbsplit_1784791335829_wifi;
lv_obj_t *ui_screen_1788364299082_sbsplit_1784791335829_battery;
lv_obj_t *ui_screen_1788364299082_sbsplit_1784791335829_battery_bar;
lv_obj_t *ui_screen_1788364299082_sbsplit_1784791335829_battery_lbl;

void ui_screen_1788364299082_screen_init(void) {
    ui_screen_1788364299082 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_screen_1788364299082, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_screen_1788364299082, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788364299082, 255, LV_PART_MAIN);

    lv_obj_add_event_cb(ui_screen_1788364299082, ui_event_screen_1788364299082_screen, LV_EVENT_ALL, NULL);

    lv_obj_t *parent = ui_screen_1788364299082;

    // Inner scroll container for body content (strictly clipped below status bar)
    lv_obj_t *ui_screen_1788364299082_scroll_cont = lv_obj_create(ui_screen_1788364299082);
    lv_obj_set_pos(ui_screen_1788364299082_scroll_cont, 0, 28);
    lv_obj_set_size(ui_screen_1788364299082_scroll_cont, LV_PCT(100), LV_PCT(100));
    lv_obj_add_flag(ui_screen_1788364299082_scroll_cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(ui_screen_1788364299082_scroll_cont, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_scroll_dir(ui_screen_1788364299082_scroll_cont, LV_DIR_VER);
    lv_obj_add_flag(ui_screen_1788364299082_scroll_cont, LV_OBJ_FLAG_SCROLL_ELASTIC);
    lv_obj_set_scroll_snap_y(ui_screen_1788364299082_scroll_cont, LV_SCROLL_SNAP_NONE);
    lv_obj_set_style_bg_opa(ui_screen_1788364299082_scroll_cont, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364299082_scroll_cont, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364299082_scroll_cont, 0, LV_PART_MAIN);
    parent = ui_screen_1788364299082_scroll_cont;
    ui_widget_1788364302270_4 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_4, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_4, "COLOR MODE");
    lv_obj_set_style_text_color(ui_widget_1788364302270_4, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_4, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_4, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_4, 300);
    lv_obj_set_height(ui_widget_1788364302270_4, 18);
    lv_obj_set_pos(ui_widget_1788364302270_4, 16, 90);
    ui_widget_1788364302270_7 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_7, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_7, "ACCENT COLOR");
    lv_obj_set_style_text_color(ui_widget_1788364302270_7, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_7, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_7, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_7, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_7, 300);
    lv_obj_set_height(ui_widget_1788364302270_7, 18);
    lv_obj_set_pos(ui_widget_1788364302270_7, 16, 194);
    ui_widget_1788364302270_14 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_14, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_14, "FONT SIZE");
    lv_obj_set_style_text_color(ui_widget_1788364302270_14, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_14, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_14, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_14, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_14, 300);
    lv_obj_set_height(ui_widget_1788364302270_14, 18);
    lv_obj_set_pos(ui_widget_1788364302270_14, 16, 288);
    ui_widget_1788364302270_18 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_18, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_18, "DISPLAY SETTINGS");
    lv_obj_set_style_text_color(ui_widget_1788364302270_18, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_18, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_18, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_18, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_18, 300);
    lv_obj_set_height(ui_widget_1788364302270_18, 18);
    lv_obj_set_pos(ui_widget_1788364302270_18, 16, 376);
    ui_widget_1788364302270_2 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364302270_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364302270_2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_2, lv_color_hex(0x141016), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364302270_2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364302270_2, 18, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364302270_2_label = lv_label_create(ui_widget_1788364302270_2);
    lv_obj_add_flag(ui_widget_1788364302270_2_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364302270_2_label, "<-");
    lv_obj_set_style_text_color(ui_widget_1788364302270_2_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364302270_2_label);
    lv_obj_set_width(ui_widget_1788364302270_2, 36);
    lv_obj_set_height(ui_widget_1788364302270_2, 36);
    lv_obj_set_pos(ui_widget_1788364302270_2, 40, 30);
    lv_obj_add_flag(ui_widget_1788364302270_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364302270_2, ui_event_widget_1788364302270_2, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364302270_5 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364302270_5, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364302270_5, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_5, lv_color_hex(0x3B82F6), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364302270_5, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_5, lv_color_hex(0x1565C0), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(ui_widget_1788364302270_5, lv_color_hex(0x1976D2), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(ui_widget_1788364302270_5, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364302270_5, 14, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364302270_5_label = lv_label_create(ui_widget_1788364302270_5);
    lv_obj_add_flag(ui_widget_1788364302270_5_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364302270_5_label, "  Dark Mode");
    lv_obj_set_style_text_color(ui_widget_1788364302270_5_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364302270_5_label);
    lv_obj_set_width(ui_widget_1788364302270_5, 184);
    lv_obj_set_height(ui_widget_1788364302270_5, 64);
    lv_obj_set_pos(ui_widget_1788364302270_5, 16, 114);
    ui_widget_1788364302270_15 = lv_slider_create(parent);
    lv_slider_set_range(ui_widget_1788364302270_15, 0, 100);
    lv_slider_set_value(ui_widget_1788364302270_15, 60, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_15, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_15, lv_color_hex(0x2196F3), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_15, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364302270_15, 378);
    lv_obj_set_height(ui_widget_1788364302270_15, 24);
    lv_obj_set_pos(ui_widget_1788364302270_15, 16, 314);
    ui_widget_1788364302270_3 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_3, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_3, "Theme & Display");
    lv_obj_set_style_text_color(ui_widget_1788364302270_3, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_3, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_3, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_3, 300);
    lv_obj_set_height(ui_widget_1788364302270_3, 26);
    lv_obj_set_pos(ui_widget_1788364302270_3, 90, 34);
    ui_widget_1788364302270_6 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364302270_6, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364302270_6, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_6, lv_color_hex(0x121014), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364302270_6, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364302270_6, 14, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788364302270_6, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788364302270_6, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364302270_6_label = lv_label_create(ui_widget_1788364302270_6);
    lv_obj_add_flag(ui_widget_1788364302270_6_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364302270_6_label, "  Light Mode");
    lv_obj_set_style_text_color(ui_widget_1788364302270_6_label, lv_color_hex(0xB0B8C8), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364302270_6_label);
    lv_obj_set_width(ui_widget_1788364302270_6, 184);
    lv_obj_set_height(ui_widget_1788364302270_6, 64);
    lv_obj_set_pos(ui_widget_1788364302270_6, 208, 114);
    ui_widget_1788364302270_16 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_16, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_16, "Small");
    lv_obj_set_style_text_color(ui_widget_1788364302270_16, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_16, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_16, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_16, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_16, 60);
    lv_obj_set_height(ui_widget_1788364302270_16, 16);
    lv_obj_set_pos(ui_widget_1788364302270_16, 16, 342);
    ui_widget_1788364302270_21 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_21, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_21, LV_SYMBOL_IMAGE);
    lv_obj_set_style_text_color(ui_widget_1788364302270_21, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_21, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_21, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_21, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_21, 30);
    lv_obj_set_height(ui_widget_1788364302270_21, 20);
    lv_obj_set_pos(ui_widget_1788364302270_21, 16, 414);
    ui_widget_1788364302270_28 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_28, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_28, "");
    lv_obj_set_style_text_color(ui_widget_1788364302270_28, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_28, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_28, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_28, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_28, 30);
    lv_obj_set_height(ui_widget_1788364302270_28, 20);
    lv_obj_set_pos(ui_widget_1788364302270_28, 16, 466);
    ui_widget_1788364302270_35 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_35, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_35, "");
    lv_obj_set_style_text_color(ui_widget_1788364302270_35, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_35, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_35, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_35, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_35, 30);
    lv_obj_set_height(ui_widget_1788364302270_35, 20);
    lv_obj_set_pos(ui_widget_1788364302270_35, 16, 518);
    ui_widget_1788364302270_17 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_17, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_17, "Large");
    lv_obj_set_style_text_color(ui_widget_1788364302270_17, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_17, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_17, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_17, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_17, 54);
    lv_obj_set_height(ui_widget_1788364302270_17, 16);
    lv_obj_set_pos(ui_widget_1788364302270_17, 340, 342);
    ui_widget_1788364302270_22 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_22, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_22, "Always-On Display");
    lv_obj_set_style_text_color(ui_widget_1788364302270_22, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_22, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_22, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_22, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_22, 240);
    lv_obj_set_height(ui_widget_1788364302270_22, 18);
    lv_obj_set_pos(ui_widget_1788364302270_22, 58, 408);
    ui_widget_1788364302270_29 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_29, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_29, "Transition Effects");
    lv_obj_set_style_text_color(ui_widget_1788364302270_29, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_29, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_29, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_29, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_29, 240);
    lv_obj_set_height(ui_widget_1788364302270_29, 18);
    lv_obj_set_pos(ui_widget_1788364302270_29, 58, 460);
    ui_widget_1788364302270_36 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_36, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_36, "Haptic Feedback");
    lv_obj_set_style_text_color(ui_widget_1788364302270_36, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_36, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_36, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_36, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_36, 240);
    lv_obj_set_height(ui_widget_1788364302270_36, 18);
    lv_obj_set_pos(ui_widget_1788364302270_36, 58, 512);
    ui_widget_1788364302270_23 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_23, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_23, "Show clock when screen is dimmed");
    lv_obj_set_style_text_color(ui_widget_1788364302270_23, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_23, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_23, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_23, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_23, 240);
    lv_obj_set_height(ui_widget_1788364302270_23, 14);
    lv_obj_set_pos(ui_widget_1788364302270_23, 58, 426);
    ui_widget_1788364302270_30 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_30, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_30, "Smooth screen animations");
    lv_obj_set_style_text_color(ui_widget_1788364302270_30, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_30, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_30, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_30, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_30, 240);
    lv_obj_set_height(ui_widget_1788364302270_30, 14);
    lv_obj_set_pos(ui_widget_1788364302270_30, 58, 478);
    ui_widget_1788364302270_37 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364302270_37, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364302270_37, "Vibrate on UI interactions");
    lv_obj_set_style_text_color(ui_widget_1788364302270_37, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364302270_37, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364302270_37, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364302270_37, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364302270_37, 240);
    lv_obj_set_height(ui_widget_1788364302270_37, 14);
    lv_obj_set_pos(ui_widget_1788364302270_37, 58, 530);
    ui_widget_1788364302270_24 = lv_switch_create(parent);
    lv_obj_add_state(ui_widget_1788364302270_24, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_24, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_24, lv_color_hex(0x2196F3), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_24, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364302270_24, 44);
    lv_obj_set_height(ui_widget_1788364302270_24, 24);
    lv_obj_set_pos(ui_widget_1788364302270_24, 346, 412);
    ui_widget_1788364302270_31 = lv_switch_create(parent);
    lv_obj_add_state(ui_widget_1788364302270_31, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_31, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_31, lv_color_hex(0x2196F3), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_31, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364302270_31, 44);
    lv_obj_set_height(ui_widget_1788364302270_31, 24);
    lv_obj_set_pos(ui_widget_1788364302270_31, 346, 462);
    lv_obj_add_flag(ui_widget_1788364302270_31, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364302270_31, ui_event_state_widget_1788364302270_31, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364302270_38 = lv_switch_create(parent);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_38, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_38, lv_color_hex(0xFFFFFF), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364302270_38, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364302270_38, 44);
    lv_obj_set_height(ui_widget_1788364302270_38, 24);
    lv_obj_set_pos(ui_widget_1788364302270_38, 346, 516);
    lv_obj_add_flag(ui_widget_1788364302270_38, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364302270_38, ui_event_state_widget_1788364302270_38, LV_EVENT_CLICKED, NULL);
    // Status Bar Mask Shield (prevents scrolling bleed-through & eliminates overdraw)
    lv_obj_t *ui_screen_1788364299082_status_bar_shield = lv_obj_create(ui_screen_1788364299082);
    lv_obj_set_pos(ui_screen_1788364299082_status_bar_shield, 0, 0);
    lv_obj_set_size(ui_screen_1788364299082_status_bar_shield, LV_PCT(100), 28);
    lv_obj_clear_flag(ui_screen_1788364299082_status_bar_shield, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_screen_1788364299082_status_bar_shield, LV_OBJ_FLAG_FLOATING);
    lv_obj_set_style_bg_color(ui_screen_1788364299082_status_bar_shield, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788364299082_status_bar_shield, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364299082_status_bar_shield, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788364299082_status_bar_shield, 0, LV_PART_MAIN);

    // Fixed Top-Layer Status Bar & Persistent Overlays
    parent = ui_screen_1788364299082;
    ui_widget_1788446272188 = lv_obj_create(parent);
    lv_obj_add_flag(ui_widget_1788446272188, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_widget_1788446272188, LV_OBJ_FLAG_FLOATING);
    lv_obj_clear_flag(ui_widget_1788446272188, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788446272188, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_ext_click_area(ui_widget_1788446272188, 15);
    lv_obj_set_style_bg_color(ui_widget_1788446272188, lv_color_hex(0xCBD5E1), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788446272188, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788446272188, 3, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788446272188, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788446272188, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_widget_1788446272188, ui_event_widget_1788446272188_navbar, LV_EVENT_ALL, NULL);
    lv_obj_set_width(ui_widget_1788446272188, 140);
    lv_obj_set_height(ui_widget_1788446272188, 6);
    lv_obj_align(ui_widget_1788446272188, LV_ALIGN_BOTTOM_MID, 0, -8);
    lv_obj_move_foreground(ui_widget_1788446272188);
    ui_screen_1788364299082_sbsplit_1784791335829_clock = lv_label_create(parent);
    lv_label_set_text(ui_screen_1788364299082_sbsplit_1784791335829_clock, "10:09");
    lv_obj_set_style_text_color(ui_screen_1788364299082_sbsplit_1784791335829_clock, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_screen_1788364299082_sbsplit_1784791335829_clock, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364299082_sbsplit_1784791335829_clock, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788364299082_sbsplit_1784791335829_clock, &ui_font_montserrat_11, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788364299082_sbsplit_1784791335829_clock, 50);
    lv_obj_set_height(ui_screen_1788364299082_sbsplit_1784791335829_clock, 24);
    lv_obj_set_pos(ui_screen_1788364299082_sbsplit_1784791335829_clock, 80, 4);
    // -- Status Wi-Fi Indicator --
    ui_screen_1788364299082_sbsplit_1784791335829_wifi = lv_label_create(parent);
    lv_obj_clear_flag(ui_screen_1788364299082_sbsplit_1784791335829_wifi, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_label_set_text(ui_screen_1788364299082_sbsplit_1784791335829_wifi, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_screen_1788364299082_sbsplit_1784791335829_wifi, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364299082_sbsplit_1784791335829_wifi, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788364299082_sbsplit_1784791335829_wifi, 34);
    lv_obj_set_height(ui_screen_1788364299082_sbsplit_1784791335829_wifi, 44);
    lv_obj_set_pos(ui_screen_1788364299082_sbsplit_1784791335829_wifi, 242, -6);
    // -- Status Battery Pill Badge --
    ui_screen_1788364299082_sbsplit_1784791335829_battery = lv_obj_create(parent);
    lv_obj_clear_flag(ui_screen_1788364299082_sbsplit_1784791335829_battery, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_opa(ui_screen_1788364299082_sbsplit_1784791335829_battery, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364299082_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364299082_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);

    // 1. Percentage Text Label
    ui_screen_1788364299082_sbsplit_1784791335829_battery_lbl = lv_label_create(ui_screen_1788364299082_sbsplit_1784791335829_battery);
    lv_label_set_text(ui_screen_1788364299082_sbsplit_1784791335829_battery_lbl, "80%");
    lv_obj_set_style_text_color(ui_screen_1788364299082_sbsplit_1784791335829_battery_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788364299082_sbsplit_1784791335829_battery_lbl, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_align(ui_screen_1788364299082_sbsplit_1784791335829_battery_lbl, LV_ALIGN_LEFT_MID);

    // 2. Battery Pill Outer Frame
    lv_obj_t *ui_screen_1788364299082_sbsplit_1784791335829_battery_pill = lv_obj_create(ui_screen_1788364299082_sbsplit_1784791335829_battery);
    lv_obj_clear_flag(ui_screen_1788364299082_sbsplit_1784791335829_battery_pill, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(ui_screen_1788364299082_sbsplit_1784791335829_battery_pill, 24, 13);
    lv_obj_set_align(ui_screen_1788364299082_sbsplit_1784791335829_battery_pill, LV_ALIGN_RIGHT_MID);
    lv_obj_set_style_bg_opa(ui_screen_1788364299082_sbsplit_1784791335829_battery_pill, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_screen_1788364299082_sbsplit_1784791335829_battery_pill, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364299082_sbsplit_1784791335829_battery_pill, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788364299082_sbsplit_1784791335829_battery_pill, 3, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364299082_sbsplit_1784791335829_battery_pill, 2, LV_PART_MAIN);

    // 3. Battery Inner Fill Level (Bar)
    ui_screen_1788364299082_sbsplit_1784791335829_battery_bar = lv_bar_create(ui_screen_1788364299082_sbsplit_1784791335829_battery_pill);
    lv_obj_set_size(ui_screen_1788364299082_sbsplit_1784791335829_battery_bar, LV_PCT(100), LV_PCT(100));
    lv_bar_set_range(ui_screen_1788364299082_sbsplit_1784791335829_battery_bar, 0, 100);
    lv_bar_set_value(ui_screen_1788364299082_sbsplit_1784791335829_battery_bar, 80, LV_ANIM_OFF);
    lv_obj_set_style_bg_opa(ui_screen_1788364299082_sbsplit_1784791335829_battery_bar, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364299082_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364299082_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364299082_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_pad_all(ui_screen_1788364299082_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_screen_1788364299082_sbsplit_1784791335829_battery_bar, lv_color_hex(0x10B981), LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_screen_1788364299082_sbsplit_1784791335829_battery_bar, 1, LV_PART_INDICATOR);
    lv_obj_set_width(ui_screen_1788364299082_sbsplit_1784791335829_battery, 50);
    lv_obj_set_height(ui_screen_1788364299082_sbsplit_1784791335829_battery, 24);
    lv_obj_set_pos(ui_screen_1788364299082_sbsplit_1784791335829_battery, 268, 4);
}

lv_obj_t *ui_screen_1788364312243 = NULL;
lv_obj_t *ui_widget_1788364315943_1;
lv_obj_t *ui_widget_1788364315943_4;
lv_obj_t *ui_widget_1788364315943_7;
lv_obj_t *ui_widget_1788364315943_9;
lv_obj_t *ui_widget_1788364315943_11;
lv_obj_t *ui_widget_1788364315943_13;
lv_obj_t *ui_widget_1788364315943_15;
lv_obj_t *ui_widget_1788364315943_17;
lv_obj_t *ui_widget_1788364315943_19;
lv_obj_t *ui_widget_1788364315943_2;
lv_obj_t *ui_widget_1788364315943_5;
lv_obj_t *ui_widget_1788364315943_8;
lv_obj_t *ui_widget_1788364315943_10;
lv_obj_t *ui_widget_1788364315943_12;
lv_obj_t *ui_widget_1788364315943_14;
lv_obj_t *ui_widget_1788364315943_16;
lv_obj_t *ui_widget_1788364315943_18;
lv_obj_t *ui_widget_1788364315943_3;
lv_obj_t *ui_widget_1788364315943_6;
lv_obj_t *ui_screen_1788364312243_sbsplit_1784791335829_clock;
lv_obj_t *ui_screen_1788364312243_sbsplit_1784791335829_wifi;
lv_obj_t *ui_screen_1788364312243_sbsplit_1784791335829_battery;
lv_obj_t *ui_screen_1788364312243_sbsplit_1784791335829_battery_bar;
lv_obj_t *ui_screen_1788364312243_sbsplit_1784791335829_battery_lbl;

void ui_screen_1788364312243_screen_init(void) {
    ui_screen_1788364312243 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_screen_1788364312243, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_screen_1788364312243, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788364312243, 255, LV_PART_MAIN);

    lv_obj_add_event_cb(ui_screen_1788364312243, ui_event_screen_1788364312243_screen, LV_EVENT_ALL, NULL);

    lv_obj_t *parent = ui_screen_1788364312243;

    // Inner scroll container for body content (strictly clipped below status bar)
    lv_obj_t *ui_screen_1788364312243_scroll_cont = lv_obj_create(ui_screen_1788364312243);
    lv_obj_set_pos(ui_screen_1788364312243_scroll_cont, 0, 28);
    lv_obj_set_size(ui_screen_1788364312243_scroll_cont, LV_PCT(100), LV_PCT(100));
    lv_obj_add_flag(ui_screen_1788364312243_scroll_cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(ui_screen_1788364312243_scroll_cont, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_scroll_dir(ui_screen_1788364312243_scroll_cont, LV_DIR_VER);
    lv_obj_add_flag(ui_screen_1788364312243_scroll_cont, LV_OBJ_FLAG_SCROLL_ELASTIC);
    lv_obj_set_scroll_snap_y(ui_screen_1788364312243_scroll_cont, LV_SCROLL_SNAP_NONE);
    lv_obj_set_style_bg_opa(ui_screen_1788364312243_scroll_cont, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364312243_scroll_cont, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364312243_scroll_cont, 0, LV_PART_MAIN);
    parent = ui_screen_1788364312243_scroll_cont;
    ui_widget_1788364315943_4 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364315943_4, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364315943_4, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364315943_4, lv_color_hex(0x3B82F6), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364315943_4, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364315943_4, lv_color_hex(0x1565C0), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(ui_widget_1788364315943_4, lv_color_hex(0x1976D2), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(ui_widget_1788364315943_4, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364315943_4, 16, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364315943_4_label = lv_label_create(ui_widget_1788364315943_4);
    lv_obj_add_flag(ui_widget_1788364315943_4_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364315943_4_label, "Static");
    lv_obj_set_style_text_color(ui_widget_1788364315943_4_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364315943_4_label);
    lv_obj_set_width(ui_widget_1788364315943_4, 112);
    lv_obj_set_height(ui_widget_1788364315943_4, 32);
    lv_obj_set_pos(ui_widget_1788364315943_4, 16, 88);
    ui_widget_1788364315943_19 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364315943_19, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364315943_19, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364315943_19, lv_color_hex(0x3B82F6), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364315943_19, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364315943_19, lv_color_hex(0x1565C0), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(ui_widget_1788364315943_19, lv_color_hex(0x1976D2), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(ui_widget_1788364315943_19, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364315943_19, 14, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364315943_19_label = lv_label_create(ui_widget_1788364315943_19);
    lv_obj_add_flag(ui_widget_1788364315943_19_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364315943_19_label, LV_SYMBOL_OK "  Apply Wallpaper");
    lv_obj_set_style_text_color(ui_widget_1788364315943_19_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364315943_19_label);
    lv_obj_set_width(ui_widget_1788364315943_19, 378);
    lv_obj_set_height(ui_widget_1788364315943_19, 48);
    lv_obj_set_pos(ui_widget_1788364315943_19, 16, 534);
    ui_widget_1788364315943_2 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364315943_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364315943_2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364315943_2, lv_color_hex(0x141016), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364315943_2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364315943_2, 18, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364315943_2_label = lv_label_create(ui_widget_1788364315943_2);
    lv_obj_add_flag(ui_widget_1788364315943_2_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364315943_2_label, "<-");
    lv_obj_set_style_text_color(ui_widget_1788364315943_2_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364315943_2_label);
    lv_obj_set_width(ui_widget_1788364315943_2, 36);
    lv_obj_set_height(ui_widget_1788364315943_2, 36);
    lv_obj_set_pos(ui_widget_1788364315943_2, 48, 30);
    lv_obj_add_flag(ui_widget_1788364315943_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364315943_2, ui_event_widget_1788364315943_2, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364315943_5 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364315943_5, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364315943_5, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364315943_5, lv_color_hex(0x0f0811), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364315943_5, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364315943_5, 16, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788364315943_5, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788364315943_5, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364315943_5_label = lv_label_create(ui_widget_1788364315943_5);
    lv_obj_add_flag(ui_widget_1788364315943_5_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364315943_5_label, "Dynamic");
    lv_obj_set_style_text_color(ui_widget_1788364315943_5_label, lv_color_hex(0xB0B8C8), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364315943_5_label);
    lv_obj_set_width(ui_widget_1788364315943_5, 112);
    lv_obj_set_height(ui_widget_1788364315943_5, 32);
    lv_obj_set_pos(ui_widget_1788364315943_5, 136, 88);
    ui_widget_1788364315943_8 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364315943_8, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364315943_8, "Space Dark");
    lv_obj_set_style_text_color(ui_widget_1788364315943_8, lv_color_hex(0x90CAF9), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364315943_8, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364315943_8, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364315943_8, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364315943_8, 118);
    lv_obj_set_height(ui_widget_1788364315943_8, 16);
    lv_obj_set_pos(ui_widget_1788364315943_8, 16, 304);
    ui_widget_1788364315943_10 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364315943_10, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364315943_10, "Pure Black");
    lv_obj_set_style_text_color(ui_widget_1788364315943_10, lv_color_hex(0xB0B8C8), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364315943_10, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364315943_10, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364315943_10, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364315943_10, 118);
    lv_obj_set_height(ui_widget_1788364315943_10, 16);
    lv_obj_set_pos(ui_widget_1788364315943_10, 146, 304);
    ui_widget_1788364315943_12 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364315943_12, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364315943_12, "Deep Purple");
    lv_obj_set_style_text_color(ui_widget_1788364315943_12, lv_color_hex(0xB0B8C8), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364315943_12, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364315943_12, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364315943_12, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364315943_12, 118);
    lv_obj_set_height(ui_widget_1788364315943_12, 16);
    lv_obj_set_pos(ui_widget_1788364315943_12, 276, 304);
    ui_widget_1788364315943_14 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364315943_14, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364315943_14, "Ocean Deep");
    lv_obj_set_style_text_color(ui_widget_1788364315943_14, lv_color_hex(0xB0B8C8), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364315943_14, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364315943_14, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364315943_14, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364315943_14, 118);
    lv_obj_set_height(ui_widget_1788364315943_14, 16);
    lv_obj_set_pos(ui_widget_1788364315943_14, 16, 504);
    ui_widget_1788364315943_16 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364315943_16, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364315943_16, "Sunset");
    lv_obj_set_style_text_color(ui_widget_1788364315943_16, lv_color_hex(0xB0B8C8), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364315943_16, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364315943_16, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364315943_16, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364315943_16, 118);
    lv_obj_set_height(ui_widget_1788364315943_16, 16);
    lv_obj_set_pos(ui_widget_1788364315943_16, 146, 504);
    ui_widget_1788364315943_18 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364315943_18, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364315943_18, "Teal Abyss");
    lv_obj_set_style_text_color(ui_widget_1788364315943_18, lv_color_hex(0xB0B8C8), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364315943_18, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364315943_18, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364315943_18, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364315943_18, 118);
    lv_obj_set_height(ui_widget_1788364315943_18, 16);
    lv_obj_set_pos(ui_widget_1788364315943_18, 276, 504);
    ui_widget_1788364315943_3 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364315943_3, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364315943_3, "Wallpaper");
    lv_obj_set_style_text_color(ui_widget_1788364315943_3, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364315943_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364315943_3, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364315943_3, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364315943_3, 300);
    lv_obj_set_height(ui_widget_1788364315943_3, 26);
    lv_obj_set_pos(ui_widget_1788364315943_3, 100, 36);
    ui_widget_1788364315943_6 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364315943_6, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364315943_6, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364315943_6, lv_color_hex(0x0f0811), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364315943_6, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364315943_6, 16, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788364315943_6, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788364315943_6, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364315943_6_label = lv_label_create(ui_widget_1788364315943_6);
    lv_obj_add_flag(ui_widget_1788364315943_6_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364315943_6_label, "Clock Faces");
    lv_obj_set_style_text_color(ui_widget_1788364315943_6_label, lv_color_hex(0xB0B8C8), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364315943_6_label);
    lv_obj_set_width(ui_widget_1788364315943_6, 138);
    lv_obj_set_height(ui_widget_1788364315943_6, 32);
    lv_obj_set_pos(ui_widget_1788364315943_6, 256, 88);
    // Status Bar Mask Shield (prevents scrolling bleed-through & eliminates overdraw)
    lv_obj_t *ui_screen_1788364312243_status_bar_shield = lv_obj_create(ui_screen_1788364312243);
    lv_obj_set_pos(ui_screen_1788364312243_status_bar_shield, 0, 0);
    lv_obj_set_size(ui_screen_1788364312243_status_bar_shield, LV_PCT(100), 28);
    lv_obj_clear_flag(ui_screen_1788364312243_status_bar_shield, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_screen_1788364312243_status_bar_shield, LV_OBJ_FLAG_FLOATING);
    lv_obj_set_style_bg_color(ui_screen_1788364312243_status_bar_shield, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788364312243_status_bar_shield, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364312243_status_bar_shield, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788364312243_status_bar_shield, 0, LV_PART_MAIN);

    // Fixed Top-Layer Status Bar & Persistent Overlays
    parent = ui_screen_1788364312243;
    ui_screen_1788364312243_sbsplit_1784791335829_clock = lv_label_create(parent);
    lv_label_set_text(ui_screen_1788364312243_sbsplit_1784791335829_clock, "10:09");
    lv_obj_set_style_text_color(ui_screen_1788364312243_sbsplit_1784791335829_clock, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_screen_1788364312243_sbsplit_1784791335829_clock, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364312243_sbsplit_1784791335829_clock, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788364312243_sbsplit_1784791335829_clock, &ui_font_montserrat_11, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788364312243_sbsplit_1784791335829_clock, 50);
    lv_obj_set_height(ui_screen_1788364312243_sbsplit_1784791335829_clock, 24);
    lv_obj_set_pos(ui_screen_1788364312243_sbsplit_1784791335829_clock, 80, 4);
    // -- Status Wi-Fi Indicator --
    ui_screen_1788364312243_sbsplit_1784791335829_wifi = lv_label_create(parent);
    lv_obj_clear_flag(ui_screen_1788364312243_sbsplit_1784791335829_wifi, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_label_set_text(ui_screen_1788364312243_sbsplit_1784791335829_wifi, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_screen_1788364312243_sbsplit_1784791335829_wifi, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364312243_sbsplit_1784791335829_wifi, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788364312243_sbsplit_1784791335829_wifi, 34);
    lv_obj_set_height(ui_screen_1788364312243_sbsplit_1784791335829_wifi, 44);
    lv_obj_set_pos(ui_screen_1788364312243_sbsplit_1784791335829_wifi, 242, -6);
    // -- Status Battery Pill Badge --
    ui_screen_1788364312243_sbsplit_1784791335829_battery = lv_obj_create(parent);
    lv_obj_clear_flag(ui_screen_1788364312243_sbsplit_1784791335829_battery, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_opa(ui_screen_1788364312243_sbsplit_1784791335829_battery, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364312243_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364312243_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);

    // 1. Percentage Text Label
    ui_screen_1788364312243_sbsplit_1784791335829_battery_lbl = lv_label_create(ui_screen_1788364312243_sbsplit_1784791335829_battery);
    lv_label_set_text(ui_screen_1788364312243_sbsplit_1784791335829_battery_lbl, "80%");
    lv_obj_set_style_text_color(ui_screen_1788364312243_sbsplit_1784791335829_battery_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788364312243_sbsplit_1784791335829_battery_lbl, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_align(ui_screen_1788364312243_sbsplit_1784791335829_battery_lbl, LV_ALIGN_LEFT_MID);

    // 2. Battery Pill Outer Frame
    lv_obj_t *ui_screen_1788364312243_sbsplit_1784791335829_battery_pill = lv_obj_create(ui_screen_1788364312243_sbsplit_1784791335829_battery);
    lv_obj_clear_flag(ui_screen_1788364312243_sbsplit_1784791335829_battery_pill, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(ui_screen_1788364312243_sbsplit_1784791335829_battery_pill, 24, 13);
    lv_obj_set_align(ui_screen_1788364312243_sbsplit_1784791335829_battery_pill, LV_ALIGN_RIGHT_MID);
    lv_obj_set_style_bg_opa(ui_screen_1788364312243_sbsplit_1784791335829_battery_pill, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_screen_1788364312243_sbsplit_1784791335829_battery_pill, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364312243_sbsplit_1784791335829_battery_pill, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788364312243_sbsplit_1784791335829_battery_pill, 3, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364312243_sbsplit_1784791335829_battery_pill, 2, LV_PART_MAIN);

    // 3. Battery Inner Fill Level (Bar)
    ui_screen_1788364312243_sbsplit_1784791335829_battery_bar = lv_bar_create(ui_screen_1788364312243_sbsplit_1784791335829_battery_pill);
    lv_obj_set_size(ui_screen_1788364312243_sbsplit_1784791335829_battery_bar, LV_PCT(100), LV_PCT(100));
    lv_bar_set_range(ui_screen_1788364312243_sbsplit_1784791335829_battery_bar, 0, 100);
    lv_bar_set_value(ui_screen_1788364312243_sbsplit_1784791335829_battery_bar, 80, LV_ANIM_OFF);
    lv_obj_set_style_bg_opa(ui_screen_1788364312243_sbsplit_1784791335829_battery_bar, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364312243_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364312243_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364312243_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_pad_all(ui_screen_1788364312243_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_screen_1788364312243_sbsplit_1784791335829_battery_bar, lv_color_hex(0x10B981), LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_screen_1788364312243_sbsplit_1784791335829_battery_bar, 1, LV_PART_INDICATOR);
    lv_obj_set_width(ui_screen_1788364312243_sbsplit_1784791335829_battery, 50);
    lv_obj_set_height(ui_screen_1788364312243_sbsplit_1784791335829_battery, 24);
    lv_obj_set_pos(ui_screen_1788364312243_sbsplit_1784791335829_battery, 268, 4);
}

lv_obj_t *ui_screen_1788364338798 = NULL;
lv_obj_t *ui_widget_1788364340834_1;
lv_obj_t *ui_widget_1788364340834_4;
lv_obj_t *ui_widget_1788364340834_8;
lv_obj_t *ui_widget_1788364340834_9;
lv_obj_t *ui_widget_1788364340834_12;
lv_obj_t *ui_widget_1788364340834_15;
lv_obj_t *ui_widget_1788364340834_18;
lv_obj_t *ui_widget_1788364340834_19;
lv_obj_t *ui_widget_1788364340834_26;
lv_obj_t *ui_widget_1788364340834_33;
lv_obj_t *ui_widget_1788364340834_40;
lv_obj_t *ui_widget_1788364340834_41;
lv_obj_t *ui_widget_1788364340834_48;
lv_obj_t *ui_widget_1788364340834_49;
lv_obj_t *ui_widget_1788364340834_56;
lv_obj_t *ui_widget_1788364340834_2;
lv_obj_t *ui_widget_1788364340834_5;
lv_obj_t *ui_widget_1788364340834_10;
lv_obj_t *ui_widget_1788364340834_13;
lv_obj_t *ui_widget_1788364340834_16;
lv_obj_t *ui_widget_1788364340834_20;
lv_obj_t *ui_widget_1788364340834_27;
lv_obj_t *ui_widget_1788364340834_34;
lv_obj_t *ui_widget_1788364340834_42;
lv_obj_t *ui_widget_1788364340834_50;
lv_obj_t *ui_widget_1788364340834_57;
lv_obj_t *ui_widget_1788364340834_3;
lv_obj_t *ui_widget_1788364340834_6;
lv_obj_t *ui_widget_1788364340834_11;
lv_obj_t *ui_widget_1788364340834_14;
lv_obj_t *ui_widget_1788364340834_17;
lv_obj_t *ui_widget_1788364340834_21;
lv_obj_t *ui_widget_1788364340834_28;
lv_obj_t *ui_widget_1788364340834_35;
lv_obj_t *ui_widget_1788364340834_43;
lv_obj_t *ui_widget_1788364340834_51;
lv_obj_t *ui_widget_1788364340834_58;
lv_obj_t *ui_widget_1788364340834_7;
lv_obj_t *ui_widget_1788364340834_22;
lv_obj_t *ui_widget_1788364340834_29;
lv_obj_t *ui_widget_1788364340834_36;
lv_obj_t *ui_widget_1788364340834_44;
lv_obj_t *ui_widget_1788364340834_52;
lv_obj_t *ui_widget_1788364340834_59;
lv_obj_t *ui_widget_1788364340834_23;
lv_obj_t *ui_widget_1788364340834_30;
lv_obj_t *ui_widget_1788364340834_37;
lv_obj_t *ui_widget_1788364340834_45;
lv_obj_t *ui_widget_1788364340834_53;
lv_obj_t *ui_widget_1788364340834_60;
lv_obj_t *ui_widget_1788364340834_24;
lv_obj_t *ui_widget_1788364340834_31;
lv_obj_t *ui_widget_1788364340834_38;
lv_obj_t *ui_widget_1788364340834_46;
lv_obj_t *ui_widget_1788364340834_54;
lv_obj_t *ui_widget_1788364340834_61;
lv_obj_t *ui_widget_1788364340834_25;
lv_obj_t *ui_widget_1788364340834_32;
lv_obj_t *ui_widget_1788364340834_39;
lv_obj_t *ui_widget_1788364340834_47;
lv_obj_t *ui_widget_1788364340834_55;
lv_obj_t *ui_widget_1788364340834_62;
lv_obj_t *ui_widget_1788446277604;
lv_obj_t *ui_screen_1788364338798_sbsplit_1784791335829_clock;
lv_obj_t *ui_screen_1788364338798_sbsplit_1784791335829_wifi;
lv_obj_t *ui_screen_1788364338798_sbsplit_1784791335829_battery;
lv_obj_t *ui_screen_1788364338798_sbsplit_1784791335829_battery_bar;
lv_obj_t *ui_screen_1788364338798_sbsplit_1784791335829_battery_lbl;

void ui_screen_1788364338798_screen_init(void) {
    ui_screen_1788364338798 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_screen_1788364338798, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_screen_1788364338798, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788364338798, 255, LV_PART_MAIN);

    lv_obj_add_event_cb(ui_screen_1788364338798, ui_event_screen_1788364338798_screen, LV_EVENT_ALL, NULL);

    lv_obj_t *parent = ui_screen_1788364338798;

    // Inner scroll container for body content (strictly clipped below status bar)
    lv_obj_t *ui_screen_1788364338798_scroll_cont = lv_obj_create(ui_screen_1788364338798);
    lv_obj_set_pos(ui_screen_1788364338798_scroll_cont, 0, 28);
    lv_obj_set_size(ui_screen_1788364338798_scroll_cont, LV_PCT(100), LV_PCT(100));
    lv_obj_add_flag(ui_screen_1788364338798_scroll_cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(ui_screen_1788364338798_scroll_cont, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_scroll_dir(ui_screen_1788364338798_scroll_cont, LV_DIR_VER);
    lv_obj_add_flag(ui_screen_1788364338798_scroll_cont, LV_OBJ_FLAG_SCROLL_ELASTIC);
    lv_obj_set_scroll_snap_y(ui_screen_1788364338798_scroll_cont, LV_SCROLL_SNAP_NONE);
    lv_obj_set_style_bg_opa(ui_screen_1788364338798_scroll_cont, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364338798_scroll_cont, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364338798_scroll_cont, 0, LV_PART_MAIN);
    parent = ui_screen_1788364338798_scroll_cont;
    ui_widget_1788364340834_4 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_4, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_4, "SOUND MODE");
    lv_obj_set_style_text_color(ui_widget_1788364340834_4, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_4, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_4, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_4, 300);
    lv_obj_set_height(ui_widget_1788364340834_4, 18);
    lv_obj_set_pos(ui_widget_1788364340834_4, 16, 90);
    ui_widget_1788364340834_8 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_8, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_8, "VOLUME");
    lv_obj_set_style_text_color(ui_widget_1788364340834_8, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_8, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_8, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_8, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_8, 300);
    lv_obj_set_height(ui_widget_1788364340834_8, 18);
    lv_obj_set_pos(ui_widget_1788364340834_8, 16, 192);
    ui_widget_1788364340834_9 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_9, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_9, LV_SYMBOL_BELL);
    lv_obj_set_style_text_color(ui_widget_1788364340834_9, lv_color_hex(0xCE93D8), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_9, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_9, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_9, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_9, 24);
    lv_obj_set_height(ui_widget_1788364340834_9, 24);
    lv_obj_set_pos(ui_widget_1788364340834_9, 16, 220);
    ui_widget_1788364340834_12 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_12, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_12, LV_SYMBOL_BELL);
    lv_obj_set_style_text_color(ui_widget_1788364340834_12, lv_color_hex(0x90CAF9), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_12, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_12, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_12, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_12, 24);
    lv_obj_set_height(ui_widget_1788364340834_12, 24);
    lv_obj_set_pos(ui_widget_1788364340834_12, 16, 258);
    ui_widget_1788364340834_15 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_15, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_15, LV_SYMBOL_BELL);
    lv_obj_set_style_text_color(ui_widget_1788364340834_15, lv_color_hex(0xFFCC80), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_15, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_15, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_15, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_15, 24);
    lv_obj_set_height(ui_widget_1788364340834_15, 24);
    lv_obj_set_pos(ui_widget_1788364340834_15, 16, 296);
    ui_widget_1788364340834_18 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_18, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_18, "VIBRATION");
    lv_obj_set_style_text_color(ui_widget_1788364340834_18, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_18, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_18, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_18, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_18, 300);
    lv_obj_set_height(ui_widget_1788364340834_18, 18);
    lv_obj_set_pos(ui_widget_1788364340834_18, 16, 336);
    ui_widget_1788364340834_40 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_40, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_40, "VIBRATION PATTERN");
    lv_obj_set_style_text_color(ui_widget_1788364340834_40, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_40, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_40, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_40, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_40, 300);
    lv_obj_set_height(ui_widget_1788364340834_40, 18);
    lv_obj_set_pos(ui_widget_1788364340834_40, 16, 530);
    ui_widget_1788364340834_48 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_48, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_48, "DO NOT DISTURB");
    lv_obj_set_style_text_color(ui_widget_1788364340834_48, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_48, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_48, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_48, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_48, 300);
    lv_obj_set_height(ui_widget_1788364340834_48, 18);
    lv_obj_set_pos(ui_widget_1788364340834_48, 16, 618);
    ui_widget_1788364340834_2 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364340834_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364340834_2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_2, lv_color_hex(0x141016), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364340834_2, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364340834_2, 18, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364340834_2_label = lv_label_create(ui_widget_1788364340834_2);
    lv_obj_add_flag(ui_widget_1788364340834_2_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364340834_2_label, "<-");
    lv_obj_set_style_text_color(ui_widget_1788364340834_2_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364340834_2_label);
    lv_obj_set_width(ui_widget_1788364340834_2, 36);
    lv_obj_set_height(ui_widget_1788364340834_2, 36);
    lv_obj_set_pos(ui_widget_1788364340834_2, 40, 28);
    lv_obj_add_flag(ui_widget_1788364340834_2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_widget_1788364340834_2, ui_event_widget_1788364340834_2, LV_EVENT_CLICKED, NULL);
    ui_widget_1788364340834_5 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364340834_5, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364340834_5, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_5, lv_color_hex(0x3B82F6), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364340834_5, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_5, lv_color_hex(0x6A1B9A), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(ui_widget_1788364340834_5, lv_color_hex(0x7B1FA2), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(ui_widget_1788364340834_5, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364340834_5, 14, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364340834_5_label = lv_label_create(ui_widget_1788364340834_5);
    lv_obj_add_flag(ui_widget_1788364340834_5_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364340834_5_label, LV_SYMBOL_BELL " Ring");
    lv_obj_set_style_text_color(ui_widget_1788364340834_5_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364340834_5_label);
    lv_obj_set_width(ui_widget_1788364340834_5, 118);
    lv_obj_set_height(ui_widget_1788364340834_5, 60);
    lv_obj_set_pos(ui_widget_1788364340834_5, 16, 114);
    ui_widget_1788364340834_10 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_10, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_10, "Ringtone");
    lv_obj_set_style_text_color(ui_widget_1788364340834_10, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_10, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_10, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_10, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_10, 80);
    lv_obj_set_height(ui_widget_1788364340834_10, 18);
    lv_obj_set_pos(ui_widget_1788364340834_10, 46, 222);
    ui_widget_1788364340834_13 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_13, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_13, "Notif.");
    lv_obj_set_style_text_color(ui_widget_1788364340834_13, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_13, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_13, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_13, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_13, 80);
    lv_obj_set_height(ui_widget_1788364340834_13, 18);
    lv_obj_set_pos(ui_widget_1788364340834_13, 46, 260);
    ui_widget_1788364340834_16 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_16, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_16, "Alarm");
    lv_obj_set_style_text_color(ui_widget_1788364340834_16, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_16, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_16, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_16, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_16, 80);
    lv_obj_set_height(ui_widget_1788364340834_16, 18);
    lv_obj_set_pos(ui_widget_1788364340834_16, 46, 298);
    ui_widget_1788364340834_3 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_3, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_3, "Sound & Vibration");
    lv_obj_set_style_text_color(ui_widget_1788364340834_3, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_3, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_3, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_3, 300);
    lv_obj_set_height(ui_widget_1788364340834_3, 26);
    lv_obj_set_pos(ui_widget_1788364340834_3, 94, 34);
    ui_widget_1788364340834_6 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364340834_6, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364340834_6, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_6, lv_color_hex(0x0f0811), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364340834_6, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364340834_6, 14, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788364340834_6, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788364340834_6, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364340834_6_label = lv_label_create(ui_widget_1788364340834_6);
    lv_obj_add_flag(ui_widget_1788364340834_6_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364340834_6_label, " Vibrate");
    lv_obj_set_style_text_color(ui_widget_1788364340834_6_label, lv_color_hex(0xB0B8C8), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364340834_6_label);
    lv_obj_set_width(ui_widget_1788364340834_6, 118);
    lv_obj_set_height(ui_widget_1788364340834_6, 60);
    lv_obj_set_pos(ui_widget_1788364340834_6, 146, 114);
    ui_widget_1788364340834_11 = lv_slider_create(parent);
    lv_slider_set_range(ui_widget_1788364340834_11, 0, 100);
    lv_slider_set_value(ui_widget_1788364340834_11, 70, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_11, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_11, lv_color_hex(0xAB47BC), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_11, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364340834_11, 264);
    lv_obj_set_height(ui_widget_1788364340834_11, 20);
    lv_obj_set_pos(ui_widget_1788364340834_11, 130, 222);
    ui_widget_1788364340834_14 = lv_slider_create(parent);
    lv_slider_set_range(ui_widget_1788364340834_14, 0, 100);
    lv_slider_set_value(ui_widget_1788364340834_14, 50, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_14, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_14, lv_color_hex(0x64B5F6), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_14, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364340834_14, 264);
    lv_obj_set_height(ui_widget_1788364340834_14, 20);
    lv_obj_set_pos(ui_widget_1788364340834_14, 130, 260);
    ui_widget_1788364340834_17 = lv_slider_create(parent);
    lv_slider_set_range(ui_widget_1788364340834_17, 0, 100);
    lv_slider_set_value(ui_widget_1788364340834_17, 90, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_17, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_17, lv_color_hex(0xFFA726), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_17, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364340834_17, 264);
    lv_obj_set_height(ui_widget_1788364340834_17, 20);
    lv_obj_set_pos(ui_widget_1788364340834_17, 130, 298);
    ui_widget_1788364340834_21 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_21, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_21, LV_SYMBOL_CALL);
    lv_obj_set_style_text_color(ui_widget_1788364340834_21, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_21, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_21, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_21, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_21, 30);
    lv_obj_set_height(ui_widget_1788364340834_21, 20);
    lv_obj_set_pos(ui_widget_1788364340834_21, 16, 374);
    ui_widget_1788364340834_28 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_28, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_28, LV_SYMBOL_BELL);
    lv_obj_set_style_text_color(ui_widget_1788364340834_28, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_28, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_28, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_28, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_28, 30);
    lv_obj_set_height(ui_widget_1788364340834_28, 20);
    lv_obj_set_pos(ui_widget_1788364340834_28, 16, 426);
    ui_widget_1788364340834_35 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_35, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_35, "");
    lv_obj_set_style_text_color(ui_widget_1788364340834_35, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_35, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_35, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_35, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_35, 30);
    lv_obj_set_height(ui_widget_1788364340834_35, 20);
    lv_obj_set_pos(ui_widget_1788364340834_35, 16, 478);
    ui_widget_1788364340834_43 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_43, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_43, "");
    lv_obj_set_style_text_color(ui_widget_1788364340834_43, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_43, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_43, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_43, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_43, 30);
    lv_obj_set_height(ui_widget_1788364340834_43, 20);
    lv_obj_set_pos(ui_widget_1788364340834_43, 16, 568);
    ui_widget_1788364340834_51 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_51, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_51, "");
    lv_obj_set_style_text_color(ui_widget_1788364340834_51, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_51, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_51, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_51, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_51, 30);
    lv_obj_set_height(ui_widget_1788364340834_51, 20);
    lv_obj_set_pos(ui_widget_1788364340834_51, 16, 656);
    ui_widget_1788364340834_58 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_58, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_58, "");
    lv_obj_set_style_text_color(ui_widget_1788364340834_58, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_58, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_58, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_58, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_58, 30);
    lv_obj_set_height(ui_widget_1788364340834_58, 20);
    lv_obj_set_pos(ui_widget_1788364340834_58, 16, 708);
    ui_widget_1788364340834_7 = lv_btn_create(parent);
    lv_obj_add_flag(ui_widget_1788364340834_7, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(ui_widget_1788364340834_7, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_7, lv_color_hex(0x0f0811), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788364340834_7, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788364340834_7, 14, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_widget_1788364340834_7, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788364340834_7, 1, LV_PART_MAIN);
    lv_obj_t *ui_widget_1788364340834_7_label = lv_label_create(ui_widget_1788364340834_7);
    lv_obj_add_flag(ui_widget_1788364340834_7_label, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_label_set_text(ui_widget_1788364340834_7_label, LV_SYMBOL_MUTE " Silent");
    lv_obj_set_style_text_color(ui_widget_1788364340834_7_label, lv_color_hex(0xB0B8C8), LV_PART_MAIN);
    lv_obj_center(ui_widget_1788364340834_7_label);
    lv_obj_set_width(ui_widget_1788364340834_7, 118);
    lv_obj_set_height(ui_widget_1788364340834_7, 60);
    lv_obj_set_pos(ui_widget_1788364340834_7, 276, 114);
    ui_widget_1788364340834_22 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_22, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_22, "Vibrate for Calls");
    lv_obj_set_style_text_color(ui_widget_1788364340834_22, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_22, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_22, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_22, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_22, 240);
    lv_obj_set_height(ui_widget_1788364340834_22, 18);
    lv_obj_set_pos(ui_widget_1788364340834_22, 58, 368);
    ui_widget_1788364340834_29 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_29, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_29, "Vibrate for Alerts");
    lv_obj_set_style_text_color(ui_widget_1788364340834_29, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_29, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_29, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_29, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_29, 240);
    lv_obj_set_height(ui_widget_1788364340834_29, 18);
    lv_obj_set_pos(ui_widget_1788364340834_29, 58, 420);
    ui_widget_1788364340834_36 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_36, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_36, "Touch Feedback");
    lv_obj_set_style_text_color(ui_widget_1788364340834_36, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_36, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_36, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_36, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_36, 240);
    lv_obj_set_height(ui_widget_1788364340834_36, 18);
    lv_obj_set_pos(ui_widget_1788364340834_36, 58, 472);
    ui_widget_1788364340834_44 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_44, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_44, "Vibration Pattern");
    lv_obj_set_style_text_color(ui_widget_1788364340834_44, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_44, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_44, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_44, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_44, 240);
    lv_obj_set_height(ui_widget_1788364340834_44, 18);
    lv_obj_set_pos(ui_widget_1788364340834_44, 58, 562);
    ui_widget_1788364340834_52 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_52, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_52, "Do Not Disturb");
    lv_obj_set_style_text_color(ui_widget_1788364340834_52, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_52, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_52, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_52, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_52, 240);
    lv_obj_set_height(ui_widget_1788364340834_52, 18);
    lv_obj_set_pos(ui_widget_1788364340834_52, 58, 650);
    ui_widget_1788364340834_59 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_59, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_59, "DND Schedule");
    lv_obj_set_style_text_color(ui_widget_1788364340834_59, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_59, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_59, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_59, &ui_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_59, 240);
    lv_obj_set_height(ui_widget_1788364340834_59, 18);
    lv_obj_set_pos(ui_widget_1788364340834_59, 58, 702);
    ui_widget_1788364340834_23 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_23, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_23, "Haptic feedback on incoming calls");
    lv_obj_set_style_text_color(ui_widget_1788364340834_23, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_23, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_23, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_23, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_23, 240);
    lv_obj_set_height(ui_widget_1788364340834_23, 14);
    lv_obj_set_pos(ui_widget_1788364340834_23, 58, 386);
    ui_widget_1788364340834_30 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_30, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_30, "Haptic on notifications");
    lv_obj_set_style_text_color(ui_widget_1788364340834_30, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_30, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_30, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_30, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_30, 240);
    lv_obj_set_height(ui_widget_1788364340834_30, 14);
    lv_obj_set_pos(ui_widget_1788364340834_30, 58, 438);
    ui_widget_1788364340834_37 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_37, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_37, "Light vibration on taps");
    lv_obj_set_style_text_color(ui_widget_1788364340834_37, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_37, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_37, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_37, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_37, 240);
    lv_obj_set_height(ui_widget_1788364340834_37, 14);
    lv_obj_set_pos(ui_widget_1788364340834_37, 58, 490);
    ui_widget_1788364340834_45 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_45, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_45, "Standard - Heartbeat - Buzz");
    lv_obj_set_style_text_color(ui_widget_1788364340834_45, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_45, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_45, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_45, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_45, 240);
    lv_obj_set_height(ui_widget_1788364340834_45, 14);
    lv_obj_set_pos(ui_widget_1788364340834_45, 58, 580);
    ui_widget_1788364340834_53 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_53, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_53, "Silence all alerts - Off");
    lv_obj_set_style_text_color(ui_widget_1788364340834_53, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_53, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_53, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_53, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_53, 240);
    lv_obj_set_height(ui_widget_1788364340834_53, 14);
    lv_obj_set_pos(ui_widget_1788364340834_53, 58, 668);
    ui_widget_1788364340834_60 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_60, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_60, "Weekdays 11PM  7AM");
    lv_obj_set_style_text_color(ui_widget_1788364340834_60, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_60, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_60, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_60, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_60, 240);
    lv_obj_set_height(ui_widget_1788364340834_60, 14);
    lv_obj_set_pos(ui_widget_1788364340834_60, 58, 720);
    ui_widget_1788364340834_24 = lv_switch_create(parent);
    lv_obj_add_state(ui_widget_1788364340834_24, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_24, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_24, lv_color_hex(0x2196F3), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_24, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364340834_24, 44);
    lv_obj_set_height(ui_widget_1788364340834_24, 24);
    lv_obj_set_pos(ui_widget_1788364340834_24, 358, 372);
    ui_widget_1788364340834_31 = lv_switch_create(parent);
    lv_obj_add_state(ui_widget_1788364340834_31, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_31, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_31, lv_color_hex(0x2196F3), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_31, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364340834_31, 44);
    lv_obj_set_height(ui_widget_1788364340834_31, 24);
    lv_obj_set_pos(ui_widget_1788364340834_31, 358, 424);
    ui_widget_1788364340834_38 = lv_switch_create(parent);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_38, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_38, lv_color_hex(0xFFFFFF), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_38, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364340834_38, 44);
    lv_obj_set_height(ui_widget_1788364340834_38, 24);
    lv_obj_set_pos(ui_widget_1788364340834_38, 358, 476);
    ui_widget_1788364340834_46 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_46, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_46, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788364340834_46, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_46, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_46, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_46, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_46, 20);
    lv_obj_set_height(ui_widget_1788364340834_46, 20);
    lv_obj_set_pos(ui_widget_1788364340834_46, 370, 568);
    ui_widget_1788364340834_54 = lv_switch_create(parent);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_54, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_54, lv_color_hex(0xFFFFFF), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_widget_1788364340834_54, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_width(ui_widget_1788364340834_54, 44);
    lv_obj_set_height(ui_widget_1788364340834_54, 24);
    lv_obj_set_pos(ui_widget_1788364340834_54, 358, 654);
    ui_widget_1788364340834_61 = lv_label_create(parent);
    lv_obj_clear_flag(ui_widget_1788364340834_61, LV_OBJ_FLAG_CLICKABLE);
    lv_label_set_text(ui_widget_1788364340834_61, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(ui_widget_1788364340834_61, lv_color_hex(0x606880), LV_PART_MAIN);
    lv_obj_set_style_text_align(ui_widget_1788364340834_61, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788364340834_61, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_widget_1788364340834_61, &ui_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_width(ui_widget_1788364340834_61, 20);
    lv_obj_set_height(ui_widget_1788364340834_61, 20);
    lv_obj_set_pos(ui_widget_1788364340834_61, 370, 708);
    // Status Bar Mask Shield (prevents scrolling bleed-through & eliminates overdraw)
    lv_obj_t *ui_screen_1788364338798_status_bar_shield = lv_obj_create(ui_screen_1788364338798);
    lv_obj_set_pos(ui_screen_1788364338798_status_bar_shield, 0, 0);
    lv_obj_set_size(ui_screen_1788364338798_status_bar_shield, LV_PCT(100), 28);
    lv_obj_clear_flag(ui_screen_1788364338798_status_bar_shield, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_screen_1788364338798_status_bar_shield, LV_OBJ_FLAG_FLOATING);
    lv_obj_set_style_bg_color(ui_screen_1788364338798_status_bar_shield, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_screen_1788364338798_status_bar_shield, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364338798_status_bar_shield, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788364338798_status_bar_shield, 0, LV_PART_MAIN);

    // Fixed Top-Layer Status Bar & Persistent Overlays
    parent = ui_screen_1788364338798;
    ui_widget_1788446277604 = lv_obj_create(parent);
    lv_obj_add_flag(ui_widget_1788446277604, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_widget_1788446277604, LV_OBJ_FLAG_FLOATING);
    lv_obj_clear_flag(ui_widget_1788446277604, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(ui_widget_1788446277604, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_set_ext_click_area(ui_widget_1788446277604, 15);
    lv_obj_set_style_bg_color(ui_widget_1788446277604, lv_color_hex(0xCBD5E1), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_widget_1788446277604, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_widget_1788446277604, 3, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_widget_1788446277604, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_widget_1788446277604, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_widget_1788446277604, ui_event_widget_1788446277604_navbar, LV_EVENT_ALL, NULL);
    lv_obj_set_width(ui_widget_1788446277604, 140);
    lv_obj_set_height(ui_widget_1788446277604, 6);
    lv_obj_align(ui_widget_1788446277604, LV_ALIGN_BOTTOM_MID, 0, -8);
    lv_obj_move_foreground(ui_widget_1788446277604);
    // -- Status Wi-Fi Indicator --
    ui_screen_1788364338798_sbsplit_1784791335829_wifi = lv_label_create(parent);
    lv_obj_clear_flag(ui_screen_1788364338798_sbsplit_1784791335829_wifi, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_label_set_text(ui_screen_1788364338798_sbsplit_1784791335829_wifi, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(ui_screen_1788364338798_sbsplit_1784791335829_wifi, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364338798_sbsplit_1784791335829_wifi, 0, LV_PART_MAIN);
    lv_obj_set_width(ui_screen_1788364338798_sbsplit_1784791335829_wifi, 34);
    lv_obj_set_height(ui_screen_1788364338798_sbsplit_1784791335829_wifi, 44);
    lv_obj_set_pos(ui_screen_1788364338798_sbsplit_1784791335829_wifi, 242, -6);
    // -- Status Battery Pill Badge --
    ui_screen_1788364338798_sbsplit_1784791335829_battery = lv_obj_create(parent);
    lv_obj_clear_flag(ui_screen_1788364338798_sbsplit_1784791335829_battery, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_opa(ui_screen_1788364338798_sbsplit_1784791335829_battery, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364338798_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364338798_sbsplit_1784791335829_battery, 0, LV_PART_MAIN);

    // 1. Percentage Text Label
    ui_screen_1788364338798_sbsplit_1784791335829_battery_lbl = lv_label_create(ui_screen_1788364338798_sbsplit_1784791335829_battery);
    lv_label_set_text(ui_screen_1788364338798_sbsplit_1784791335829_battery_lbl, "80%");
    lv_obj_set_style_text_color(ui_screen_1788364338798_sbsplit_1784791335829_battery_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_screen_1788364338798_sbsplit_1784791335829_battery_lbl, &ui_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_align(ui_screen_1788364338798_sbsplit_1784791335829_battery_lbl, LV_ALIGN_LEFT_MID);

    // 2. Battery Pill Outer Frame
    lv_obj_t *ui_screen_1788364338798_sbsplit_1784791335829_battery_pill = lv_obj_create(ui_screen_1788364338798_sbsplit_1784791335829_battery);
    lv_obj_clear_flag(ui_screen_1788364338798_sbsplit_1784791335829_battery_pill, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(ui_screen_1788364338798_sbsplit_1784791335829_battery_pill, 24, 13);
    lv_obj_set_align(ui_screen_1788364338798_sbsplit_1784791335829_battery_pill, LV_ALIGN_RIGHT_MID);
    lv_obj_set_style_bg_opa(ui_screen_1788364338798_sbsplit_1784791335829_battery_pill, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_screen_1788364338798_sbsplit_1784791335829_battery_pill, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364338798_sbsplit_1784791335829_battery_pill, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_screen_1788364338798_sbsplit_1784791335829_battery_pill, 3, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364338798_sbsplit_1784791335829_battery_pill, 2, LV_PART_MAIN);

    // 3. Battery Inner Fill Level (Bar)
    ui_screen_1788364338798_sbsplit_1784791335829_battery_bar = lv_bar_create(ui_screen_1788364338798_sbsplit_1784791335829_battery_pill);
    lv_obj_set_size(ui_screen_1788364338798_sbsplit_1784791335829_battery_bar, LV_PCT(100), LV_PCT(100));
    lv_bar_set_range(ui_screen_1788364338798_sbsplit_1784791335829_battery_bar, 0, 100);
    lv_bar_set_value(ui_screen_1788364338798_sbsplit_1784791335829_battery_bar, 80, LV_ANIM_OFF);
    lv_obj_set_style_bg_opa(ui_screen_1788364338798_sbsplit_1784791335829_battery_bar, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364338798_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_screen_1788364338798_sbsplit_1784791335829_battery_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_screen_1788364338798_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_pad_all(ui_screen_1788364338798_sbsplit_1784791335829_battery_bar, 0, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ui_screen_1788364338798_sbsplit_1784791335829_battery_bar, lv_color_hex(0x10B981), LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_screen_1788364338798_sbsplit_1784791335829_battery_bar, 1, LV_PART_INDICATOR);
    lv_obj_set_width(ui_screen_1788364338798_sbsplit_1784791335829_battery, 50);
    lv_obj_set_height(ui_screen_1788364338798_sbsplit_1784791335829_battery, 24);
    lv_obj_set_pos(ui_screen_1788364338798_sbsplit_1784791335829_battery, 268, 4);
}



// Wallpaper Gallery Definitions
const lv_img_dsc_t* ui_wallpapers[13] = {
    &ui_koloro_1716820713807,
    &ui_tile_bg_screen_1788372024143_page_1,
    &ui_tile_bg_screen_1788404135972_page_1,
    &ui_tile_bg_screen_1788364204721_page_1,
    &ui_tile_bg_screen_1788364230995_page_1,
    &ui_tile_bg_screen_1788364292989_page_1,
    &ui_tile_bg_screen_1788364299082_page_1,
    &ui_tile_bg_screen_1788364312243_page_1,
    &ui_tile_bg_screen_1788364338798_page_1,
    &ui_baked_rect_music_card_bg_7703_1,
    &ui_baked_rect_card_hr_bg_3036_1,
    &ui_baked_rect_card_spo2_bg_3036_6,
    &ui_baked_rect_card_stress_bg_3036_10,
};


// Transition animation helpers
void _ui_screen_change(lv_obj_t ** target, lv_scr_load_anim_t fademode, int spd, int delay, void (*target_init)(void)) {
    if(*target == NULL) {
        target_init();
    }
    lv_scr_load_anim(*target, fademode, spd, delay, false);
}

void _ui_screen_delete(lv_obj_t ** target) {
    if(*target != NULL) {
        lv_obj_del(*target);
        *target = NULL;
    }
}

// Event callbacks
void ui_event_widget_1788368692619(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_widget_1788446254269_navbar(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE) {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
        if (dir == LV_DIR_TOP) {
            _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 250, 0, &ui_screen_1784282057501_screen_init);
        } else if (dir == LV_DIR_RIGHT || dir == LV_DIR_LEFT) {
            _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1784282057501_screen_init);
        }
    }
    else if (event_code == LV_EVENT_CLICKED || event_code == LV_EVENT_SHORT_CLICKED) {
        _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, &ui_screen_1784282057501_screen_init);
    }
}

void ui_event_screen_1784282057501_screen(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE && lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_BOTTOM) {
        _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 250, 0, &ui_screen_1784282057501_screen_init);
    }
}

void ui_tileview_scroll_cb_screen_1784282057501(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *tv = lv_event_get_target(e);
    if (code == LV_EVENT_SCROLL_BEGIN) {
        lv_obj_clear_flag(ui_screen_1784282057501_tile_1_1, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(ui_screen_1784282057501_tile_2_1, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(ui_screen_1784282057501_tile_3_1, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(ui_screen_1784282057501_tile_1_0, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(ui_screen_1784282057501_tile_0_1, LV_OBJ_FLAG_HIDDEN);
        return;
    }
    // LV_EVENT_SCROLL_END: hide all non-adjacent tiles
    lv_obj_t *act_tile = lv_tileview_get_tile_act(tv);
    int32_t cur_col = -1, cur_row = -1;
    if (act_tile == ui_screen_1784282057501_tile_1_1) { cur_col = 1; cur_row = 1; }
    if (act_tile == ui_screen_1784282057501_tile_2_1) { cur_col = 2; cur_row = 1; }
    if (act_tile == ui_screen_1784282057501_tile_3_1) { cur_col = 3; cur_row = 1; }
    if (act_tile == ui_screen_1784282057501_tile_1_0) { cur_col = 1; cur_row = 0; }
    if (act_tile == ui_screen_1784282057501_tile_0_1) { cur_col = 0; cur_row = 1; }
    if (cur_col < 0) return; // safety: unknown tile
    if (!(cur_col == 1 && cur_row == 1) && !(abs(cur_col - 1) <= 1 && cur_row == 1) && !(abs(cur_row - 1) <= 1 && cur_col == 1)) {
        lv_obj_add_flag(ui_screen_1784282057501_tile_1_1, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(ui_screen_1784282057501_tile_1_1, LV_OBJ_FLAG_HIDDEN);
    }
    if (!(cur_col == 2 && cur_row == 1) && !(abs(cur_col - 2) <= 1 && cur_row == 1) && !(abs(cur_row - 1) <= 1 && cur_col == 2)) {
        lv_obj_add_flag(ui_screen_1784282057501_tile_2_1, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(ui_screen_1784282057501_tile_2_1, LV_OBJ_FLAG_HIDDEN);
    }
    if (!(cur_col == 3 && cur_row == 1) && !(abs(cur_col - 3) <= 1 && cur_row == 1) && !(abs(cur_row - 1) <= 1 && cur_col == 3)) {
        lv_obj_add_flag(ui_screen_1784282057501_tile_3_1, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(ui_screen_1784282057501_tile_3_1, LV_OBJ_FLAG_HIDDEN);
    }
    if (!(cur_col == 1 && cur_row == 0) && !(abs(cur_col - 1) <= 1 && cur_row == 0) && !(abs(cur_row - 0) <= 1 && cur_col == 1)) {
        lv_obj_add_flag(ui_screen_1784282057501_tile_1_0, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(ui_screen_1784282057501_tile_1_0, LV_OBJ_FLAG_HIDDEN);
    }
    if (!(cur_col == 0 && cur_row == 1) && !(abs(cur_col - 0) <= 1 && cur_row == 1) && !(abs(cur_row - 1) <= 1 && cur_col == 0)) {
        lv_obj_add_flag(ui_screen_1784282057501_tile_0_1, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(ui_screen_1784282057501_tile_0_1, LV_OBJ_FLAG_HIDDEN);
    }
}

void ui_event_proxy_widget_1788372031828_7(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788404135972, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788404135972_screen_init);
    }
}

void ui_event_proxy_widget_1788372031828_29(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788364230995, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788364230995_screen_init);
    }
}

void ui_event_proxy_widget_1788372031828_43(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788364338798, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788364338798_screen_init);
    }
}

void ui_event_proxy_widget_1788372031828_51(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788364299082, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788364299082_screen_init);
    }
}

void ui_event_proxy_widget_1788372031828_58(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788364312243, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788364312243_screen_init);
    }
}

void ui_event_proxy_widget_1788372031828_94(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788364292989, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788364292989_screen_init);
    }
}

void ui_event_widget_1788372031828_18(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788364204721, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788364204721_screen_init);
    }
}

void ui_event_widget_1788446248373_navbar(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE) {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
        if (dir == LV_DIR_TOP) {
            _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 250, 0, &ui_screen_1784282057501_screen_init);
        } else if (dir == LV_DIR_RIGHT || dir == LV_DIR_LEFT) {
            _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1784282057501_screen_init);
        }
    }
    else if (event_code == LV_EVENT_CLICKED || event_code == LV_EVENT_SHORT_CLICKED) {
        _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, &ui_screen_1784282057501_screen_init);
    }
}

void ui_event_screen_1788372024143_screen(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE && lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) {
        _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1784282057501_screen_init);
    }
}

void ui_event_widget_1788404156899_2(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_widget_1788446256876_navbar(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE) {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
        if (dir == LV_DIR_TOP) {
            _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 250, 0, &ui_screen_1784282057501_screen_init);
        } else if (dir == LV_DIR_RIGHT || dir == LV_DIR_LEFT) {
            _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1788372024143_screen_init);
        }
    }
    else if (event_code == LV_EVENT_CLICKED || event_code == LV_EVENT_SHORT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_screen_1788404135972_screen(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE && lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_widget_1788364206337_2(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_state_widget_1788364206337_13(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t * target = lv_event_get_target(e);
    if (event_code == LV_EVENT_CLICKED) {
        static uint8_t s_idx = 0;
        s_idx = (s_idx + 1) % 3;
        switch(s_idx) {
            case 0: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, "Classic");
                lv_obj_set_style_bg_color(target, lv_color_hex(0x141016), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
            case 1: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, "Classic");
                lv_obj_set_style_bg_color(target, lv_color_hex(0x475569), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
            case 2: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, "Classic (Active)");
                lv_obj_set_style_bg_color(target, lv_color_hex(0xE91E63), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
        }
    }
}

void ui_event_state_widget_1788364206337_14(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t * target = lv_event_get_target(e);
    if (event_code == LV_EVENT_CLICKED) {
        static uint8_t s_idx = 0;
        s_idx = (s_idx + 1) % 3;
        switch(s_idx) {
            case 0: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, "BLE");
                break;
            }
            case 1: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, "BLE");
                lv_obj_set_style_bg_color(target, lv_color_hex(0x475569), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
            case 2: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, "BLE (Active)");
                lv_obj_set_style_bg_color(target, lv_color_hex(0xE91E63), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
        }
    }
}

void ui_event_state_widget_1788364206337_15(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t * target = lv_event_get_target(e);
    if (event_code == LV_EVENT_CLICKED) {
        static uint8_t s_idx = 0;
        s_idx = (s_idx + 1) % 3;
        switch(s_idx) {
            case 0: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, "Dual (BT+BLE)");
                lv_obj_set_style_bg_color(target, lv_color_hex(0x475569), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
            case 1: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, "Dual (BT+BLE)");
                lv_obj_set_style_bg_color(target, lv_color_hex(0x475569), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
            case 2: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, "Dual (BT+BLE) (Active)");
                lv_obj_set_style_bg_color(target, lv_color_hex(0xE91E63), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
        }
    }
}

void ui_event_state_widget_1788364206337_9(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t * target = lv_event_get_target(e);
    if (event_code == LV_EVENT_CLICKED) {
        static uint8_t s_idx = 0;
        s_idx = (s_idx + 1) % 3;
        switch(s_idx) {
            case 0: {
                break;
            }
            case 1: {
                break;
            }
            case 2: {
                lv_obj_set_style_bg_color(target, lv_color_hex(0x10B981), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
        }
    }
}

void ui_event_widget_1788446259908_navbar(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE) {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
        if (dir == LV_DIR_TOP) {
            _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 250, 0, &ui_screen_1784282057501_screen_init);
        } else if (dir == LV_DIR_RIGHT || dir == LV_DIR_LEFT) {
            _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1788372024143_screen_init);
        }
    }
    else if (event_code == LV_EVENT_CLICKED || event_code == LV_EVENT_SHORT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_screen_1788364204721_screen(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE && lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_widget_1788364240559_2(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_state_widget_1788364240559_22(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t * target = lv_event_get_target(e);
    if (event_code == LV_EVENT_CLICKED) {
        static uint8_t s_idx = 0;
        s_idx = (s_idx + 1) % 3;
        switch(s_idx) {
            case 0: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, LV_SYMBOL_CHARGE " Performance");
                lv_obj_set_style_bg_color(target, lv_color_hex(0x1e0807), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
            case 1: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, LV_SYMBOL_CHARGE " Performance");
                lv_obj_set_style_bg_color(target, lv_color_hex(0x1e0807), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
            case 2: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, LV_SYMBOL_CHARGE " Performance (Active)");
                lv_obj_set_style_bg_color(target, lv_color_hex(0xB71010), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
        }
    }
}

void ui_event_state_widget_1788364240559_23(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t * target = lv_event_get_target(e);
    if (event_code == LV_EVENT_CLICKED) {
        static uint8_t s_idx = 0;
        s_idx = (s_idx + 1) % 3;
        switch(s_idx) {
            case 0: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, " Balanced");
                break;
            }
            case 1: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, " Balanced");
                lv_obj_set_style_bg_color(target, lv_color_hex(0x0C101C), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
            case 2: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, " Balanced (Active)");
                lv_obj_set_style_bg_color(target, lv_color_hex(0x10B981), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
        }
    }
}

void ui_event_state_widget_1788364240559_24(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t * target = lv_event_get_target(e);
    if (event_code == LV_EVENT_CLICKED) {
        static uint8_t s_idx = 0;
        s_idx = (s_idx + 1) % 3;
        switch(s_idx) {
            case 0: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, " Eco Saving");
                lv_obj_set_style_bg_color(target, lv_color_hex(0x09150a), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
            case 1: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, " Eco Saving");
                lv_obj_set_style_bg_color(target, lv_color_hex(0x09150a), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
            case 2: {
                lv_obj_t * label = lv_obj_get_child(target, 0);
                if(label) lv_label_set_text(label, " Eco Saving (Active)");
                lv_obj_set_style_bg_color(target, lv_color_hex(0x10B981), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
        }
    }
}

void ui_event_widget_1788446262740_navbar(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE) {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
        if (dir == LV_DIR_TOP) {
            _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 250, 0, &ui_screen_1784282057501_screen_init);
        } else if (dir == LV_DIR_RIGHT || dir == LV_DIR_LEFT) {
            _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1788372024143_screen_init);
        }
    }
    else if (event_code == LV_EVENT_CLICKED || event_code == LV_EVENT_SHORT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_screen_1788364230995_screen(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE && lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_widget_1788364295835_2(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_widget_1788446265684_navbar(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE) {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
        if (dir == LV_DIR_TOP) {
            _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 250, 0, &ui_screen_1784282057501_screen_init);
        } else if (dir == LV_DIR_RIGHT || dir == LV_DIR_LEFT) {
            _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1788372024143_screen_init);
        }
    }
    else if (event_code == LV_EVENT_CLICKED || event_code == LV_EVENT_SHORT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_screen_1788364292989_screen(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE && lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_widget_1788364302270_2(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_state_widget_1788364302270_31(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t * target = lv_event_get_target(e);
    if (event_code == LV_EVENT_CLICKED) {
        static uint8_t s_idx = 0;
        s_idx = (s_idx + 1) % 3;
        switch(s_idx) {
            case 0: {
                break;
            }
            case 1: {
                break;
            }
            case 2: {
                lv_obj_set_style_bg_color(target, lv_color_hex(0x10B981), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
        }
    }
}

void ui_event_state_widget_1788364302270_38(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t * target = lv_event_get_target(e);
    if (event_code == LV_EVENT_CLICKED) {
        static uint8_t s_idx = 0;
        s_idx = (s_idx + 1) % 3;
        switch(s_idx) {
            case 0: {
                break;
            }
            case 1: {
                break;
            }
            case 2: {
                lv_obj_set_style_bg_color(target, lv_color_hex(0x10B981), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(target, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
                break;
            }
        }
    }
}

void ui_event_widget_1788446272188_navbar(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE) {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
        if (dir == LV_DIR_TOP) {
            _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 250, 0, &ui_screen_1784282057501_screen_init);
        } else if (dir == LV_DIR_RIGHT || dir == LV_DIR_LEFT) {
            _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1788372024143_screen_init);
        }
    }
    else if (event_code == LV_EVENT_CLICKED || event_code == LV_EVENT_SHORT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_screen_1788364299082_screen(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE && lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_widget_1788364315943_2(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_screen_1788364312243_screen(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE && lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_widget_1788364340834_2(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_widget_1788446277604_navbar(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE) {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
        if (dir == LV_DIR_TOP) {
            _ui_screen_change(&ui_screen_1784282057501, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 250, 0, &ui_screen_1784282057501_screen_init);
        } else if (dir == LV_DIR_RIGHT || dir == LV_DIR_LEFT) {
            _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1788372024143_screen_init);
        }
    }
    else if (event_code == LV_EVENT_CLICKED || event_code == LV_EVENT_SHORT_CLICKED) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, &ui_screen_1788372024143_screen_init);
    }
}

void ui_event_screen_1788364338798_screen(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE && lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) {
        _ui_screen_change(&ui_screen_1788372024143, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 250, 0, &ui_screen_1788372024143_screen_init);
    }
}



// Main initializer
void ui_init(void) {
    // Initialize first screen
    if (ui_screen_1784282057501 == NULL) {
        ui_screen_1784282057501_screen_init();
    }
    lv_disp_load_scr(ui_screen_1784282057501);
    lv_obj_update_layout(ui_screen_1784282057501);
    if (ui_screen_1784282057501_tileview) {
        lv_obj_set_tile_id(ui_screen_1784282057501_tileview, 1, 1, LV_ANIM_OFF);
    }
}