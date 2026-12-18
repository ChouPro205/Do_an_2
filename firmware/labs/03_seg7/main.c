/*
 * Bai 03 - LED 7 thanh anode chung
 *
 * Dem 0..F (hex) moi 0.5 s, dau cham nhay theo nhip.
 *   B1: tam dung / chay tiep
 *   B2: doi chieu dem
 *   B3: ve 0
 *   B4: giu de xem tung doan sang lan luot (kiem tra han)
 * Can cam JP2.
 */
#include "board.h"
#include "buttons.h"
#include "seg7.h"
#include <util/delay.h>

static const uint8_t order[8] = { SEG_A, SEG_B, SEG_C, SEG_D, SEG_E, SEG_F, SEG_G, SEG_DP };

int main(void)
{
    board_init();
    seg7_init();

    uint8_t value = 0;
    uint8_t run = 1;
    uint8_t up = 1;
    uint8_t t = 0;
    uint8_t seg = 0;

    for (;;) {
        uint8_t p = btn_poll();
        if (p & BTN1) run = !run;
        if (p & BTN2) up = !up;
        if (p & BTN3) value = 0;

        if (btn_state() & BTN4) {
            /* che do kiem tra doan: moi 200 ms sang 1 doan */
            if (t % 20 == 0) {
                seg7_raw(order[seg]);
                seg = (uint8_t)((seg + 1) & 7);
            }
        } else {
            seg7_digit(value, t < 25);
            led_show3(run ? (up ? 1 : 2) : 0);
        }

        _delay_ms(10);
        if (++t >= 50) {               /* 0.5 s */
            t = 0;
            if (run) value = (uint8_t)((up ? value + 1 : value - 1) & 0x0F);
        }
    }
}
