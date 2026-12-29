/*
 * lcd.h - LCD 16x2 (HD44780)
 *
 * Mac dinh LCD_USE_I2C = 0: LCD song song 8 bit cam thang vao J7:
 *   RS=PD6, RW=PD5 (luon = 0), E=PD7, D0..D7=PC0..PC7.
 *   LCD chiem het Port C -> khong noi cam bien hay thiet bi nao khac vao J5.
 *
 * Neu dung LCD gan module I2C (PCF8574), bien dich voi -DLCD_USE_I2C=1
 * (tools/build.ps1 -LcdI2C), giao tiep qua TWI phan cung:
 *   SCL = PC0 (J5 chan 1), SDA = PC1 (J5 chan 2), VCC = 5V (J8-4), GND = 0V (J8-6).
 *   Tu dong do dia chi 0x27 / 0x3F (va 0x20..0x27, 0x38..0x3F), bat san den nen.
 *
 * Ca hai cach deu phai rut jumper JP2 (LED 7 thanh dung chung Port C).
 */
#ifndef LCD_H
#define LCD_H

#include "board.h"
#include <avr/pgmspace.h>

#ifndef LCD_USE_I2C
#define LCD_USE_I2C 0
#endif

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
#if LCD_USE_I2C
uint8_t lcd_i2c_detected_addr(void);   /* tra ve 0 neu khong thay PCF8574, hoac 0x27/0x3F/... */
void    lcd_backlight(uint8_t on);     /* 1 = bat den nen, 0 = tat den nen */
#endif

#endif
