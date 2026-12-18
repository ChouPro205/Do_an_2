/*
 * Bai 05 - Timer1 CTC, ngat moi 1 giay
 *
 *   f_ngat = F_CPU / (N * (1 + OCR1A))
 *   1 MHz: N = 64  -> 15625 Hz -> OCR1A = 15624 -> 1 Hz
 *   8 MHz: N = 256 -> 31250 Hz -> OCR1A = 31249 -> 1 Hz
 *
 * LED 7 thanh: hang don vi cua giay (0..9), cham nhay moi giay.
 * LED5..LED7 : hang chuc giay dang nhi phan (0..5).
 *   B1: chay / dung     B3: ve 0
 * Can cam JP2.
 */
#include "board.h"
#include "buttons.h"
#include "seg7.h"
#include <avr/interrupt.h>
#include <util/delay.h>

#if F_CPU <= 4000000UL
#define T1_PS   64UL
#define T1_CS   ((1 << CS11) | (1 << CS10))
#else
#define T1_PS   256UL
#define T1_CS   (1 << CS12)
#endif
#define T1_TOP  (F_CPU / T1_PS - 1)

static volatile uint8_t seconds;

ISR(TIMER1_COMPA_vect)
{
    if (++seconds >= 60) seconds = 0;
}

static void timer1_start(void)
{
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | T1_CS;         /* CTC, TOP = OCR1A */
}

static void timer1_stop(void)
{
    TCCR1B = (1 << WGM12);                 /* CS = 0 -> dung dem */
}

int main(void)
{
    board_init();
    seg7_init();

    OCR1A = (uint16_t)T1_TOP;
    TCNT1 = 0;
    TIMSK |= (1 << OCIE1A);
    timer1_start();
    sei();

    uint8_t run = 1;

    for (;;) {
        uint8_t p = btn_poll();
        if (p & BTN1) {
            run = !run;
            if (run) timer1_start(); else timer1_stop();
        }
        if (p & BTN3) {
            cli();
            seconds = 0;
            TCNT1 = 0;
            sei();
        }

        uint8_t s = seconds;
        /* cham sang nua dau moi giay: so TCNT1 voi nua chu ky */
        uint8_t half = TCNT1 < (uint16_t)(T1_TOP / 2);
        seg7_digit(s % 10, run && half);
        led_show3(s / 10);
        _delay_ms(10);
    }
}
