#include "lcd.h"
#include "fmt.h"
#include <util/delay.h>

#define LCD_RS (1 << PD6)
#define LCD_RW (1 << PD5)
#define LCD_E  (1 << PD7)

static void lcd_write(uint8_t v, uint8_t rs)
{
    if (rs) PORTD |= LCD_RS; else PORTD &= (uint8_t)~LCD_RS;
    PORTD &= (uint8_t)~LCD_RW;           /* luon o che do ghi */
    PORTC = v;
    PORTD |= LCD_E;                       /* xung E >= 450 ns */
    _delay_us(1);
    PORTD &= (uint8_t)~LCD_E;
    _delay_us(50);                        /* lenh thuong can 37 us */
}

void lcd_cmd(uint8_t c)
{
    lcd_write(c, 0);
    if (c <= 0x03) _delay_ms(2);          /* clear/home can 1.52 ms */
}

void lcd_init(void)
{
    /* LCD giu PD6, PD7 -> khong cho led_write() dong vao nua */
    board_led_mask &= (uint8_t)~(LCD_RS | LCD_RW | LCD_E);

    /* RW = 0 TRUOC roi moi cho Port C xuat, tranh hai ben cung xuat */
    PORTD &= (uint8_t)~(LCD_RS | LCD_RW | LCD_E);
    DDRD  |= LCD_RS | LCD_RW | LCD_E;
    PORTC = 0x00;
    DDRC  = 0xFF;

    _delay_ms(50);                        /* cho LCD on dinh sau khi cap nguon */
    lcd_write(0x30, 0); _delay_ms(5);     /* trinh tu khoi tao theo datasheet */
    lcd_write(0x30, 0); _delay_us(150);
    lcd_write(0x30, 0);

    lcd_cmd(0x38);   /* 8 bit, 2 dong, font 5x8 */
    lcd_cmd(0x08);   /* tat hien thi */
    lcd_cmd(0x01);   /* xoa man hinh */
    lcd_cmd(0x06);   /* tu tang con tro, khong dich man hinh */
    lcd_cmd(0x0C);   /* bat hien thi, tat con tro */
}

void lcd_clear(void)
{
    lcd_cmd(0x01);
}

void lcd_goto(uint8_t row, uint8_t col)
{
    lcd_cmd((uint8_t)(0x80 | ((row ? 0x40 : 0x00) + (col & 0x0F))));
}

void lcd_putc(char c)
{
    lcd_write((uint8_t)c, 1);
}

void lcd_puts(const char *s)
{
    while (*s) lcd_putc(*s++);
}

void lcd_puts_P(const char *s)
{
    char c;
    while ((c = (char)pgm_read_byte(s++)) != 0) lcd_putc(c);
}

void lcd_put_u16(uint16_t v, uint8_t width)
{
    char buf[8];
    fmt_u16(buf, v, width, ' ');
    lcd_puts(buf);
}

void lcd_fill(uint8_t row, uint8_t col, uint8_t n, char c)
{
    lcd_goto(row, col);
    while (n--) lcd_putc(c);
}

void lcd_create_char(uint8_t idx, const uint8_t *pattern_P)
{
    lcd_cmd((uint8_t)(0x40 | ((idx & 0x07) << 3)));   /* dia chi CGRAM */
    for (uint8_t i = 0; i < 8; i++) lcd_write(pgm_read_byte(&pattern_P[i]), 1);
    lcd_cmd(0x80);                                      /* quay ve DDRAM */
}
