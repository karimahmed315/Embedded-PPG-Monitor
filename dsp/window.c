#include "window.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void window_init_hann(sample_t *coeffs, size_t n) {
    for(size_t i=0;i<n;i++) {
#ifdef USE_FIXED_POINT
        float w = 0.5f - 0.5f * cosf(2.0f * (float)M_PI * (float)i / (float)(n-1));
        int16_t q = (int16_t)(w * 32767.0f + 0.5f);
        coeffs[i] = q;
#else
        coeffs[i] = (sample_t)(0.5f - 0.5f * cosf(2.0f * (float)M_PI * (float)i / (float)(n-1)));
#endif
    }
}

float window_rms_correction_hann(size_t n) {
    // RMS of Hann window is sqrt(3/8) ~0.612372; correction is 1 / RMS
    (void)n; // independent of length
    return 1.6329931618554521f; // 1 / sqrt(3/8)
}
