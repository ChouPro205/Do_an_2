#include "buzzer.h"
#include <util/delay.h>

#define BUZ_BIT (1 << PD4)

void buzzer_init(void)
{
    board_led_mask &= (uint8_t)~BUZ_BIT;
    TCCR1A = 0;
    TCCR1B = 0;
    PORTD &= (uint8_t)~BUZ_BIT;          /* transistor tat */
    DDRD  |= BUZ_BIT;
}

/* CTC mode 4 (TOP = OCR1A), OC1B dao trang thai moi chu ky:
 *   f_out = F_CPU / (2 * N * (1 + OCR1A)) */
void buzzer_tone(uint16_t hz)
{
    if (hz == 0) {
        buzzer_off();
        return;
    }

    uint32_t top = F_CPU / (2UL * hz) - 1;
    uint8_t  cs  = (1 << CS10);                     /* N = 1 */
    if (top > 0xFFFF) {
        top = F_CPU / (2UL * 8UL * hz) - 1;         /* N = 8 */
        cs  = (1 << CS11);
    }

    TCCR1B = 0;
    OCR1A  = (uint16_t)top;
    OCR1B  = (uint16_t)(top / 2);
    TCNT1  = 0;
    TCCR1A = (1 << COM1B0);                         /* dao OC1B khi so khop */
    TCCR1B = (uint8_t)((1 << WGM12) | cs);
}

void buzzer_on(void)
{
    buzzer_off();
    PORTD |= BUZ_BIT;
}

void buzzer_off(void)
{
    TCCR1B = 0;
    TCCR1A = 0;
    PORTD &= (uint8_t)~BUZ_BIT;
}

void buzzer_beep(uint16_t hz, uint16_t ms)
{
    buzzer_tone(hz);
    while (ms--) _delay_ms(1);
    buzzer_off();
}
