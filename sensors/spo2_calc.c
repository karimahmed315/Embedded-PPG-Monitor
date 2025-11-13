#include "spo2_calc.h"
#include <math.h>

void spo2_init(spo2_ctx_t *ctx, float a_coeff, float b_coeff, float smooth_alpha) {
    ctx->a_coeff = a_coeff;
    ctx->b_coeff = b_coeff;
    ctx->smooth_alpha = smooth_alpha;
    ctx->last_spo2 = 0.0f;
}

float spo2_process(spo2_ctx_t *ctx, float ac_red, float dc_red, float ac_ir, float dc_ir, float *ratio_R_out) {
    if(dc_red <= 0.f || dc_ir <= 0.f || ac_red <= 0.f || ac_ir <= 0.f) {
        if(ratio_R_out) *ratio_R_out = 0.f;
        return ctx->last_spo2;
    }
    float ratio_ac_dc_red = ac_red / dc_red;
    float ratio_ac_dc_ir  = ac_ir / dc_ir;
    if(ratio_ac_dc_ir <= 0.f) {
        if(ratio_R_out) *ratio_R_out = 0.f;
        return ctx->last_spo2;
    }
    float R = ratio_ac_dc_red / ratio_ac_dc_ir;
    float spo2 = ctx->a_coeff - ctx->b_coeff * R; // linear approximation
    if(spo2 > 100.f) spo2 = 100.f;
    if(spo2 < 0.f) spo2 = 0.f;

    if(ctx->last_spo2 <= 0.f) ctx->last_spo2 = spo2;
    else ctx->last_spo2 = ctx->smooth_alpha * ctx->last_spo2 + (1.f - ctx->smooth_alpha) * spo2;

    if(ratio_R_out) *ratio_R_out = R;
    return ctx->last_spo2;
}
