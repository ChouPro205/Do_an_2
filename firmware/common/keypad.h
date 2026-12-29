/*
 * keypad.h - ban phim ma tran 4x4 gan ngoai qua header
 *
 * Port A co PA0 noi cung voi bien tro nen chi con PA1..PA7 (7 chan).
 * Cot thu 4 dung PB4 (J4 chan 5, tu do va da co keo len R3 10k).
 *
 *   Hang R1..R4 : PA4..PA7  (J3 chan 5..8)
 *   Cot  C1..C3 : PA1..PA3  (J3 chan 2..4)
 *   Cot  C4     : PB4       (J4 chan 5)
 *
 * PA1 hien dang danh cho cam bien DHT22 (dht.h). Muon dung ban phim thi phai doi
 * chan DHT_* sang chan khac.
 *
 * Quet: moi lan chi keo 1 hang xuong 0, cac hang con lai de input (tro khang cao)
 * nen bam nhieu phim cung luc cung khong chap chan. Cot la input co keo len.
 * Neu ban phim cam nguoc chieu, sua bang keymap trong keypad.c.
 */
#ifndef KEYPAD_H
#define KEYPAD_H

#include "board.h"

void keypad_init(void);
char keypad_scan(void);   /* phim dang nhan ('0'..'9','A'..'D','*','#') hoac 0 */
char keypad_poll(void);   /* goi moi 10..20 ms, tra ve phim VUA nhan (da chong doi) */

#endif
