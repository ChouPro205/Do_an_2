/*
 * uart.h - USART 9600 8N1, nhan bang ngat + bo dem vong, gui kieu polling
 *
 * J8: chan 2 = AVR_TX (PD1, qua R14 100R), chan 3 = AVR_RX (PD0, qua R15 100R).
 * Module USB-UART phai de muc logic 5V. Khong lay 5V tu module khi da cam adapter.
 *
 * Can goi sei() sau uart_init() de ngat nhan hoat dong.
 */
#ifndef UART_H
#define UART_H

#include "board.h"
#include <avr/pgmspace.h>

#define UART_BAUD     9600UL
#define UART_RX_SIZE  64          /* phai la luy thua cua 2 */

void     uart_init(void);
void     uart_putc(char c);
void     uart_puts(const char *s);
void     uart_puts_P(const char *s);
void     uart_put_u16(uint16_t v);
uint8_t  uart_available(void);
int16_t  uart_getc(void);         /* -1 neu chua co du lieu */
uint16_t uart_error_count(void);  /* so lan loi khung/tran bo dem/tran phan mem */

#endif
