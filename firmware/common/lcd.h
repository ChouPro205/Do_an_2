/*
 * lcd.h - LCD 16x2 (HD44780) giao tiep 8 bit
 *
 * J7: RS=PD6, RW=PD5, E=PD7, D0..D7=PC0..PC7.
 * RW luon giu muc 0 (chi ghi, khong doc busy flag) -> dung delay thay cho busy.
 * Port C dung chung voi LED 7 thanh: rut jumper JP2 khi dung LCD.
 * Chan den nen A/K cua J7 khong noi tren mach, LCD khong co den nen.
 */
#ifndef LCD_H
#define LCD_H

#include "board.h"
#include <avr/pgmspace.h>

void lcd_init(void);
void lcd_cmd(uint8_t c);
void lcd_clear(void);
void lcd_goto(uint8_t row, uint8_t col);
void lcd_putc(char c);
void lcd_puts(const char *s);
void lcd_puts_P(const char *s);                 /* chuoi trong flash (PSTR) */
void lcd_put_u16(uint16_t v, uint8_t width);    /* so can phai, dem dau cach */
void lcd_fill(uint8_t row, uint8_t col, uint8_t n, char c);
void lcd_create_char(uint8_t idx, const uint8_t *pattern_P);  /* 8 byte trong flash */

#endif
