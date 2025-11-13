#ifndef ADC_ACQUIRE_H
#define ADC_ACQUIRE_H

#include <stdint.h>
#include <stdbool.h>
#include "system_config.h"

// Dual-wavelength acquisition manager for interleaved RED / IR sampling.
// Assumes LED modulation state machine provides which LED is active each sample period.

typedef struct {
    // Running DC estimation (IIR)
    float dc_red;
    float dc_ir;
    float dc_alpha; // smoothing factor for DC tracking
    // Accumulate window for AC metrics
    float sumsq_red;
    float sumsq_ir;
    uint32_t count_red;
    uint32_t count_ir;
    // Output ready flag
    bool window_ready;
    float ac_rms_red;
    float ac_rms_ir;
    float dc_snapshot_red;
    float dc_snapshot_ir;
    uint32_t target_samples_per_led; // per window per wavelength
} adc_acq_ctx_t;

void adc_acq_init(adc_acq_ctx_t *ctx, float dc_alpha, uint32_t target_samples_per_led);
// Feed one raw sample with an indicator of active wavelength
void adc_acq_feed(adc_acq_ctx_t *ctx, float sample, bool red_active, bool ir_active);
// Returns true if a full dual-wavelength window is ready (and resets accumulators)
bool adc_acq_poll_window(adc_acq_ctx_t *ctx, float *ac_rms_red, float *dc_red, float *ac_rms_ir, float *dc_ir);

#endif // ADC_ACQUIRE_H
