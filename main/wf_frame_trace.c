#include "wf_frame_trace.h"
#include <string.h>
#include <stdlib.h>

static int cmp_u32(const void *a, const void *b) {
    uint32_t va = *(const uint32_t *)a;
    uint32_t vb = *(const uint32_t *)b;
    return (va < vb) ? -1 : (va > vb ? 1 : 0);
}

static wf_refresh_rec_t *find_rec(wf_trace_acct_t *a, uint32_t refresh_id) {
    if (!a || !a->records || refresh_id == 0) return NULL;
    size_t n = a->record_cnt;
    for (size_t i = n; i > 0; i--) {
        if (a->records[i - 1].refresh_id == refresh_id) {
            return &a->records[i - 1];
        }
    }
    return NULL;
}

static wf_band_rec_t *find_band(wf_trace_acct_t *a, uint32_t refresh_id, uint16_t band_idx) {
    if (!a || !a->bands || refresh_id == 0) return NULL;
    size_t n = a->band_cnt;
    for (size_t i = n; i > 0; i--) {
        if (a->bands[i - 1].refresh_id == refresh_id && a->bands[i - 1].band_idx == band_idx) {
            return &a->bands[i - 1];
        }
    }
    return NULL;
}

void wf_trace_acct_init(wf_trace_acct_t *a, wf_refresh_rec_t *rec_buf, uint32_t *inter_buf, size_t cap,
                        wf_band_rec_t *band_buf, size_t band_cap) {
    if (!a) return;
    memset(a, 0, sizeof(*a));
    a->records = rec_buf;
    a->inter_done_us = inter_buf;
    a->record_cap = cap;
    a->bands = band_buf;
    a->band_cap = band_cap;
    a->te_min_us = 0xFFFFFFFFu;
}

void wf_trace_acct_begin(wf_trace_acct_t *a, wf_workload_t wl, uint32_t now_us) {
    if (!a) return;
    wf_refresh_rec_t *rec_buf = a->records;
    uint32_t *inter_buf = a->inter_done_us;
    size_t cap = a->record_cap;
    wf_band_rec_t *band_buf = a->bands;
    size_t bcap = a->band_cap;
    memset(a, 0, sizeof(*a));
    a->records = rec_buf;
    a->inter_done_us = inter_buf;
    a->record_cap = cap;
    a->bands = band_buf;
    a->band_cap = bcap;
    if (rec_buf && cap > 0) memset(rec_buf, 0, cap * sizeof(wf_refresh_rec_t));
    if (inter_buf && cap > 0) memset(inter_buf, 0, cap * sizeof(uint32_t));
    if (band_buf && bcap > 0) memset(band_buf, 0, bcap * sizeof(wf_band_rec_t));
    a->te_min_us = 0xFFFFFFFFu;
    a->workload = wl;
    a->active = true;
    a->wl_start_us = now_us;
    a->wl_end_us = now_us;
}

void wf_trace_acct_end(wf_trace_acct_t *a, uint32_t now_us) {
    if (!a) return;
    a->active = false;
    a->wl_end_us = now_us;
}

uint32_t wf_trace_on_render_start(wf_trace_acct_t *a, uint32_t now_us) {
    if (!a || !a->active) return 0;
    uint32_t id = ++a->next_refresh_id;
    a->cur_refresh_id = id;
    a->cur_band_idx = 0;
    a->cur_has_active = true;
    a->started_refreshes++;

    if (a->records && a->record_cap > 0) {
        if (a->record_cnt >= a->record_cap) {
            a->dropped_records++;
            return id;
        }
        wf_refresh_rec_t *r = &a->records[a->record_cnt++];
        memset(r, 0, sizeof(*r));
        r->refresh_id = id;
        r->render_start_us = now_us;
        r->first_y = 32767;
        r->last_y = -1;
    } else {
        a->dropped_records++;
    }
    return id;
}

