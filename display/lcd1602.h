#ifndef LCD1602_H
#define LCD1602_H

#include <stdint.h>

// Abstract 4-bit interface for HD44780-compatible 16x2 LCD

void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(uint8_t col, uint8_t row);
void lcd_write_char(char c);
void lcd_write_string(const char *s);

// High-level helpers
void lcd_show_telemetry(float bpm, float spo2, float confidence);

#endif // LCD1602_H
