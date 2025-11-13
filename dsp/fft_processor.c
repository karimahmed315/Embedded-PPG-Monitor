#include "fft_processor.h"
#include <math.h>
#include <string.h>

#ifdef USE_CMSIS_DSP
#include "arm_math.h"
#include "arm_const_structs.h"
#endif

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Simple in-place radix-2 Cooley-Tukey (float path) fallback for educational purposes.
// Not optimized; replace with CMSIS-DSP for production.

static int initialized = 0;

#ifdef USE_CMSIS_DSP
static arm_rfft_fast_instance_f32 rfft_inst;
#endif

int fft_init(void) {
#ifdef USE_CMSIS_DSP
    if(arm_rfft_fast_init_f32(&rfft_inst, FFT_SIZE) != ARM_MATH_SUCCESS) return -1;
#endif
    initialized = 1;
    return 0;
}

static void bit_reverse(float *re, float *im, unsigned n) {
    unsigned j = 0;
    for(unsigned i=0;i<n;i++) {
        if(i<j) {
            float tr = re[j]; re[j]=re[i]; re[i]=tr;
            float ti = im[j]; im[j]=im[i]; im[i]=ti;
        }
        unsigned m = n >> 1;
        while(m>=1 && j>=m) { j -= m; m >>= 1; }
        j += m;
    }
}

static void fallback_fft_real(const sample_t *input, float *mag_out) {
    // Copy real input into complex arrays
    static float re[FFT_SIZE];
    static float im[FFT_SIZE];
    for(unsigned i=0;i<FFT_SIZE;i++) {
#ifdef USE_FIXED_POINT
        re[i] = (float)input[i] / 32768.0f;
#else
        re[i] = (float)input[i];
#endif
        im[i] = 0.0f;
    }
    bit_reverse(re, im, FFT_SIZE);
    for(unsigned len=2; len<=FFT_SIZE; len <<=1) {
        float ang = -2.0f * (float)M_PI / (float)len;
        float wlen_re = cosf(ang);
        float wlen_im = sinf(ang);
        for(unsigned i=0;i<FFT_SIZE;i+=len) {
            float wr=1.0f, wi=0.0f;
            for(unsigned j=0;j<len/2;j++) {
                unsigned i0 = i+j;
                unsigned i1 = i+j+len/2;
                float ur = re[i0];
                float ui = im[i0];
                float vr = re[i1]*wr - im[i1]*wi;
                float vi = re[i1]*wi + im[i1]*wr;
                re[i0] = ur + vr;
                im[i0] = ui + vi;
                re[i1] = ur - vr;
                im[i1] = ui - vi;
                // update twiddle
                float nwr = wr * wlen_re - wi * wlen_im;
                float nwi = wr * wlen_im + wi * wlen_re;
                wr = nwr; wi = nwi;
            }
        }
    }
    // Compute magnitude for first N/2 bins (real signal)
    for(unsigned k=0;k<FFT_SIZE/2;k++) {
        float mr = re[k];
        float mi = im[k];
        mag_out[k] = sqrtf(mr*mr + mi*mi);
    }
}

int fft_execute(const sample_t *input, float *mag_out) {
    if(!initialized) return -1;
#ifdef USE_CMSIS_DSP
    static float tmp[FFT_SIZE];
    memcpy(tmp, input, sizeof(sample_t)*FFT_SIZE);
#ifdef USE_FIXED_POINT
    for(unsigned i=0;i<FFT_SIZE;i++) tmp[i] = (float)((int16_t)tmp[i]) / 32768.0f;
#endif
    arm_rfft_fast_f32(&rfft_inst, tmp, tmp, 0);
    // Convert complex packed output into magnitude.
    mag_out[0] = fabsf(tmp[0]); // DC
    for(unsigned k=1;k<FFT_SIZE/2;k++) {
        float re_part = tmp[2*k];
        float im_part = tmp[2*k+1];
        mag_out[k] = sqrtf(re_part*re_part + im_part*im_part);
    }
#else
    fallback_fft_real(input, mag_out);
#endif
    return 0;
}
