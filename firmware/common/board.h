/*
 * board.h - mo ta phan cung KIT ATmega16 (DA2)
 *
 * Tat ca bai thuc hanh deu include file nay dau tien.
 *
 * Fuse hien tai: LFUSE=0xE1, HFUSE=0x99 (mac dinh) -> RC noi 1 MHz, JTAG bat.
 * Neu doi fuse sang thach anh 8 MHz (LFUSE=0xFF, HFUSE=0xD9) thi build voi
 * F_CPU=8000000UL (xem tools/build.ps1 -FCpu).
 */
#ifndef BOARD_H
#define BOARD_H

#ifndef F_CPU
#define F_CPU 1000000UL
#endif

#include <avr/io.h>
#include <stdint.h>

/* ---------------- LED don ----------------
 * LED3..LED10 noi PD0..PD7, VCC -> JP1 -> R4 1k -> LED -> chan. Ghi 0 = sang.
 * PD0/PD1 danh cho UART nen chi dung LED5..LED10 = PD2..PD7.
 *
 * PD5 cung la chan RW cua LCD. De an toan, PD5 LUON giu muc 0 (LCD luon o
 * che do ghi, khong bao gio xuat du lieu ra Port C) -> LED8 luon sang.
 */
#define LED_PORT   PORTD
#define LED_DDR    DDRD
#define LED_ALL    0xFC                          /* PD2..PD7 */
#define LED_SAFE   (LED_ALL & ~(1 << PD5))       /* bo PD5 (RW) */

/* Cac chan LED con duoc phep ghi. lcd/pwm/buzzer se xoa bit cua minh khoi mask. */
extern uint8_t board_led_mask;

/* ---------------- Nut nhan ----------------
 * Tren bo that SET-HUST, 4 nut PB1..PB4 noi thang PB0..PB3 xuong GND, R3 10k keo len VCC.
 * KHONG BAO GIO dat PB0..PB3 lam output (bam nut se chap chan xuong GND).
 */
#define BTN_PIN    PINB
#define BTN1       (1 << PB0)    /* nut PB1 tren silkscreen */
#define BTN2       (1 << PB1)    /* nut PB2 tren silkscreen */
#define BTN3       (1 << PB2)    /* nut PB3 tren silkscreen (cung la INT2) */
#define BTN4       (1 << PB3)    /* nut PB4 tren silkscreen (cung la OC0) */
#define BTN_MASK   (BTN1 | BTN2 | BTN3 | BTN4)

/* ---------------- Bien tro ----------------
 * Con chay VR1 noi thang PA0 (ADC0). KHONG dat PA0 lam output, khong bat pull-up.
 */
#define POT_ADC_CH 0

/* Khoi tao an toan cho toan bo KIT: tat JTAG, dat huong cac chan. */
void board_init(void);

/* Bat/tat LED: bit 2..7 cua 'on' ung voi LED5..LED10, bit = 1 la sang. */
void led_write(uint8_t on);

/* Hien gia tri 0..7 dang nhi phan tren LED5, LED6, LED7 (PD2..PD4). */
void led_show3(uint8_t v);

#endif
