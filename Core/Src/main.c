#include <stdio.h>
#include <string.h>
#include <math.h>
#include "system_config.h"
#include "fft_processor.h"
#include "window.h"
#include "bpm_estimator.h"
#include "sensors/led_modulation.h"
#include "sensors/adc_acquire.h"
#include "sensors/spo2_calc.h"
#include "comm/rs485.h"

// NOTE: Extended simulation includes dual-wavelength (RED/IR) time-division sampling
// and SpO2 ratio-of-ratios estimation in addition to BPM (FFT based) for RED channel.

// NOTE: This file provides a hardware abstraction skeleton. Integrate with
// STM32Cube-generated code (SystemClock_Config, MX_DMA_Init, MX_ADCx_Init, etc.)
// by merging the processing portions into the main loop or DMA callbacks.

static sample_t sample_buffer[FFT_SIZE];
static sample_t window_coeffs[FFT_SIZE];
static float    mag_buffer[FFT_SIZE/2];
static bpm_estimator_t bpm_ctx;
static led_mod_ctx_t led_ctx;
static adc_acq_ctx_t acq_ctx;
static spo2_ctx_t    spo2_ctx;

// RS485 frame buffer (host simulation prints hex)
static uint8_t rs485_payload[32];
static uint8_t rs485_frame[40];

static void acquire_frame_simulated(sample_t *dst, unsigned n) {
    // Simulated dual-wavelength photoplethysmogram with different AC amplitudes
    static float t = 0.f;
    for(unsigned i=0;i<n;i++) {
        led_mod_step(&led_ctx); // advance modulation state per sample interval (simplified)
        float bpm_hz = 1.2f; // 72 BPM fundamental
        float base_wave = sinf(2.0f * (float)M_PI * bpm_hz * t)
                        + 0.2f * sinf(2.0f * (float)M_PI * 2.0f * bpm_hz * t);
        float noise = 0.05f * ((float)rand()/RAND_MAX - 0.5f);
        float red_scale = 0.9f;  // relative AC magnitude
        float ir_scale  = 0.7f;  // relative AC magnitude (different absorption)
        float sample = 0.f;
        if(led_mod_red_active(&led_ctx)) sample = red_scale * base_wave + noise + 1.2f; // add DC offset
        else if(led_mod_ir_active(&led_ctx)) sample = ir_scale * base_wave + noise + 1.0f;
        else sample = 0.0f; // dark gap
        t += 1.0f / (float)SAMPLE_RATE_HZ;
#ifdef USE_FIXED_POINT
        int16_t q = (int16_t)(sample * 12000.0f);
        dst[i] = q;
#else
        dst[i] = sample;
#endif
        // Feed acquisition (convert to float for processing path)
#ifdef USE_FIXED_POINT
        float f_sample = (float)dst[i] / 32768.0f;
#else
        float f_sample = dst[i];
#endif
        adc_acq_feed(&acq_ctx, f_sample, led_mod_red_active(&led_ctx), led_mod_ir_active(&led_ctx));
    }
}

int main(void) {
    // Hardware init would occur here on target STM32
    // SystemClock_Config(); MX_GPIO_Init(); MX_DMA_Init(); MX_ADC1_Init(); MX_TIMx_Init(); etc.

    if(fft_init() != 0) {
        printf("FFT init failed\n");
        return -1;
    }
        window_init_hann(window_coeffs, FFT_SIZE);
        bpm_estimator_init(&bpm_ctx, 0.85f);
        led_mod_init(&led_ctx, 4, 4, 2); // example tick counts per wavelength
        adc_acq_init(&acq_ctx, 0.995f, 50); // slow DC tracking, 50 samples per LED window
        spo2_init(&spo2_ctx, 110.0f, 25.0f, 0.9f); // placeholder coefficients

    printf("Embedded-PPG-Monitor Simulation Start (FFT_SIZE=%u, Fs=%u)\n", FFT_SIZE, SAMPLE_RATE_HZ);

    while(1) {
        acquire_frame_simulated(sample_buffer, FFT_SIZE);
        // Apply window
        for(unsigned i=0;i<FFT_SIZE;i++) {
#ifdef USE_FIXED_POINT
            // (Q15 * Q15) -> Q30 -> shift back
            int32_t prod = (int32_t)sample_buffer[i] * (int32_t)window_coeffs[i];
            sample_buffer[i] = (int16_t)(prod >> 15);
#else
            sample_buffer[i] = sample_buffer[i] * window_coeffs[i];
#endif
        }
                if(fft_execute(sample_buffer, mag_buffer) != 0) {
                        printf("FFT exec error\n");
                        break;
                }
                float confidence;
                float bpm = bpm_estimator_process(&bpm_ctx, mag_buffer, &confidence);

                // Check if SpO2 window ready
                float ac_r_red, dc_red, ac_r_ir, dc_ir, spo2=0.f, R_ratio=0.f;
                if(adc_acq_poll_window(&acq_ctx, &ac_r_red, &dc_red, &ac_r_ir, &dc_ir)) {
                        spo2 = spo2_process(&spo2_ctx, ac_r_red, dc_red, ac_r_ir, dc_ir, &R_ratio);
                        size_t pay_len = rs485_encode_telemetry(bpm, spo2, confidence, rs485_payload);
                        size_t frame_len = rs485_build_frame(rs485_payload, pay_len, rs485_frame);
                        printf("BPM=%.2f Conf=%.2f SpO2=%.1f%% R=%.3f RS485[", bpm, confidence, spo2, R_ratio);
                        for(size_t bi=0; bi<frame_len; ++bi) printf("%02X", rs485_frame[bi]);
                        printf("]\n");
                } else {
                        printf("BPM=%.2f Conf=%.2f (SpO2 pending)\n", bpm, confidence);
                }

        // Simple delay for host (simulate update period)
        // On MCU you would process based on DMA callbacks / timer events.
#ifdef _WIN32
        Sleep(500);
#else
        // crude portable sleep
        for(volatile unsigned d=0; d<1000000; ++d) { }
#endif
    }
    return 0;
}
