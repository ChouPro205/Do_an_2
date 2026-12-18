/*
 * pwm.h - PWM 8 bit tren OC1B (PD4 = LED7) bang Timer1 Fast PWM
 *
 * Vi sao chon OC1B: OC0 = PB3 trung nut B3, OC1A = PD5 (RW cua LCD),
 * OC2 = PD7 (E cua LCD). Chi con OC1B = PD4 la tu do.
 * LED7 tich cuc muc 0 nen dung che do dao (inverting): OCR1B lon -> sang hon.
 * f_PWM = F_CPU / 256 (1 MHz -> 3.9 kHz).
 */
#ifndef PWM_H
#define PWM_H

#include "board.h"

void pwm_init(void);
void pwm_set(uint8_t duty);   /* 0 = tat, 255 = sang nhat */
void pwm_stop(void);

#endif
