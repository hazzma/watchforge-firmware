#ifndef WF_FRAME_TRACE_H
#define WF_FRAME_TRACE_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifndef WF_FRAME_TRACE
#define WF_FRAME_TRACE 0
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define WF_TRACE_MAX_RECORDS 512
#define WF_BAND_TRACE_CAP    512

typedef enum {
    WF_WL_NONE = 0,
    WF_WL_IDLE,
    WF_WL_SWEEP,
    WF_WL_LOWER,
    WF_WL_MULTI,
    WF_WL_PREP30,
    WF_WL_PREP60
} wf_workload_t;

typedef struct {
    uint32_t refresh_id;
    uint16_t band_idx;
    int16_t  x1, y1, x2, y2;
    int8_t   buf_id;
    uint32_t target_te_seq;
    uint32_t te_seq_at_launch;
    uint32_t te_ts_at_launch;
    uint32_t submit_us;
    uint32_t tx_start_us;
    uint32_t tx_end_us;
    uint32_t te_wait_us;
    uint32_t inter_band_gap_us;
    uint8_t  te_wait_ret;
    bool     late_start;
} wf_band_rec_t;

typedef struct {
    uint32_t refresh_id;
    uint32_t render_start_us;
    uint32_t first_tx_start_us;
    uint32_t last_submit_us;
    uint32_t final_done_us;
    uint32_t handler_dt_us;
    uint32_t te_wait_us;
    uint32_t buf_wait_us;
    uint32_t queue_us;
    uint32_t dma_sum_us;
    uint32_t launch_phase_us;
    uint32_t worst_band_gap_us;
    uint32_t prev_band_done_us;
    uint32_t pixels;
    uint16_t bands;
    int16_t  first_y;
    int16_t  last_y;
    uint8_t  te_wait_ret;
    bool     has_first_tx;
    bool     has_prev_band_done;
    bool     is_full;
    bool     submitted;
    bool     completed;
    bool     has_error;
} wf_refresh_rec_t;

typedef struct {
    wf_workload_t workload;
    bool     active;
    uint32_t wl_start_us;
    uint32_t wl_end_us;

    uint32_t next_refresh_id;
    uint32_t cur_refresh_id;
    uint16_t cur_band_idx;
    bool     cur_has_active;

    uint32_t started_refreshes;
    uint32_t submitted_refreshes;
    uint32_t completed_refreshes;
    uint32_t failed_refreshes;
    uint32_t partial_refreshes;
    uint32_t full_refreshes;
    uint32_t y0_flush_count;

    uint32_t total_bands;
    uint64_t total_pixels;
    uint32_t dropped_records;
    uint32_t overwritten_records;
    uint32_t timeout_count;
    uint32_t target_misses;

    // TE tracking (sampled in task context from ISR seq/ts)
    uint32_t last_te_seq;
    uint32_t last_te_ts_us;
    uint32_t te_samples;
    uint32_t te_min_us;
    uint32_t te_max_us;
    uint64_t te_sum_us;
    uint32_t te_gaps;
    uint32_t te_wake_gaps;
    uint32_t te_stale_count;

    // Inter-completion spacing
    uint32_t prev_done_us;
    bool     has_prev_done;
    uint32_t inter_done_cnt;

    wf_refresh_rec_t *records;
    size_t   record_cap;
    size_t   record_cnt;
    uint32_t *inter_done_us;

    wf_band_rec_t *bands;
    size_t   band_cap;
    size_t   band_cnt;
    uint32_t band_truncated;
} wf_trace_acct_t;

typedef struct {
    wf_workload_t workload;
    uint32_t active_duration_us;
    uint32_t started_refreshes;
    uint32_t submitted_refreshes;
    uint32_t completed_refreshes;
    uint32_t failed_refreshes;
    uint32_t full_refreshes;
    uint32_t partial_refreshes;
    uint32_t y0_flush_count;
    uint32_t total_bands;
    uint64_t total_pixels;
    uint32_t dropped_records;
    uint32_t overwritten_records;
    uint32_t timeout_count;
    uint32_t target_misses;
    uint32_t band_truncated;

    double   tagged_fps;
    uint32_t te_samples;
    uint32_t te_avg_us;
    uint32_t te_min_us;
    uint32_t te_max_us;
    uint32_t te_gaps;
    uint32_t te_wake_gaps;

    uint32_t inter_p50_us, inter_p95_us, inter_p99_us, inter_max_us;
    uint32_t r2d_p50_us, r2d_p95_us, r2d_p99_us, r2d_max_us;
    uint32_t f2l_p50_us, f2l_p95_us, f2l_max_us; // First pixel tx start -> final SPI done
    uint32_t worst_gap_us;
    uint32_t phase_min_us, phase_max_us;
    uint32_t te_wait_sum_us, queue_sum_us, dma_span_sum_us, buf_wait_sum_us;
    uint32_t handler_res_avg_us;
} wf_trace_summary_t;

void wf_trace_acct_init(wf_trace_acct_t *a, wf_refresh_rec_t *rec_buf, uint32_t *inter_buf, size_t cap,
                        wf_band_rec_t *band_buf, size_t band_cap);
void wf_trace_acct_begin(wf_trace_acct_t *a, wf_workload_t wl, uint32_t now_us);
void wf_trace_acct_end(wf_trace_acct_t *a, uint32_t now_us);

uint32_t wf_trace_on_render_start(wf_trace_acct_t *a, uint32_t now_us);
void wf_trace_on_band_submit(wf_trace_acct_t *a, uint32_t refresh_id, uint16_t band_idx, int8_t buf_id,
                              int16_t x1, int16_t y1, int16_t x2, int16_t y2,
                              bool is_last_band, bool te_ret, uint32_t te_wait_us,
                              uint32_t target_te_seq, uint32_t te_seq_launch, uint32_t te_ts_launch,
                              uint32_t buf_wait_us, uint32_t queue_us, uint32_t tx_start_us, uint32_t submit_us);
void wf_trace_on_tx_result(wf_trace_acct_t *a, uint32_t refresh_id, uint16_t band_idx,
                           bool is_last_chunk, bool is_last_band,
                           bool ok, bool is_timeout, uint32_t done_us, uint32_t dma_dur_us);
void wf_trace_on_render_end(wf_trace_acct_t *a, uint32_t refresh_id, uint32_t handler_dt_us);
void wf_trace_on_te_sample(wf_trace_acct_t *a, uint32_t te_seq, uint32_t te_ts_us);

void wf_trace_summarize(const wf_trace_acct_t *a, wf_trace_summary_t *out,
                        uint32_t *scratch_r2d, uint32_t *scratch_inter, uint32_t *scratch_f2l);
const char *wf_workload_name(wf_workload_t wl);

#ifdef __cplusplus
}
#endif

#endif // WF_FRAME_TRACE_H
