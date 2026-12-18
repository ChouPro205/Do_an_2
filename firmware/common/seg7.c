#include "seg7.h"
#include <avr/pgmspace.h>

static const uint8_t font[16] PROGMEM = {
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F,          /* 0 */
    SEG_B | SEG_C,                                          /* 1 */
    SEG_A | SEG_B | SEG_G | SEG_E | SEG_D,                  /* 2 */
    SEG_A | SEG_B | SEG_G | SEG_C | SEG_D,                  /* 3 */
    SEG_F | SEG_G | SEG_B | SEG_C,                          /* 4 */
    SEG_A | SEG_F | SEG_G | SEG_C | SEG_D,                  /* 5 */
    SEG_A | SEG_F | SEG_G | SEG_E | SEG_C | SEG_D,          /* 6 */
    SEG_A | SEG_B | SEG_C,                                  /* 7 */
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G,  /* 8 */
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_F | SEG_G,          /* 9 */
    SEG_A | SEG_B | SEG_C | SEG_E | SEG_F | SEG_G,          /* A */
    SEG_C | SEG_D | SEG_E | SEG_F | SEG_G,                  /* b */
    SEG_A | SEG_D | SEG_E | SEG_F,                          /* C */
    SEG_B | SEG_C | SEG_D | SEG_E | SEG_G,                  /* d */
    SEG_A | SEG_D | SEG_E | SEG_F | SEG_G,                  /* E */
    SEG_A | SEG_E | SEG_F | SEG_G,                          /* F */
};

void seg7_init(void)
{
    PORTC = 0xFF;      /* tat het truoc khi chuyen sang output */
    DDRC  = 0xFF;
}

void seg7_raw(uint8_t segs_on)
{
    PORTC = (uint8_t)~segs_on;   /* tich cuc muc 0 */
}

void seg7_digit(uint8_t d, uint8_t dp)
{
    uint8_t s = pgm_read_byte(&font[d & 0x0F]);
    if (dp) s |= SEG_DP;
    seg7_raw(s);
}

void seg7_off(void)
{
    PORTC = 0xFF;
}