void wf_trace_on_band_submit(wf_trace_acct_t *a, uint32_t refresh_id, uint16_t band_idx, int8_t buf_id,
                              int16_t x1, int16_t y1, int16_t x2, int16_t y2,
                              bool is_last_band, bool te_ret, uint32_t te_wait_us,
                              uint32_t target_te_seq, uint32_t te_seq_launch, uint32_t te_ts_launch,
                              uint32_t buf_wait_us, uint32_t queue_us, uint32_t tx_start_us, uint32_t submit_us) {
    if (!a || !a->active || refresh_id == 0) return;
    uint32_t w = (x2 >= x1) ? (uint32_t)(x2 - x1 + 1) : 0;
    uint32_t h = (y2 >= y1) ? (uint32_t)(y2 - y1 + 1) : 0;
    uint32_t px = w * h;

    a->total_bands++;
    a->total_pixels += px;
    if (y1 == 0) a->y0_flush_count++;
    if (is_last_band) a->submitted_refreshes++;

    wf_refresh_rec_t *r = find_rec(a, refresh_id);
    if (r) {
        r->bands++;
        r->pixels += px;
        if (y1 < r->first_y) r->first_y = y1;
        if (y2 > r->last_y) r->last_y = y2;
        r->te_wait_us += te_wait_us;
        r->buf_wait_us += buf_wait_us;
        r->queue_us += queue_us;
        r->last_submit_us = submit_us;
        if (!r->has_first_tx) {
            r->has_first_tx = true;
            r->first_tx_start_us = tx_start_us;
            r->te_wait_ret = te_ret ? 1 : 0;
            r->launch_phase_us = (uint32_t)(tx_start_us - te_ts_launch);
        }
        if (is_last_band) r->submitted = true;
    }

    if (a->bands && a->band_cap > 0) {
        if (a->band_cnt < a->band_cap) {
            wf_band_rec_t *b = &a->bands[a->band_cnt++];
            b->refresh_id = refresh_id;
            b->band_idx = band_idx;
            b->x1 = x1; b->y1 = y1; b->x2 = x2; b->y2 = y2;
            b->buf_id = buf_id;
            b->target_te_seq = target_te_seq;
            b->te_seq_at_launch = te_seq_launch;
            b->te_ts_at_launch = te_ts_launch;
            b->submit_us = submit_us;
            b->tx_start_us = tx_start_us;
            b->tx_end_us = 0;
            b->te_wait_us = te_wait_us;
            b->te_wait_ret = te_ret ? 1 : 0;
            b->late_start = (!te_ret || ((uint32_t)(tx_start_us - te_ts_launch) > 6000U));
            if (r && r->has_prev_band_done) {
                b->inter_band_gap_us = (uint32_t)(tx_start_us - r->prev_band_done_us);
                if (b->inter_band_gap_us > r->worst_band_gap_us) {
                    r->worst_band_gap_us = b->inter_band_gap_us;
                }
            } else {
                b->inter_band_gap_us = 0;
            }
        } else {
            a->band_truncated++;
        }
    }
}

void wf_trace_on_tx_result(wf_trace_acct_t *a, uint32_t refresh_id, uint16_t band_idx,
                           bool is_last_chunk, bool is_last_band,
                           bool ok, bool is_timeout, uint32_t done_us, uint32_t dma_dur_us) {
    if (!a || refresh_id == 0) return;
    if (is_timeout) a->timeout_count++;

    wf_refresh_rec_t *r = find_rec(a, refresh_id);
    if (!r) {
        if (!ok) a->failed_refreshes++;
        return;
    }

    if (!ok) {
        if (!r->has_error) {
            r->has_error = true;
            a->failed_refreshes++;
        }
        return;
    }

    if (is_last_chunk) {
        r->dma_sum_us += dma_dur_us;
        r->prev_band_done_us = done_us;
        r->has_prev_band_done = true;
        wf_band_rec_t *b = find_band(a, refresh_id, band_idx);
        if (b) b->tx_end_us = done_us;
    }

    if (is_last_chunk && is_last_band && !r->completed && !r->has_error) {
        r->completed = true;
        r->final_done_us = done_us;
        r->is_full = (r->first_y == 0 && r->last_y >= 501 && r->pixels >= (410UL * 502UL));
        a->completed_refreshes++;
        if (r->is_full) a->full_refreshes++;
        else a->partial_refreshes++;

        if (a->has_prev_done) {
            uint32_t spacing = (uint32_t)(done_us - a->prev_done_us);
            if (a->inter_done_us && a->inter_done_cnt < a->record_cap) {
                a->inter_done_us[a->inter_done_cnt++] = spacing;
            }
        }
        a->prev_done_us = done_us;
        a->has_prev_done = true;
    }
}

void wf_trace_on_render_end(wf_trace_acct_t *a, uint32_t refresh_id, uint32_t handler_dt_us) {
    if (!a || !a->active || refresh_id == 0) return;
    wf_refresh_rec_t *r = find_rec(a, refresh_id);
    if (r) r->handler_dt_us = handler_dt_us;
}

void wf_trace_on_te_sample(wf_trace_acct_t *a, uint32_t te_seq, uint32_t te_ts_us) {
    if (!a || !a->active) return;
    if (a->last_te_seq == 0) {
        a->last_te_seq = te_seq;
        a->last_te_ts_us = te_ts_us;
        return;
    }
    if (te_seq == a->last_te_seq) {
        a->te_stale_count++;
        return;
    }
    uint32_t dt = (uint32_t)(te_ts_us - a->last_te_ts_us);
    uint32_t dseq = (uint32_t)(te_seq - a->last_te_seq);
    a->last_te_seq = te_seq;
    a->last_te_ts_us = te_ts_us;

    if (dt > 100000U) {
        a->te_wake_gaps++;
        return;
    }
    if (dseq > 1 || dt > 20000U) {
        a->te_gaps++;
    }
    uint32_t per = (dseq > 0) ? (dt / dseq) : dt;
    a->te_samples++;
    a->te_sum_us += per;
    if (per < a->te_min_us) a->te_min_us = per;
    if (per > a->te_max_us) a->te_max_us = per;
}

