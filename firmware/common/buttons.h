/*
 * buttons.h - doc nut PB1..PB4 (chan PB0..PB3 tren bo SET-HUST), chong doi bang lay mau
 */
#ifndef BUTTONS_H
#define BUTTONS_H

#include "board.h"

/* Trang thai tuc thoi: bit BTNx = 1 neu nut dang duoc nhan. */
uint8_t btn_raw(void);

/* Goi deu dan moi 10..20 ms. Tra ve cac nut VUA duoc nhan (canh xuong),
 * chi tinh khi 2 lan lay mau lien tiep giong nhau. */
uint8_t btn_poll(void);

/* Trang thai da chong doi (cap nhat trong btn_poll). */
uint8_t btn_state(void);

#endif
