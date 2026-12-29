/*
 * uart_tester - chuong trinh cho ATmega16 thu hai (U2) trong mo phong Proteus
 *
 * U2 dong vai may tinh, lam dung nhu tools/uart_test.py:
 *   1. gui "echo" de KIT (U1, dang chay bai 07_uart) vao che do phan hoi
 *   2. gui tung goi 32 byte gia ngau nhien, doi KIT tra ve roi so sanh
 *   3. het 600 s thi gui ESC va hien ket qua
 * LCD dong 1: thoi gian, so goi. Dong 2: tong byte, so byte sai/mat.
 */
#include "board.h"
#include "lcd.h"
#include "uart.h"
#include "tick.h"
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <util/delay.h>

#ifndef TEST_SECONDS
#define TEST_SECONDS 600UL
#endif
#define CHUNK 32

static uint16_t lfsr = 0xACE1;

static uint8_t next_byte(void)
{
    for (uint8_t i = 0; i < 8; i++) lfsr = (uint16_t)((lfsr >> 1) ^ (-(lfsr & 1u) & 0xB400u));
    return (uint8_t)(' ' + (lfsr & 0xFF) % 95);      /* ky tu in duoc, khong co ESC */
}

static void put_u32(uint32_t v, uint8_t width)
{
    char b[10];
    uint8_t n = 0;
    do { b[n++] = (char)('0' + v % 10); v /= 10; } while (v);
    while (width > n) { lcd_putc(' '); width--; }
    while (n) lcd_putc(b[--n]);
}

static void flush_rx(uint16_t ms)
{
    uint32_t t = millis();
    while (millis() - t < ms) (void)uart_getc();
}

int main(void)
{
    uint8_t tx[CHUNK];
    uint32_t packets = 0, bytes = 0, bad = 0, last = 0;

    board_init();
    lcd_init();
    uart_init();
    tick_init();
    sei();

    lcd_goto(0, 0); lcd_puts_P(PSTR("Thu UART 9600 bd"));
    flush_rx(500);
    uart_puts_P(PSTR("\recho\r"));

    /* cho dong "ECHO MODE", neu khong thay thi KIT chua san sang */
    uint8_t ok = 0;
    uint32_t t0 = millis();
    while (millis() - t0 < 1500) {
        int16_t c = uart_getc();
        if (c == 'M') ok = 1;                         /* chu M trong "ECHO MODE" */
    }
    lcd_clear();
    if (!ok) {
        lcd_puts_P(PSTR("KIT khong tra loi"));
        for (;;) ;
    }

    t0 = millis();
    while (millis() - t0 < TEST_SECONDS * 1000UL) {
        for (uint8_t i = 0; i < CHUNK; i++) {
            tx[i] = next_byte();
            uart_putc((char)tx[i]);
        }
        uint8_t got = 0;
        uint32_t t = millis();
        while (got < CHUNK && millis() - t < 200) {
            int16_t c = uart_getc();
            if (c < 0) continue;
            if ((uint8_t)c != tx[got]) bad++;
            got++;
        }
        if (got < CHUNK) {
            bad += (uint8_t)(CHUNK - got);
            flush_rx(50);
        }
        packets++;
        bytes += CHUNK;

        uint32_t s = (millis() - t0) / 1000;
        if (s != last) {
            last = s;
            lcd_goto(0, 0); put_u32(s, 3); lcd_puts_P(PSTR("s goi:")); put_u32(packets, 6);
            lcd_goto(1, 0); put_u32(bytes, 6); lcd_puts_P(PSTR("B sai:")); put_u32(bad, 4);
        }
    }
    uart_putc(0x1B);

    lcd_goto(0, 0);
    lcd_puts_P(bad ? PSTR("KHONG DAT ") : PSTR("XONG: DAT "));
    put_u32(TEST_SECONDS, 4); lcd_putc('s'); lcd_putc(' ');
    lcd_goto(1, 0); put_u32(bytes, 6); lcd_puts_P(PSTR("B sai:")); put_u32(bad, 4);
    for (;;) ;
}
