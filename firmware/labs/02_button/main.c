/*
 * Bai 02 - GPIO input: nut nhan + chong doi
 *
 * PB1..PB4 (chan PB0..PB3) noi thang GND, co R3 10k keo len -> nhan = muc 0.
 * Chan nut luon la INPUT.
 *
 *   B1: bat/tat LED5      B2: bat/tat LED6
 *   B3: bat/tat LED7      B4: tat het
 * LED 7 thanh hien so lan nhan (0..9, cham sang khi so lan >= 10).
 * Can cam JP2 de dung LED 7 thanh.
 */
#include "board.h"
#include "buttons.h"
#include "seg7.h"
#include <util/delay.h>

int main(void)
{
    board_init();
    seg7_init();

    uint8_t leds = 0;
    uint8_t count = 0;
    seg7_digit(0, 0);

    for (;;) {
        uint8_t p = btn_poll();

        if (p) {
            if (p & BTN1) leds ^= (1 << PD2);
            if (p & BTN2) leds ^= (1 << PD3);
            if (p & BTN3) leds ^= (1 << PD4);
            if (p & BTN4) leds = 0;
            led_write(leds);

            if (count < 255) count++;
            seg7_digit(count % 10, count >= 10);
        }

        _delay_ms(10);     /* lay mau 100 lan/giay */
    }
}
