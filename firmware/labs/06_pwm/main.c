/*
 * Bai 06 - PWM: dieu chinh do sang LED7 (PD4 / OC1B)
 *
 * Timer1 Fast PWM 8 bit, che do dao (LED tich cuc muc 0).
 * f_PWM = F_CPU / 256 = 3.9 kHz (1 MHz).
 *
 *   B1: doi che do  - Thu cong: xoay VR1 de chinh do sang
 *                   - Tu dong : LED sang/toi dan ("tho")
 * LED 7 thanh hien muc do sang 0..9, cham sang o che do tu dong. Can cam JP2.
 * Neu dang gan coi vao PD4 thi coi se keu theo PWM, nen thao coi ra.
 */
#include "board.h"
#include "buttons.h"
#include "seg7.h"
#include "adc.h"
#include "pwm.h"
#include <util/delay.h>

int main(void)
{
    board_init();
    seg7_init();
    adc_init();
    pwm_init();

    uint8_t autom = 0;
    uint8_t duty = 0;
    int8_t  dir = 1;

    for (;;) {
        if (btn_poll() & BTN1) autom = !autom;

        if (autom) {
            if (duty == 255) dir = -1;
            if (duty == 0)   dir = 1;
            duty = (uint8_t)(duty + dir);
        } else {
            duty = (uint8_t)(adc_read(POT_ADC_CH) >> 2);   /* 10 bit -> 8 bit */
        }

        pwm_set(duty);
        seg7_digit((uint8_t)((uint16_t)duty * 10 / 256), autom);
        _delay_ms(8);
    }
}
