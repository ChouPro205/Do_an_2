/*
 * Bai 08 - LCD 16x2 HD44780 giao tiep 8 bit
 *
 * Rut jumper JP2 (tat LED 7 thanh) truoc khi noi LCD I2C (PC0 = SCL, PC1 = SDA).
 * LCD khong co den nen (chan A/K khong noi), can du sang de nhin.
 * Neu chi thay o vuong den hoac trang tron: kiem tra do tuong phan (R5).
 *
 * B1: chuyen man hinh
 *   0: gioi thieu
 *   1: dem thoi gian tu luc khoi dong
 *   2: ky tu tu tao (CGRAM)
 *   3: chu chay
 */
#include "board.h"
#include "buttons.h"
#include "lcd.h"
#include "tick.h"
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <util/delay.h>

static const uint8_t ch_heart[8] PROGMEM = { 0x00, 0x0A, 0x1F, 0x1F, 0x0E, 0x04, 0x00, 0x00 };
static const uint8_t ch_smile[8] PROGMEM = { 0x00, 0x0A, 0x0A, 0x00, 0x11, 0x0E, 0x00, 0x00 };
static const uint8_t ch_bell[8]  PROGMEM = { 0x04, 0x0E, 0x0E, 0x0E, 0x1F, 0x00, 0x04, 0x00 };
static const uint8_t ch_deg[8]   PROGMEM = { 0x06, 0x09, 0x09, 0x06, 0x00, 0x00, 0x00, 0x00 };

static const char marquee[] PROGMEM =
    "                DO AN 2 - KIT PHAT TRIEN ATMEGA16 - DHBK HA NOI                ";

#define N_SCREENS 4

static void draw_static(uint8_t s)
{
    lcd_clear();
    switch (s) {
    case 0:
        lcd_goto(0, 0); lcd_puts_P(PSTR("KIT ATmega16 DA2"));
        lcd_goto(1, 0); lcd_puts_P(PSTR("HUST  20233283"));
        break;
    case 1:
        lcd_goto(0, 0); lcd_puts_P(PSTR("Thoi gian chay"));
        break;
    case 2:
        lcd_goto(0, 0); lcd_puts_P(PSTR("Ky tu CGRAM:"));
        lcd_goto(1, 0);
        for (uint8_t i = 0; i < 4; i++) { lcd_putc((char)i); lcd_putc(' '); }
        lcd_puts_P(PSTR("25"));
        lcd_putc(3);
        lcd_putc('C');
        break;
    default:
        lcd_goto(0, 0); lcd_puts_P(PSTR("Chu chay:"));
        break;
    }
}

int main(void)
{
    board_init();
    lcd_init();
    tick_init();
    sei();

    lcd_create_char(0, ch_heart);
    lcd_create_char(1, ch_smile);
    lcd_create_char(2, ch_bell);
    lcd_create_char(3, ch_deg);

    uint8_t screen = 0;
    uint8_t pos = 0;
    uint32_t last = 0;
    draw_static(screen);

    for (;;) {
        if (btn_poll() & BTN1) {
            screen = (uint8_t)((screen + 1) % N_SCREENS);
            pos = 0;
            draw_static(screen);
        }

        uint32_t now = millis();
        if (now - last >= 250) {
            last = now;
            if (screen == 1) {
                uint32_t s = now / 1000;
                lcd_goto(1, 0);
                lcd_put_u16((uint16_t)(s / 3600), 2); lcd_putc(':');
                lcd_put_u16((uint16_t)(s / 60 % 60), 2); lcd_putc(':');
                lcd_put_u16((uint16_t)(s % 60), 2);
            } else if (screen == 3) {
                lcd_goto(1, 0);
                for (uint8_t i = 0; i < 16; i++) lcd_putc((char)pgm_read_byte(&marquee[pos + i]));
                if (++pos > sizeof(marquee) - 17) pos = 0;
            }
        }
        _delay_ms(10);
    }
}
