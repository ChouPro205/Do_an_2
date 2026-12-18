#include "tick.h"
#include <avr/interrupt.h>
#include <util/atomic.h>

/* f_timer = F_CPU / N, OCR0 = f_timer / 1000 - 1
 *   1 MHz, N = 8  -> 125 kHz -> OCR0 = 124
 *   8 MHz, N = 64 -> 125 kHz -> OCR0 = 124 */
#if F_CPU <= 2000000UL
#define TICK_PS  8UL
#define TICK_CS  (1 << CS01)
#else
#define TICK_PS  64UL
#define TICK_CS  ((1 << CS01) | (1 << CS00))
#endif
#define TICK_OCR (F_CPU / TICK_PS / 1000UL - 1)

#if TICK_OCR > 255
#error "F_CPU qua lon cho Timer0 tick 1 ms"
#endif

static volatile uint32_t ms;

ISR(TIMER0_COMP_vect)
{
    ms++;
}

void tick_init(void)
{
    TCCR0 = (1 << WGM01) | TICK_CS;      /* CTC, TOP = OCR0 */
    OCR0  = (uint8_t)TICK_OCR;
    TCNT0 = 0;
    TIFR  = (1 << OCF0);
    TIMSK |= (1 << OCIE0);
}

uint32_t millis(void)
{
    uint32_t v;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { v = ms; }
    return v;
}
