/*
 * Bai 09 - ADC: von ke doc bien tro VR1 (PA0), hien thi LCD + gui UART
 *
 *   U = ADC * 5000 / 1024 (mV), tham chieu AVCC = 5 V
 * Dong 1: gia tri ADC va dien ap. Dong 2: thanh muc 80 nac (16 o x 5 cot).
 * Moi 0.5 s gui "adc=xxx mv=yyyy" ra UART de ghi log kiem tra tinh don dieu (TC5).
 * Rut JP2 khi dung LCD.
 */
#include "board.h"
#include "lcd.h"
#include "adc.h"
#include "uart.h"
#include "fmt.h"
#include "tick.h"
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <util/delay.h>

/* Ky tu 0..4: o co 1..5 cot sang */
static const uint8_t bars[5][8] PROGMEM = {
    { 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10 },
    { 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18 },
    { 0x1C, 0x1C, 0x1C, 0x1C, 0x1C, 0x1C, 0x1C, 0x1C },
    { 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E },
    { 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F },
};

static void draw_bar(uint16_t raw)
{
    uint8_t n = (uint8_t)(((uint32_t)raw * 80UL) / 1023UL);   /* 0..80 */
    lcd_goto(1, 0);
    for (uint8_t i = 0; i < 16; i++) {
        if (n >= 5)      { lcd_putc(4); n -= 5; }
        else if (n > 0)  { lcd_putc((char)(n - 1)); n = 0; }
        else             { lcd_putc(' '); }
    }
}

int main(void)
{
    board_init();
    lcd_init();
    adc_init();
    uart_init();
    tick_init();
    sei();

    for (uint8_t i = 0; i < 5; i++) lcd_create_char(i, bars[i]);
    uart_puts_P(PSTR("\r\n=== Bai 09 ADC - log moi 0.5 s ===\r\n"));

    char buf[8];
    uint32_t last_tx = 0;

    for (;;) {
        uint16_t raw = adc_read_avg(POT_ADC_CH, 16);
        uint16_t mv  = adc_to_mv(raw);

        lcd_goto(0, 0);
        lcd_puts_P(PSTR("ADC:"));
        lcd_put_u16(raw, 4);
        lcd_puts_P(PSTR("  "));
        fmt_volt(buf, mv);
        lcd_puts(buf);
        lcd_puts_P(PSTR("V "));
        draw_bar(raw);

        uint32_t now = millis();
        if (now - last_tx >= 500) {
            last_tx = now;
            uart_puts_P(PSTR("adc="));
            uart_put_u16(raw);
            uart_puts_P(PSTR(" mv="));
            uart_put_u16(mv);
            uart_puts_P(PSTR("\r\n"));
        }
        _delay_ms(50);
    }
}