static void calc_pcts(uint32_t *arr, size_t n, uint32_t *p50, uint32_t *p95, uint32_t *p99, uint32_t *pmax) {
    if (!arr || n == 0) {
        *p50 = *p95 = *p99 = *pmax = 0;
        return;
    }
    qsort(arr, n, sizeof(uint32_t), cmp_u32);
    *p50  = arr[(size_t)((n - 1) * 0.50)];
    *p95  = arr[(size_t)((n - 1) * 0.95)];
    *p99  = arr[(size_t)((n - 1) * 0.99)];
    *pmax = arr[n - 1];
}

void wf_trace_summarize(const wf_trace_acct_t *a, wf_trace_summary_t *out,
                        uint32_t *scratch_r2d, uint32_t *scratch_inter, uint32_t *scratch_f2l) {
    if (!a || !out) return;
    memset(out, 0, sizeof(*out));
    out->workload = a->workload;
    out->active_duration_us = (uint32_t)(a->wl_end_us - a->wl_start_us);
    out->started_refreshes = a->started_refreshes;
    out->submitted_refreshes = a->submitted_refreshes;
    out->completed_refreshes = a->completed_refreshes;
    out->failed_refreshes = a->failed_refreshes;
    out->full_refreshes = a->full_refreshes;
    out->partial_refreshes = a->partial_refreshes;
    out->y0_flush_count = a->y0_flush_count;
    out->total_bands = a->total_bands;
    out->total_pixels = a->total_pixels;
    out->dropped_records = a->dropped_records;
    out->overwritten_records = a->overwritten_records;
    out->timeout_count = a->timeout_count;
    out->target_misses = a->target_misses;
    out->band_truncated = a->band_truncated;

    if (out->active_duration_us > 0) {
        out->tagged_fps = ((double)a->completed_refreshes * 1000000.0) / (double)out->active_duration_us;
    }
    out->te_samples = a->te_samples;
    out->te_avg_us = (a->te_samples > 0) ? (uint32_t)(a->te_sum_us / a->te_samples) : 0;
    out->te_min_us = (a->te_samples > 0) ? a->te_min_us : 0;
    out->te_max_us = a->te_max_us;
    out->te_gaps = a->te_gaps;
    out->te_wake_gaps = a->te_wake_gaps;
    out->phase_min_us = 0xFFFFFFFFu;

    size_t r2d_n = 0;
    uint64_t res_sum = 0;
    for (size_t i = 0; i < a->record_cnt; i++) {
        const wf_refresh_rec_t *r = &a->records[i];
        out->te_wait_sum_us += r->te_wait_us;
        out->queue_sum_us += r->queue_us;
        out->dma_span_sum_us += r->dma_sum_us;
        out->buf_wait_sum_us += r->buf_wait_us;
        if (r->worst_band_gap_us > out->worst_gap_us) out->worst_gap_us = r->worst_band_gap_us;
        if (r->has_first_tx) {
            if (r->launch_phase_us < out->phase_min_us) out->phase_min_us = r->launch_phase_us;
            if (r->launch_phase_us > out->phase_max_us) out->phase_max_us = r->launch_phase_us;
        }
        if (r->completed) {
            uint32_t r2d = (uint32_t)(r->final_done_us - r->render_start_us);
            uint32_t f2l = r->has_first_tx ? (uint32_t)(r->final_done_us - r->first_tx_start_us) : r2d;
            if (scratch_r2d) scratch_r2d[r2d_n] = r2d;
            if (scratch_f2l) scratch_f2l[r2d_n] = f2l;
            r2d_n++;
            uint32_t overhead = r->te_wait_us + r->buf_wait_us + r->queue_us;
            uint32_t est = (r->handler_dt_us > overhead) ? (r->handler_dt_us - overhead) : 0;
            res_sum += est;
        }
    }
    if (out->phase_min_us == 0xFFFFFFFFu) out->phase_min_us = 0;
    if (r2d_n > 0) {
        out->handler_res_avg_us = (uint32_t)(res_sum / r2d_n);
        if (scratch_r2d) {
            calc_pcts(scratch_r2d, r2d_n, &out->r2d_p50_us, &out->r2d_p95_us, &out->r2d_p99_us, &out->r2d_max_us);
        }
        if (scratch_f2l) {
            uint32_t dummy_p99 = 0;
            calc_pcts(scratch_f2l, r2d_n, &out->f2l_p50_us, &out->f2l_p95_us, &dummy_p99, &out->f2l_max_us);
        }
    }
    if (scratch_inter && a->inter_done_us && a->inter_done_cnt > 0) {
        memcpy(scratch_inter, a->inter_done_us, a->inter_done_cnt * sizeof(uint32_t));
        calc_pcts(scratch_inter, a->inter_done_cnt, &out->inter_p50_us, &out->inter_p95_us, &out->inter_p99_us, &out->inter_max_us);
    }
}

const char *wf_workload_name(wf_workload_t wl) {
    switch (wl) {
        case WF_WL_IDLE:   return "idle";
        case WF_WL_SWEEP:  return "sweep";
        case WF_WL_LOWER:  return "lower";
        case WF_WL_MULTI:  return "multi";
        case WF_WL_PREP30: return "prep30";
        case WF_WL_PREP60: return "prep60";
        default:           return "none";
    }
}
