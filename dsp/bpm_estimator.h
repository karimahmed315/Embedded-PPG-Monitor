#ifndef BPM_ESTIMATOR_H
#define BPM_ESTIMATOR_H

#include <stdint.h>
#include "system_config.h"

#ifdef __cplusplus
extern "C" { 
#endif

typedef struct {
    float last_bpm;
    float smooth_alpha; // 0..1
    float last_confidence;
} bpm_estimator_t;

void bpm_estimator_init(bpm_estimator_t *ctx, float alpha);
// Returns BPM (smoothed) and writes confidence (0..1) if not NULL.
float bpm_estimator_process(bpm_estimator_t *ctx, const float *mag, float *confidence_out);

#ifdef __cplusplus
}
#endif

#endif // BPM_ESTIMATOR_H
