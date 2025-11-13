#ifndef FFT_PROCESSOR_H
#define FFT_PROCESSOR_H

#include <stdint.h>
#include "system_config.h"

#ifdef __cplusplus
extern "C" { 
#endif

// Initialize FFT structures / twiddle factors
int fft_init(void);

// Execute real FFT on 'input' (length FFT_SIZE) into magnitude spectrum (length FFT_SIZE/2)
// Input is time-domain windowed samples.
int fft_execute(const sample_t *input, float *mag_out);

#ifdef __cplusplus
}
#endif

#endif // FFT_PROCESSOR_H
