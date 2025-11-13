#include "led_modulation.h"

// Hardware specific stubs (to be implemented when integrated):
static void hw_set_red_pwm(uint8_t duty) { (void)duty; }
static void hw_set_ir_pwm(uint8_t duty)  { (void)duty; }
static void hw_leds_all_off(void) { hw_set_red_pwm(0); hw_set_ir_pwm(0); }

void led_mod_init(led_mod_ctx_t *ctx, uint32_t red_on_ticks, uint32_t ir_on_ticks, uint32_t guard_ticks) {
    ctx->state = LED_STATE_RED_ON;
    ctx->ticks_in_state = 0;
    ctx->red_on_ticks = red_on_ticks;
    ctx->ir_on_ticks  = ir_on_ticks;
    ctx->guard_ticks  = guard_ticks;
    ctx->pwm_red = 128; // nominal
    ctx->pwm_ir  = 128;
    hw_set_red_pwm(ctx->pwm_red);
}

static void transition(led_mod_ctx_t *ctx, led_state_t next) {
    ctx->state = next;
    ctx->ticks_in_state = 0;
    switch(next) {
        case LED_STATE_RED_ON: hw_set_red_pwm(ctx->pwm_red); break;
        case LED_STATE_IR_ON: hw_set_ir_pwm(ctx->pwm_ir); break;
        default: hw_leds_all_off(); break;
    }
}

void led_mod_step(led_mod_ctx_t *ctx) {
    ctx->ticks_in_state++;
    switch(ctx->state) {
        case LED_STATE_RED_ON:
            if(ctx->ticks_in_state >= ctx->red_on_ticks) transition(ctx, LED_STATE_RED_OFF_GUARD);
            break;
        case LED_STATE_RED_OFF_GUARD:
            if(ctx->ticks_in_state >= ctx->guard_ticks) transition(ctx, LED_STATE_IR_ON);
            break;
        case LED_STATE_IR_ON:
            if(ctx->ticks_in_state >= ctx->ir_on_ticks) transition(ctx, LED_STATE_IR_OFF_GUARD);
            break;
        case LED_STATE_IR_OFF_GUARD:
            if(ctx->ticks_in_state >= ctx->guard_ticks) transition(ctx, LED_STATE_RED_ON);
            break;
    }
}

bool led_mod_red_active(const led_mod_ctx_t *ctx) { return ctx->state == LED_STATE_RED_ON; }
bool led_mod_ir_active(const led_mod_ctx_t *ctx)  { return ctx->state == LED_STATE_IR_ON; }
