/*
 * tick.h - nhip 1 ms bang Timer0 che do CTC (ngat TIMER0_COMP)
 *
 * Can goi sei() sau tick_init().
 */
#ifndef TICK_H
#define TICK_H

#include "board.h"

void     tick_init(void);
uint32_t millis(void);

#endif
