/* Run via tests/run_host_tests.py, which supplies the production code. */
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static bool s_display_sleeping, s_showing_aod, s_has_in_flight_slice;
static int s_lvgl_stage, s_lvgl_hb_ms, s_tick_timer, s_lvgl_wdt_timer = 1;
static int s_wfs_arb, ui_main_tileview = 1, cur_h_tile_idx, s_wf_sg, s_touch_indev = 1;
static struct { bool active; } s_wfs_stats;
static bool busy, ack, hw_off, drain_ok, sleep_ok, prep_ok, on_ok, partial, te_ok;
static bool gestures = true, timers = true;
static int resets, aborts, redraws, wakes, hides, stage, timer_count = 2;
typedef int wfs_tile_t;
enum {WFS_TILE_HOME, WFS_FB_ABORTED_SLEEP, LV_ANIM_OFF};
static bool display_wait_flush_done(void) {return drain_ok;}
static bool display_has_lvgl_ack_pending(void) {return ack;}
static bool display_consume_partial_abort(void) {bool old=partial;partial=false;return old;}
static bool display_is_sleeping(void) {return hw_off;}
static bool display_sleep_enter(void) {if (sleep_ok) hw_off=true;return sleep_ok;}
static void main_panel_reset(bool v) {(void)v;assert(!ack && drain_ok);resets++;}
static bool display_wake_prepare(void) {if (prep_ok) hw_off=false;return prep_ok;}
static void display_apply_pending_brightness(void) {}
static void display_set_brightness(int val) {(void)val;}
static bool display_wake_display_on(int val) {assert(val==66 && !hw_off);wakes++;return on_ok;}
static int lv_scr_act(void) {return 1;}
static void lv_obj_invalidate(int scr) {assert(scr);}
static void lv_refr_now(void *d) {(void)d;assert(!hw_off);redraws++;}
static void ui_gesture_set_enabled(bool b) {gestures=b;}
static void lv_timer_enable(bool b) {timers=b;}
static void esp_timer_stop(int t) {(void)t;timer_count--;}
static void esp_timer_start_periodic(int t, int us) {(void)t;(void)us;timer_count++;}
static int ui_now_ms(void) {return 12;}
static bool wfs_arb_is_busy(int *a) {(void)a;return busy;}
static void wfs_arb_abort(int *a,int b,int *t) {(void)a;(void)b;*t=4;aborts++;}
static bool ui_apps_is_open(void) {return false;}
static void wfs_tile_col_row(int t,uint8_t *c,uint8_t *r) {*c=t;*r=1;}
static void lv_obj_set_tile_id(int id,int c,int r,int m) {assert(id && c==4 && r==1 && m==LV_ANIM_OFF);}
static void wf_sg_on_screen_change(int *g) {(void)g;}
static void lv_indev_reset(int t,void *p) {assert(t && !p);}
static bool dm_get_double_tap_wake_en(void) {return false;}
static bool display_wait_te(int ms) {assert(ms==40);return te_ok;}
static void diag_rtc_trace(int s) {stage=s;}
static void ui_aod_hide(void) {hides++;}
static int direct_cancels;
static bool wflauncher_cancel_direct_locked(bool sync_lvgl) {(void)sync_lvgl;direct_cancels++;return drain_ok;}
static bool wfwidgets_cancel_direct_locked(bool sync_lvgl) {(void)sync_lvgl;direct_cancels++;return drain_ok;}
#define ui_aod_show(...) ((void)0)
#define ui_aod_update(...) ((void)0)
#include "panel_under_test.inc"

int main(void) {
    panel_request_t sleep={.op=PANEL_SLEEP}, show={.op=PANEL_AOD_SHOW,.brightness=66};
    panel_request_t tick={.op=PANEL_AOD_UPDATE}, wake={.op=PANEL_WAKE,.brightness=66};
    busy=on_ok=sleep_ok=prep_ok=te_ok=true;
    assert(!panel_execute(&sleep) && !aborts && !s_display_sleeping);
    drain_ok=ack=true;
    assert(!panel_execute(&show) && !redraws && !aborts);
    ack=false;
    assert(!panel_execute(&tick) && !redraws);
    sleep_ok=false;
    assert(!panel_execute(&sleep) && !s_display_sleeping && gestures && timers);
    assert(aborts==1 && cur_h_tile_idx==4);
    sleep_ok=true;
    assert(panel_execute(&show) && s_display_sleeping && s_showing_aod && !hw_off);
    assert(!gestures && !timers && timer_count==0);
    for(int i=0;i<100;i++) assert(panel_execute(&tick));
    assert(timer_count==0 && redraws==101);
    assert(panel_execute(&sleep) && hw_off && hides==1 && !s_showing_aod);
    assert(!panel_execute(&tick));
    wake.reset=true;
    ack=true;
    assert(!panel_execute(&wake) && !resets);
    ack=false;
    prep_ok=false;
    assert(!panel_execute(&wake) && hw_off && !wakes && s_display_sleeping);
    prep_ok=true;
    partial=true;
    assert(!panel_execute(&wake) && !wakes && !timers && !hw_off);
    on_ok=false;
    assert(!panel_execute(&wake) && wakes==1 && !gestures && !timers);
    te_ok=false;
    on_ok=true;
    assert(panel_execute(&wake) && wakes==2 && resets==4 && stage==217);
    assert(gestures && timers && timer_count==2 && !s_display_sleeping);
    assert(!panel_execute(&tick));
    for(int i=0;i<100;i++) {
        assert(panel_execute(&sleep) && hw_off && timer_count==0);
        assert(panel_execute(&show) && !hw_off && timer_count==0);
        wake.reset=false;
        assert(panel_execute(&wake) && timer_count==2 && !s_showing_aod);
    }
    puts("PASS: panel drain, active gesture, AOD, stale tick, retry, TE, timer balance");
}
