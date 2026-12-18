/*
 * buzzer.h - coi gan ngoai qua transistor, chan dieu khien PD4 (OC1B)
 *
 * Mach goi y: PD4 -> R 1k -> B transistor NPN (2N3904/C1815/S8050),
 *             E -> GND, C -> (-) coi, (+) coi -> VCC.
 * PD4 cung la LED7 tren KIT nen LED7 nhay theo coi.
 * Dung Timer1 (CTC, dao OC1B) -> khong dung chung voi pwm.c cung luc.
 */
#ifndef BUZZER_H
#define BUZZER_H

#include "board.h"

void buzzer_init(void);
void buzzer_tone(uint16_t hz);           /* coi thu dong: phat tan so hz; 0 = tat */
void buzzer_on(void);                    /* coi tich cuc: chi can muc 1 */
void buzzer_off(void);
void buzzer_beep(uint16_t hz, uint16_t ms);

#endif
