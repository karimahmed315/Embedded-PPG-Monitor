#include "lcd1602.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// Hardware stubs; implement GPIO writes & delays when on target MCU.
static void hw_lcd_delay(void) { for(volatile int i=0;i<2000;i++); }
static void hw_set_rs(int v) { (void)v; }
static void hw_set_e(int v) { (void)v; }
static void hw_write_data_pins(uint8_t nibble) { (void)nibble; }

static void send_nibble(uint8_t nibble, int rs) {
    hw_set_rs(rs);
    hw_write_data_pins(nibble & 0x0F);
    hw_set_e(1); hw_lcd_delay(); hw_set_e(0); hw_lcd_delay();
}

static void send_byte(uint8_t b, int rs) {
    send_nibble((b >> 4) & 0x0F, rs);
    send_nibble(b & 0x0F, rs);
}

static void cmd(uint8_t c) { send_byte(c, 0); }
static void data(uint8_t d) { send_byte(d, 1); }

void lcd_init(void) {
    hw_lcd_delay();
    // Initialization sequence (4-bit)
    send_nibble(0x03,0); hw_lcd_delay();
    send_nibble(0x03,0); hw_lcd_delay();
    send_nibble(0x03,0); hw_lcd_delay();
    send_nibble(0x02,0); // 4-bit
    cmd(0x28); // 2 lines, 5x8 dots
    cmd(0x0C); // Display on, cursor off
    cmd(0x06); // Entry mode
    cmd(0x01); // Clear
}

void lcd_clear(void) { cmd(0x01); }

void lcd_set_cursor(uint8_t col, uint8_t row) {
    static const uint8_t row_addr[] = {0x00, 0x40};
    if(row > 1) row = 1;
    cmd(0x80 | (row_addr[row] + col));
}

void lcd_write_char(char c) { data((uint8_t)c); }

void lcd_write_string(const char *s) {
    while(*s) lcd_write_char(*s++);
}

void lcd_show_telemetry(float bpm, float spo2, float confidence) {
    char line[17];
    lcd_set_cursor(0,0);
    snprintf(line, sizeof(line), "BPM:%3.0f C:%1.2f", bpm, confidence);
    for(int i=0;i<16;i++){ char ch = (i<(int)strlen(line)?line[i]:' '); lcd_write_char(ch);}    
    lcd_set_cursor(0,1);
    snprintf(line, sizeof(line), "SpO2:%3.0f%%", spo2);
    for(int i=0;i<16;i++){ char ch = (i<(int)strlen(line)?line[i]:' '); lcd_write_char(ch);}    
}
