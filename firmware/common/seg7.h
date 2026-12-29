/*
 * seg7.h - LED 7 thanh D11 anode chung tren Port C
 *
 * Anode cap VCC qua jumper JP2, moi doan qua R6..R13 (470 ohm). Ghi 0 = doan sang.
 *   a=PC5 b=PC4 c=PC2 d=PC1 e=PC0 f=PC6 g=PC7 dp=PC3
 *
 * Port C dung chung voi LCD. Khi dung LCD thi rut JP2.
 */
#ifndef SEG7_H
#define SEG7_H

#include "board.h"

#define SEG_A  (1 << PC5)
#define SEG_B  (1 << PC4)
#define SEG_C  (1 << PC2)
#define SEG_D  (1 << PC1)
#define SEG_E  (1 << PC0)
#define SEG_F  (1 << PC6)
#define SEG_G  (1 << PC7)
#define SEG_DP (1 << PC3)

void seg7_init(void);
void seg7_raw(uint8_t segs_on);          /* bit = 1 la doan sang */
void seg7_digit(uint8_t d, uint8_t dp);  /* d = 0..15 (hien 0..9, A..F) */
void seg7_off(void);

#endif
