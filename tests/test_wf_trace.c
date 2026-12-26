#include "../main/wf_frame_trace.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    wf_refresh_rec_t recs[16];
    wf_band_rec_t bands[16];
    uint32_t inter[16];
    wf_trace_acct_t acct;
    wf_trace_acct_init(&acct, recs, inter, 16, bands, 16);

    // 1. Multi-slice full frame (8 bands, completion arrives AFTER render_end)
    wf_trace_acct_begin(&acct, WF_WL_SWEEP, 1000);
    uint32_t r1 = wf_trace_on_render_start(&acct, 1100);
    assert(r1 == 1);
    for (int b = 0; b < 8; b++) {
        int16_t y1 = (int16_t)(b * 64);
        int16_t y2 = (y1 + 63 >= 502) ? 501 : (y1 + 63);
        uint32_t sub_us = (uint32_t)(1700 + b * 200);
        wf_trace_on_band_submit(&acct, r1, (uint16_t)b, (int8_t)(b & 1), 0, y1, 409, y2,
                                (b == 7), true, (b == 0) ? 500 : 0,
                                10, 10, 1150,
                                0, 100, sub_us + 50, sub_us);
        if (b > 0) {
            wf_trace_on_tx_result(&acct, r1, (uint16_t)(b - 1), true, false, true, false, sub_us + 250, 1200);
        }
    }
    wf_trace_on_render_end(&acct, r1, 4000);
    // Handler returned; final band still in flight -> completed_refreshes must still be 0
    assert(acct.completed_refreshes == 0);
    wf_trace_on_tx_result(&acct, r1, 7, true, true, true, false, 5600, 1200);
    assert(acct.completed_refreshes == 1);
    assert(acct.full_refreshes == 1);
    assert(acct.partial_refreshes == 0);
    assert(acct.y0_flush_count == 1);
    assert(acct.band_cnt == 8);
    assert(bands[0].refresh_id == r1 && bands[0].band_idx == 0 && bands[0].buf_id == 0);
    assert(bands[0].tx_start_us == 1750);
    assert(bands[7].tx_end_us == 5600);

    // 2. Nonzero first row partial update -> must NOT count as full_screen
    uint32_t r2 = wf_trace_on_render_start(&acct, 10000);
    wf_trace_on_band_submit(&acct, r2, 0, 0, 0, 360, 409, 440, true, true, 0,
                            11, 11, 9900, 0, 40, 10540, 10500);
    wf_trace_on_tx_result(&acct, r2, 0, true, true, true, false, 11800, 1100);
    assert(acct.completed_refreshes == 2);
    assert(acct.full_refreshes == 1);
    assert(acct.partial_refreshes == 1);

    // 3. Repeated y==0 in multi-area refresh (2 bands both touching y==0) -> y0_flush_count=3, completed_refreshes=3
    uint32_t r3 = wf_trace_on_render_start(&acct, 20000);
    wf_trace_on_band_submit(&acct, r3, 0, 0, 0, 0, 199, 49, false, true, 100,
                            12, 12, 19800, 0, 20, 20220, 20200);
    wf_trace_on_band_submit(&acct, r3, 1, 1, 200, 0, 409, 49, true, true, 0,
                            12, 12, 19800, 0, 20, 20420, 20400);
    wf_trace_on_tx_result(&acct, r3, 0, true, false, true, false, 20600, 300);
    wf_trace_on_tx_result(&acct, r3, 1, true, true, true, false, 20900, 300);
    assert(acct.y0_flush_count == 3);
    assert(acct.completed_refreshes == 3);

    // 4. Timeout / error on r4 -> failed_refreshes=1, timeout_count=1, completed_refreshes stays 3
    uint32_t r4 = wf_trace_on_render_start(&acct, 30000);
    wf_trace_on_band_submit(&acct, r4, 0, 0, 0, 0, 409, 63, true, true, 0,
                            13, 13, 29800, 0, 20, 30220, 30200);
    wf_trace_on_tx_result(&acct, r4, 0, true, true, false, true, 80200, 0);
    assert(acct.failed_refreshes == 1);
    assert(acct.timeout_count == 1);
    assert(acct.completed_refreshes == 3);

    // 5. 32-bit timestamp wrap (0xFFFFFF00 -> 0x00001000 = 4352 us)
    uint32_t r5 = wf_trace_on_render_start(&acct, 0xFFFFFF00u);
    wf_trace_on_band_submit(&acct, r5, 0, 0, 0, 100, 409, 163, true, true, 0,
                            14, 14, 0xFFFFFE00u, 0, 20, 0xFFFFFFA0u, 0xFFFFFF80u);
    wf_trace_on_tx_result(&acct, r5, 0, true, true, true, false, 0x00001000u, 1100);
    assert(acct.completed_refreshes == 4);
    assert((uint32_t)(recs[4].final_done_us - recs[4].render_start_us) == 0x1100u);

    // 6. Dropped record when capacity (16) exceeded
    for (int i = 0; i < 14; i++) {
        uint32_t ri = wf_trace_on_render_start(&acct, (uint32_t)(40000 + i * 100));
        wf_trace_on_band_submit(&acct, ri, 0, 0, 0, 0, 10, 10, true, true, 0,
                                15, 15, 39900, 0, 10, (uint32_t)(40020 + i * 100), (uint32_t)(40010 + i * 100));
    }
    assert(acct.dropped_records == 3);
    assert(acct.band_cnt == 16);
    assert(acct.band_truncated > 0);

    wf_trace_acct_end(&acct, 50000);
    wf_trace_summary_t sum;
    uint32_t sr2d[16], sint[16], sf2l[16];
    wf_trace_summarize(&acct, &sum, sr2d, sint, sf2l);
    assert(sum.completed_refreshes == 4);
    assert(sum.failed_refreshes == 1);
    assert(sum.timeout_count == 1);
    assert(sum.dropped_records == 3);
    assert(sum.f2l_p50_us > 0);
    assert(sum.band_truncated > 0);

    printf("PASS: M1 synthetic frame & band accounting tests (f2l_p50=%lu us, worst_gap=%lu us, band_trunc=%lu)\n",
           (unsigned long)sum.f2l_p50_us, (unsigned long)sum.worst_gap_us, (unsigned long)sum.band_truncated);
    return 0;
}
