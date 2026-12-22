#include "keypad.h"
#include <avr/pgmspace.h>
#include <util/delay.h>

#define ROW_MASK  0xF0                                  /* PA4..PA7 */
#define COLA_MASK ((1 << PA1) | (1 << PA2) | (1 << PA3))

static const char keymap[4][4] PROGMEM = {
    { '1', '2', '3', 'A' },
    { '4', '5', '6', 'B' },
    { '7', '8', '9', 'C' },
    { '*', '0', '#', 'D' },
};

static char last_raw;
static char stable;

void keypad_init(void)
{
    /* Chi dong vao PA1..PA7 va PB4. PA0 (bien tro) giu nguyen input, khong pull-up. */
    DDRA  &= (uint8_t)~(ROW_MASK | COLA_MASK);
    PORTA |= ROW_MASK | COLA_MASK;          /* keo len noi */
    DDRB  &= (uint8_t)~(1 << PB4);          /* PB4 da co R3 keo len */
}

static uint8_t read_cols(void)
{
    uint8_t a = PINA;
    uint8_t c = 0;
    if (!(a & (1 << PA1))) c |= 0x01;
    if (!(a & (1 << PA2))) c |= 0x02;
    if (!(a & (1 << PA3))) c |= 0x04;
    if (!(PINB & (1 << PB4))) c |= 0x08;
    return c;
}

char keypad_scan(void)
{
    for (uint8_t r = 0; r < 4; r++) {
        uint8_t bit = (uint8_t)(1 << (PA4 + r));

        PORTA &= (uint8_t)~bit;    /* tat pull-up truoc ... */
        DDRA  |= bit;              /* ... roi moi xuat muc 0 */
        _delay_us(10);
        uint8_t cols = read_cols();
        DDRA  &= (uint8_t)~bit;    /* tra ve input */
        PORTA |= bit;              /* bat lai pull-up */

        for (uint8_t c = 0; c < 4; c++) {
            if (cols & (1 << c)) return (char)pgm_read_byte(&keymap[r][c]);
        }
    }
    return 0;
}

char keypad_poll(void)
{
    char k = keypad_scan();
    char ret = 0;

    if (k == last_raw) {
        if (k && k != stable) ret = k;
        stable = k;
    }
    last_raw = k;
    return ret;
}
