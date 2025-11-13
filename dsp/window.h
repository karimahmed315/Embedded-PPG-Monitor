#ifndef WINDOW_H
#define WINDOW_H

#include <stddef.h>
#include "system_config.h"

void window_init_hann(sample_t *coeffs, size_t n);
float window_rms_correction_hann(size_t n);

#endif // WINDOW_H
