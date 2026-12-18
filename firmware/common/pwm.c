#include "pwm.h"

#define PWM_BIT (1 << PD4)

void pwm_init(void)
{
    board_led_mask &= (uint8_t)~PWM_BIT;
    PORTD |= PWM_BIT;                         /* LED7 tat */
    DDRD  |= PWM_BIT;
    OCR1B  = 0;
    TCCR1A = (1 << WGM10);                    /* Fast PWM 8 bit: WGM13:0 = 0101 */
    TCCR1B = (1 << WGM12) | (1 << CS10);      /* N = 1 */
}

void pwm_set(uint8_t duty)
{
    if (duty == 0) {
        /* Ngat OC1B khoi chan de LED tat han (o che do dao, OCR1B = 0 van sang 1/256) */
        TCCR1A &= (uint8_t)~((1 << COM1B1) | (1 << COM1B0));
        PORTD |= PWM_BIT;
    } else {
        OCR1B = duty;
        TCCR1A |= (1 << COM1B1) | (1 << COM1B0);   /* dao: set khi so khop, clear o BOTTOM */
    }
}

void pwm_stop(void)
{
    TCCR1A = 0;
    TCCR1B = 0;
    PORTD |= PWM_BIT;
    board_led_mask |= PWM_BIT;
}
