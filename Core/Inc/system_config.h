#ifndef SYSTEM_CONFIG_H
#define SYSTEM_CONFIG_H

// -----------------------------------------------------------------------------
// System Configuration (adjust to actual hardware)
// -----------------------------------------------------------------------------

#define SAMPLE_RATE_HZ      256u          // ADC sampling frequency
#define FFT_SIZE            512u          // Must be power of two
#define FRAME_ADVANCE       (FFT_SIZE/2)  // 50% overlap
#define BPM_MIN             40u
#define BPM_MAX             180u
#define BPM_SMOOTH_ALPHA_Q15  27853       // ~0.85 in Q15 (0..32767)

// Optional: define USE_CMSIS_DSP when integrating with STM32Cube + CMSIS
// #define USE_CMSIS_DSP

// Fixed-point selection (if no FPU)
// #define USE_FIXED_POINT

// Floating point fallback assumed if neither macro defined.

#ifdef USE_FIXED_POINT
#include <stdint.h>
typedef int16_t sample_t;   // Q15 input sample
#else
#include <stdint.h>
typedef float sample_t;     // floating point path
#endif

// Frequency band conversion helpers
#define HZ_TO_BIN(f)   ((uint32_t)(( (f) * (float)FFT_SIZE ) / (float)SAMPLE_RATE_HZ))

// Heart rate (BPM) to Hz
#define BPM_TO_HZ(bpm) ((float)(bpm)/60.0f)

// Peak search bounds (bins)
#define BIN_MIN   HZ_TO_BIN(BPM_TO_HZ(BPM_MIN))
#define BIN_MAX   HZ_TO_BIN(BPM_TO_HZ(BPM_MAX))

// Safety guard
#if BIN_MIN < 1
#undef BIN_MIN
#define BIN_MIN 1
#endif

#endif // SYSTEM_CONFIG_H
