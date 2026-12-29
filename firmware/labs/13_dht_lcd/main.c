/*
 * Bai 13 - Do nhiet do va do am bang cam bien DHT11 / DHT22, hien thi LCD
 *
 * Phan cung:
 *   - LCD 1602 song song cam thang vao J7 (xem lcd.h)
 *   - Cam bien DHT: OUT=PA1 (J3-2), VCC=5V (J8-4), GND=0V (J8-6)
 *   - Rut jumper JP2 (tat LED 7 thanh dung chung Port C).
 *
 * Nut nhan:
 *   - PB1 (BTN1): doi giua man hinh chinh (Nhiet do / Do am) va man hinh chi tiet (loai DHT + raw)
 */
#include "board.h"
#include "buttons.h"
#include "lcd.h"
#include "dht.h"
#include "uart.h"
#include "tick.h"
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <util/delay.h>

static const uint8_t ch_deg[8] PROGMEM = {
    0x06, 0x09, 0x09, 0x06, 0x00, 0x00, 0x00, 0x00
};

/* In gia tri x10, canh phai trong 5 o: " 22.7", "  0.5", "-10.5", "100.0".
 * Do dai co dinh nen dong LCD khong bao gio vuot 16 ky tu, ke ca khi nhiet do am. */
static void lcd_put_x10(int16_t v)
{
    uint8_t neg = (v < 0);
    uint16_t u = (uint16_t)(neg ? -v : v);
    char b[5];

    b[4] = (char)('0' + u % 10); u /= 10;
    b[3] = '.';
    b[2] = (char)('0' + u % 10); u /= 10;
    b[1] = ' ';
    b[0] = ' ';
    if (u) {
        b[1] = (char)('0' + u % 10); u /= 10;
        if (u) b[0] = (char)('0' + u % 10);
        else if (neg) b[0] = '-';
    } else if (neg) {
        b[1] = '-';
    }
    for (uint8_t i = 0; i < 5; i++) lcd_putc(b[i]);
}

static void uart_put_x10(int16_t v)
{
    if (v < 0) {
        uart_putc('-');
        v = (int16_t)-v;
    }
    uart_put_u16((uint16_t)(v / 10));
    uart_putc('.');
    uart_putc((char)('0' + (v % 10)));
}

static void show_reading(const dht_data_t *d, uint8_t detail, uint8_t pulse)
{
    if (!detail) {
        lcd_goto(0, 0);
        lcd_puts_P(PSTR("Nhiet do:"));
        lcd_put_x10(d->temp_x10);
        lcd_putc(0);       /* ky tu do C */
        lcd_putc('C');

        lcd_goto(1, 0);
        lcd_puts_P(PSTR("Do am:   "));
        lcd_put_x10((int16_t)d->humi_x10);
        lcd_putc('%');
        lcd_putc(pulse ? '.' : ' ');
    } else {
        lcd_goto(0, 0);
        lcd_puts_P(d->is_dht22 ? PSTR("Cam bien: DHT22 ") : PSTR("Cam bien: DHT11 "));
        lcd_goto(1, 0);
        lcd_puts_P(PSTR("T"));
        lcd_put_x10(d->temp_x10);
        lcd_puts_P(PSTR("C H"));
        lcd_put_x10((int16_t)d->humi_x10);
        lcd_putc('%');
    }
}

static void show_error(dht_status_t st)
{
    lcd_goto(0, 0);
    lcd_puts_P(PSTR("Loi doc DHT PA1 "));
    lcd_goto(1, 0);
    if (st == DHT_ERR_NO_RESP) {
        lcd_puts_P(PSTR("Khong phan hoi! "));
    } else if (st == DHT_ERR_TIMEOUT) {
        lcd_puts_P(PSTR("Timeout tin hieu"));
    } else {
        lcd_puts_P(PSTR("Sai checksum!   "));
    }
}

int main(void)
{
    board_init();
    lcd_init();
    dht_init();
    uart_init();
    tick_init();
    sei();

    lcd_create_char(0, ch_deg);
    lcd_clear();
    lcd_goto(0, 0); lcd_puts_P(PSTR("KIT ATmega16 DHT"));
    lcd_goto(1, 0); lcd_puts_P(PSTR("Dang doc PA1... "));
    uart_puts_P(PSTR("\r\n=== Bai 13: DHT11/DHT22 -> LCD ===\r\n"));

    /* Cho cam bien DHT on dinh ~1.5 s sau khi cap nguon */
    _delay_ms(1500);

    dht_data_t data;
    uint8_t has_data = 0;
    uint8_t detail   = 0;
    uint8_t pulse    = 0;
    uint32_t last_ms = 0;
    uint8_t first    = 1;

    for (;;) {
        if (btn_poll() & BTN1) {
            detail = !detail;
            lcd_clear();
            if (has_data) show_reading(&data, detail, pulse);
        }

        uint32_t now = millis();
        if (first || (now - last_ms >= 2500UL)) {
            first   = 0;
            last_ms = now;
            pulse  ^= 1;

            dht_status_t st = dht_read(&data);
            if (st == DHT_OK) {
                has_data = 1;
                led_write(1 << PD2);          /* D5 sang = doc OK */
                show_reading(&data, detail, pulse);

                uart_puts_P(data.is_dht22 ? PSTR("[DHT22] T=") : PSTR("[DHT11] T="));
                uart_put_x10(data.temp_x10);
                uart_puts_P(PSTR("C  H="));
                uart_put_x10((int16_t)data.humi_x10);
                uart_puts_P(PSTR("%\r\n"));
            } else {
                led_write(1 << PD3);          /* D6 sang = loi doc (PD7 la E cua LCD) */
                show_error(st);
                uart_puts_P(PSTR("DHT err="));
                uart_put_u16((uint16_t)st);
                uart_puts_P(PSTR("\r\n"));
            }
        }
        _delay_ms(20);
    }
}
