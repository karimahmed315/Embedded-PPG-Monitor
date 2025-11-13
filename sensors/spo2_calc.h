#ifndef SPO2_CALC_H
#define SPO2_CALC_H

#include <stdint.h>
#include <stdbool.h>

// SpO2 calculation using ratio-of-ratios:
// R = (AC_red/DC_red) / (AC_ir/DC_ir)
// SpO2 ≈ A - B * R  (empirical; constants device/calibration-specific)

typedef struct {
    float a_coeff; // e.g., 110.0f
    float b_coeff; // e.g., 25.0f
    float last_spo2;
    float smooth_alpha; // smoothing coefficient 0..1
} spo2_ctx_t;

void spo2_init(spo2_ctx_t *ctx, float a_coeff, float b_coeff, float smooth_alpha);
// Provide per-window DC (means) and AC (RMS or peak) components.
// Returns smoothed SpO2 (0..100). If invalid derivation (division issues) returns last value.
float spo2_process(spo2_ctx_t *ctx, float ac_red, float dc_red, float ac_ir, float dc_ir, float *ratio_R_out);

#endif // SPO2_CALC_H
