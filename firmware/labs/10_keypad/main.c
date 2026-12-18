/*
 * Bai 10 - Ban phim ma tran 4x4, hien thi LCD, ghi log UART
 *
 * Noi day (xem docs/hardware/lap-ngoai-vi.md):
 *   R1..R4 -> PA4..PA7 (JP3 chan 5..8), C1..C3 -> PA1..PA3 (JP3 chan 2..4), C4 -> PB0 (JP4 chan 1)
 *
 * Dung cho tieu chi TC5: nhan moi phim 20 lan.
 *   Dong 1: "Phim:5  lan:07  "  (so lan da nhan phim do)
 *   Dong 2: 16 o ung voi 16 phim; o hien ky tu phim khi phim do da du 20 lan.
 *   B4: xoa bo dem.
 * Moi lan nhan gui "KEY 5 #7" ra UART.
 * Rut JP2 khi dung LCD.
 */
#include "board.h"
#include "buttons.h"
#include "lcd.h"
#include "keypad.h"
#include "uart.h"
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <util/delay.h>

#define TARGET 20

static const char order[16] PROGMEM = "123A456B789C*0#D";
static uint8_t hits[16];

static int8_t key_index(char k)
{
    for (uint8_t i = 0; i < 16; i++)
        if ((char)pgm_read_byte(&order[i]) == k) return (int8_t)i;
    return -1;
}

static void draw_progress(void)
{
    lcd_goto(1, 0);
    for (uint8_t i = 0; i < 16; i++)
        lcd_putc(hits[i] >= TARGET ? (char)pgm_read_byte(&order[i]) : '-');
}

int main(void)
{
    board_init();
    lcd_init();
    keypad_init();
    uart_init();
    sei();

    lcd_goto(0, 0);
    lcd_puts_P(PSTR("Nhan phim 4x4.."));
    draw_progress();
    uart_puts_P(PSTR("\r\n=== Bai 10 Keypad 4x4 ===\r\n"));

    for (;;) {
        char k = keypad_poll();
        if (k) {
            int8_t i = key_index(k);
            if (i < 0) continue;
            if (hits[i] < 99) hits[i]++;

            lcd_goto(0, 0);
            lcd_puts_P(PSTR("Phim:"));
            lcd_putc(k);
            lcd_puts_P(PSTR("  lan:"));
            lcd_put_u16(hits[i], 2);
            lcd_puts_P(PSTR("  "));
            draw_progress();

            uart_puts_P(PSTR("KEY "));
            uart_putc(k);
            uart_puts_P(PSTR(" #"));
            uart_put_u16(hits[i]);
            uart_puts_P(PSTR("\r\n"));
        }

        if (btn_poll() & BTN4) {
            for (uint8_t j = 0; j < 16; j++) hits[j] = 0;
            lcd_goto(0, 0);
            lcd_puts_P(PSTR("Da xoa bo dem   "));
            draw_progress();
            uart_puts_P(PSTR("RESET\r\n"));
        }
        _delay_ms(10);
    }
}
