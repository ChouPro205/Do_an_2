/*
 * adc.h - ADC 10 bit, tham chieu AVCC (REFS1:0 = 01)
 *
 * AREF (chan 32) chi co tu C5 100nF xuong GND nen dung AVCC = 5V lam tham chieu.
 * Clock ADC chon trong khoang 50..200 kHz.
 */
#ifndef ADC_H
#define ADC_H

#include "board.h"

void     adc_init(void);
uint16_t adc_read(uint8_t ch);               /* 0..1023 */
uint16_t adc_read_avg(uint8_t ch, uint8_t n);
uint16_t adc_to_mv(uint16_t raw);            /* 0..4995 mV */

#endif
