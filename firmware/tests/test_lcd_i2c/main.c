/*
 * test_lcd_i2c - chan doan nhanh LCD 1602 I2C (PCF8574) tren PC0=SCL, PC1=SDA
 *
 * Ket qua hien tren LED don (cam JP1) va den nen LCD:
 *  - Tim thay PCF8574:
 *      + Den nen LCD nhay TAT/BAT 3 lan, sau do giu sang va in chu + dia chi I2C.
 *      + LED D5 (PD2) sang lien tuc; D6 (PD3) nhay cham 1 Hz (bao chip dang chay).
 *  - KHONG tim thay PCF8574 (khong co ACK tren PC0/PC1):
 *      + Den nen LCD dung yen (khong nhay duoc).
 *      + LED D10 (PD7) nhay nhanh 5 Hz bao loi day I2C (SDA/SCL).
 */
#include "board.h"
#include "lcd.h"
#include <avr/pgmspace.h>
#include <util/delay.h>

static char hex_digit(uint8_t v)
{
    v &= 0x0F;
    return (char)(v < 10 ? ('0' + v) : ('A' + v - 10));
}

int main(void)
{
    board_init();
    lcd_init();

    uint8_t addr = lcd_i2c_detected_addr();

    if (addr == 0) {
        /* Khong phat hien PCF8574: nhay nhanh LED D10 (PD7) */
        for (;;) {
            led_write(1 << PD7);
            _delay_ms(100);
            led_write(0);
            _delay_ms(100);
        }
    }

    /* Tim thay PCF8574: nhay den nen LCD 3 lan de xac nhan bus I2C thong */
    for (uint8_t i = 0; i < 3; i++) {
        lcd_backlight(0);
        _delay_ms(250);
        lcd_backlight(1);
        _delay_ms(250);
    }

    lcd_clear();
    lcd_goto(0, 0);
    lcd_puts_P(PSTR("KIT ATmega16 I2C"));
    lcd_goto(1, 0);
    lcd_puts_P(PSTR("OK Addr: 0x"));
    lcd_putc(hex_digit(addr >> 4));
    lcd_putc(hex_digit(addr));

    /* D5 (PD2) sang co dinh = I2C OK; D6 (PD3) nhay cham 1 Hz = dang chay */
    for (;;) {
        led_write((1 << PD2) | (1 << PD3));
        _delay_ms(500);
        led_write(1 << PD2);
        _delay_ms(500);
    }
}
