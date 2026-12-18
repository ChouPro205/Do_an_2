/*
 * Bai 01 - GPIO output: LED chay
 *
 * LED5..LED10 (PD2..PD7), tich cuc muc 0. LED8 (PD5) luon sang vi PD5 la RW
 * cua LCD, phai giu muc 0 (xem board.h).
 *
 * Cac hieu ung doi nhau sau moi 4 vong:
 *   0: chay don trai -> phai
 *   1: chay qua lai (knight rider)
 *   2: lap day dan roi xoa dan
 *   3: nhay xen ke
 */
#include "board.h"
#include <util/delay.h>

#define STEP_MS 150

static void effect_chase(void)
{
    for (uint8_t i = 2; i <= 7; i++) {
        led_write((uint8_t)(1 << i));
        _delay_ms(STEP_MS);
    }
}

static void effect_bounce(void)
{
    for (uint8_t i = 2; i <= 7; i++) {
        led_write((uint8_t)(1 << i));
        _delay_ms(STEP_MS);
    }
    for (uint8_t i = 6; i >= 3; i--) {
        led_write((uint8_t)(1 << i));
        _delay_ms(STEP_MS);
    }
}

static void effect_fill(void)
{
    uint8_t v = 0;
    for (uint8_t i = 2; i <= 7; i++) {
        v |= (uint8_t)(1 << i);
        led_write(v);
        _delay_ms(STEP_MS);
    }
    for (uint8_t i = 2; i <= 7; i++) {
        v &= (uint8_t)~(1 << i);
        led_write(v);
        _delay_ms(STEP_MS);
    }
}

static void effect_blink(void)
{
    led_write(0xA8);       /* 1010 10xx */
    _delay_ms(300);
    led_write(0x54);       /* 0101 01xx */
    _delay_ms(300);
}

int main(void)
{
    board_init();

    for (;;) {
        for (uint8_t e = 0; e < 4; e++) {
            for (uint8_t n = 0; n < 4; n++) {
                switch (e) {
                case 0: effect_chase();  break;
                case 1: effect_bounce(); break;
                case 2: effect_fill();   break;
                default: effect_blink(); break;
                }
            }
        }
    }
}
