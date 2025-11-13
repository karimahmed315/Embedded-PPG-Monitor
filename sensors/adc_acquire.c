#include "adc_acquire.h"
#include <math.h>

void adc_acq_init(adc_acq_ctx_t *ctx, float dc_alpha, uint32_t target_samples_per_led) {
    ctx->dc_red = 0.f; ctx->dc_ir = 0.f;
    ctx->dc_alpha = dc_alpha;
    ctx->sumsq_red = ctx->sumsq_ir = 0.f;
    ctx->count_red = ctx->count_ir = 0;
    ctx->window_ready = false;
    ctx->ac_rms_red = ctx->ac_rms_ir = 0.f;
    ctx->dc_snapshot_red = ctx->dc_snapshot_ir = 0.f;
    ctx->target_samples_per_led = target_samples_per_led;
}

void adc_acq_feed(adc_acq_ctx_t *ctx, float sample, bool red_active, bool ir_active) {
    if(red_active) {
        if(ctx->dc_red == 0.f) ctx->dc_red = sample;
        ctx->dc_red = ctx->dc_alpha * ctx->dc_red + (1.f - ctx->dc_alpha) * sample;
        float ac = sample - ctx->dc_red;
        ctx->sumsq_red += ac * ac;
        ctx->count_red++;
    } else if(ir_active) {
        if(ctx->dc_ir == 0.f) ctx->dc_ir = sample;
        ctx->dc_ir = ctx->dc_alpha * ctx->dc_ir + (1.f - ctx->dc_alpha) * sample;
        float ac = sample - ctx->dc_ir;
        ctx->sumsq_ir += ac * ac;
        ctx->count_ir++;
    }

    if(ctx->count_red >= ctx->target_samples_per_led && ctx->count_ir >= ctx->target_samples_per_led) {
        // finalize window
        ctx->ac_rms_red = (ctx->count_red > 0) ? sqrtf(ctx->sumsq_red / (float)ctx->count_red) : 0.f;
        ctx->ac_rms_ir  = (ctx->count_ir > 0) ? sqrtf(ctx->sumsq_ir  / (float)ctx->count_ir ) : 0.f;
        ctx->dc_snapshot_red = ctx->dc_red;
        ctx->dc_snapshot_ir  = ctx->dc_ir;
        ctx->window_ready = true;
        // reset accumulators for next window
        ctx->sumsq_red = ctx->sumsq_ir = 0.f;
        ctx->count_red = ctx->count_ir = 0;
    }
}

bool adc_acq_poll_window(adc_acq_ctx_t *ctx, float *ac_rms_red, float *dc_red, float *ac_rms_ir, float *dc_ir) {
    if(!ctx->window_ready) return false;
    ctx->window_ready = false;
    if(ac_rms_red) *ac_rms_red = ctx->ac_rms_red;
    if(ac_rms_ir)  *ac_rms_ir  = ctx->ac_rms_ir;
    if(dc_red) *dc_red = ctx->dc_snapshot_red;
    if(dc_ir)  *dc_ir  = ctx->dc_snapshot_ir;
    return true;
}
