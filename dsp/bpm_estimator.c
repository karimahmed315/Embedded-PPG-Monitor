#include "bpm_estimator.h"
#include <math.h>

void bpm_estimator_init(bpm_estimator_t *ctx, float alpha) {
    ctx->last_bpm = 0.0f;
    ctx->smooth_alpha = alpha;
    ctx->last_confidence = 0.0f;
}

float bpm_estimator_process(bpm_estimator_t *ctx, const float *mag, float *confidence_out) {
    // Compute noise floor: median or simple average of band.
    // For simplicity use average excluding max candidate.
    float max_val = 0.f; 
    uint32_t max_bin = 0;
    float sum = 0.f; 
    uint32_t count = 0;
    uint32_t start = BIN_MIN;
    uint32_t end   = BIN_MAX;
    if(end >= (FFT_SIZE/2)) end = (FFT_SIZE/2)-1;

    for(uint32_t b=start; b<=end; b++) {
        float v = mag[b];
        if(v > max_val) { max_val = v; max_bin = b; }
        sum += v; count++;
    }
    float avg = (count>0)? (sum / (float)count) : 1.0f;
    float confidence = 0.f;
    if(avg > 0.f) confidence = (max_val / avg) / 8.0f; // Normalize by heuristic factor
    if(confidence > 1.f) confidence = 1.f;

    float freq_peak_hz = ((float)max_bin * (float)SAMPLE_RATE_HZ) / (float)FFT_SIZE;
    float bpm = freq_peak_hz * 60.0f;

    // Basic validity checks
    if(max_val < 1e-6f || bpm < BPM_MIN || bpm > BPM_MAX) {
        // degrade confidence and keep last
        confidence *= 0.3f;
        bpm = ctx->last_bpm; // hold
    }

    if(ctx->last_bpm <= 0.f) {
        ctx->last_bpm = bpm;
    } else {
        ctx->last_bpm = ctx->smooth_alpha * ctx->last_bpm + (1.f - ctx->smooth_alpha) * bpm;
    }
    ctx->last_confidence = confidence;
    if(confidence_out) *confidence_out = confidence;
    return ctx->last_bpm;
}
