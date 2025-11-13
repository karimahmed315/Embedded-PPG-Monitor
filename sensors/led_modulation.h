#ifndef LED_MODULATION_H
#define LED_MODULATION_H

#include <stdint.h>
#include <stdbool.h>

// LED modulation states for time-division multiplexing RED / IR

typedef enum {
    LED_STATE_RED_ON = 0,
    LED_STATE_RED_OFF_GUARD,
    LED_STATE_IR_ON,
    LED_STATE_IR_OFF_GUARD
} led_state_t;

typedef struct {
    led_state_t state;
    uint32_t    ticks_in_state;
    uint32_t    red_on_ticks;
    uint32_t    ir_on_ticks;
    uint32_t    guard_ticks;   // off-time between LEDs for photodiode recovery
    uint8_t     pwm_red;       // 0-255 duty setting
    uint8_t     pwm_ir;        // 0-255 duty setting
} led_mod_ctx_t;

void led_mod_init(led_mod_ctx_t *ctx, uint32_t red_on_ticks, uint32_t ir_on_ticks, uint32_t guard_ticks);
// Called from timer ISR at fixed tick rate
void led_mod_step(led_mod_ctx_t *ctx);
// Returns true if RED currently emitting
bool led_mod_red_active(const led_mod_ctx_t *ctx);
// Returns true if IR currently emitting
bool led_mod_ir_active(const led_mod_ctx_t *ctx);

#endif // LED_MODULATION_H
