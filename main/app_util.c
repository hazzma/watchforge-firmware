#include "app_util.h"
#include "display_co5300.h"
#include "pwr_manager.h"
#include "data_model.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

static char s_disp[24] = "0";
static double s_acc = 0.0;
static char s_op = 0;
static bool s_new_entry = true;
static bool s_err = false;

static void fmt_num(double v) {
    if (isnan(v) || isinf(v)) {
        snprintf(s_disp, sizeof(s_disp), "ERR");
        s_err = true;
        return;
    }
    double r = round(v);
    if (fabs(v - r) < 1e-7 && fabs(v) < 1e9) {
        snprintf(s_disp, sizeof(s_disp), "%lld", (long long)r);
    } else {
        snprintf(s_disp, sizeof(s_disp), "%.4g", v);
    }
}

static void apply_pending_op(double rhs) {
    switch (s_op) {
        case '+': s_acc += rhs; break;
        case '-': s_acc -= rhs; break;
        case 'x':
        case '*': s_acc *= rhs; break;
        case '/':
            if (fabs(rhs) < 1e-12) { s_err = true; snprintf(s_disp, sizeof(s_disp), "ERR"); return; }
            s_acc /= rhs;
            break;
        default: s_acc = rhs; break;
    }
    if (!s_err) fmt_num(s_acc);
}

void app_calc_press(const char *key) {
    if (!key) return;
    if (strcmp(key, "C") == 0) {
        snprintf(s_disp, sizeof(s_disp), "0");
        s_acc = 0.0; s_op = 0; s_new_entry = true; s_err = false;
        return;
    }
    if (s_err) {
        if ((strlen(key) == 1 && key[0] >= '0' && key[0] <= '9') || strcmp(key, ".") == 0) {
            snprintf(s_disp, sizeof(s_disp), "0");
            s_acc = 0.0; s_op = 0; s_new_entry = true; s_err = false;
        } else {
            return;
        }
    }

    if (strlen(key) == 1 && key[0] >= '0' && key[0] <= '9') {
        if (s_new_entry || strcmp(s_disp, "0") == 0) {
            snprintf(s_disp, sizeof(s_disp), "%s", key);
            s_new_entry = false;
        } else if (strlen(s_disp) < 12) {
            strncat(s_disp, key, sizeof(s_disp) - strlen(s_disp) - 1);
        }
    } else if (strcmp(key, ".") == 0) {
        if (s_new_entry) {
            snprintf(s_disp, sizeof(s_disp), "0.");
            s_new_entry = false;
        } else if (!strchr(s_disp, '.') && strlen(s_disp) < 12) {
            strncat(s_disp, ".", sizeof(s_disp) - strlen(s_disp) - 1);
        }
    } else if (strcmp(key, "DEL") == 0) {
        if (!s_new_entry) {
            size_t l = strlen(s_disp);
            if (l > 1) s_disp[l - 1] = '\0';
            else { snprintf(s_disp, sizeof(s_disp), "0"); s_new_entry = true; }
        }
    } else if (strcmp(key, "+/-") == 0) {
        double v = atof(s_disp);
        fmt_num(-v);
    } else if (strcmp(key, "%") == 0) {
        double v = atof(s_disp) / 100.0;
        fmt_num(v);
        s_new_entry = true;
    } else if (strcmp(key, "=") == 0) {
        double rhs = atof(s_disp);
        if (s_op != 0) apply_pending_op(rhs);
        s_op = 0;
        s_new_entry = true;
    } else if (strcmp(key, "+") == 0 || strcmp(key, "-") == 0 ||
               strcmp(key, "x") == 0 || strcmp(key, "/") == 0) {
        double rhs = atof(s_disp);
        if (s_op != 0 && !s_new_entry) {
            apply_pending_op(rhs);
        } else {
            s_acc = rhs;
        }
        s_op = key[0];
        s_new_entry = true;
    }
}

void app_calc_get_display(char *out, size_t len) {
    if (out && len > 0) snprintf(out, len, "%s", s_disp);
}

void app_calc_eval_cli(const char *expr, char *out, size_t len) {
    app_calc_press("C");
    if (expr) {
        char k[2] = {0, 0};
        for (size_t i = 0; expr[i]; i++) {
            char c = expr[i];
            if (c == ' ') continue;
            if (c == '*') c = 'x';
            k[0] = c;
            app_calc_press(k);
        }
        app_calc_press("=");
    }
    app_calc_get_display(out, len);
}

// Tip / Split calculator state
static int s_bill = 100000;
static int s_tip_pct = 10;
static int s_split = 2;

void app_calc_tools_adj(int delta_bill, int delta_tip, int delta_split) {
    s_bill += delta_bill;
    if (s_bill < 0) s_bill = 0;
    s_tip_pct += delta_tip;
    if (s_tip_pct < 0) s_tip_pct = 0;
    if (s_tip_pct > 50) s_tip_pct = 50;
    s_split += delta_split;
    if (s_split < 1) s_split = 1;
    if (s_split > 20) s_split = 20;
}

void app_calc_tools_get(int *bill, int *tip_pct, int *split, int *total, int *per_person) {
    int tot = s_bill + (s_bill * s_tip_pct) / 100;
    int per = tot / s_split;
    if (bill) *bill = s_bill;
    if (tip_pct) *tip_pct = s_tip_pct;
    if (split) *split = s_split;
    if (total) *total = tot;
    if (per_person) *per_person = per;
}

// Flashlight
static uint8_t s_fl_prev_pct = 80;
static uint8_t s_fl_step = 0;

void app_flashlight_enter(void) {
    s_fl_prev_pct = dm_get_brightness_pct();
    s_fl_step = 0;
    pwr_state_notify_activity();
    display_set_brightness_immediate(255);
}

void app_flashlight_toggle_level(void) {
    s_fl_step = (s_fl_step + 1) % 3;
    pwr_state_notify_activity();
    if (s_fl_step == 1) {
        display_set_brightness_immediate(128);
    } else if (s_fl_step == 2) {
        app_flashlight_exit();
    } else {
        display_set_brightness_immediate(255);
    }
}

void app_flashlight_exit(void) {
    uint8_t d = (uint8_t)((s_fl_prev_pct * 255) / 100);
    if (d < 25) d = 25;
    display_set_brightness_immediate(d);
}
