#include "uart.h"
#include "fmt.h"
#include <avr/interrupt.h>
#include <util/atomic.h>

/* U2X = 1: UBRR = F_CPU / (8 * BAUD) - 1, lam tron.
 *   1 MHz -> 12  (9615 bps, sai so 0.16 %)
 *   8 MHz -> 103 (9615 bps, sai so 0.16 %) */
#define UBRR_VAL ((F_CPU + 4UL * UART_BAUD) / (8UL * UART_BAUD) - 1)

static volatile uint8_t  rx_buf[UART_RX_SIZE];
static volatile uint8_t  rx_head;
static volatile uint8_t  rx_tail;
static volatile uint16_t rx_errors;

ISR(USART_RXC_vect)
{
    uint8_t st = UCSRA;                  /* doc trang thai TRUOC khi doc UDR */
    uint8_t c  = UDR;
    uint8_t next = (uint8_t)((rx_head + 1) & (UART_RX_SIZE - 1));

    if (st & ((1 << FE) | (1 << DOR) | (1 << PE))) rx_errors++;

    if (next != rx_tail) {
        rx_buf[rx_head] = c;
        rx_head = next;
    } else {
        rx_errors++;                     /* bo dem day, mat ky tu */
    }
}

void uart_init(void)
{
    UCSRA = (1 << U2X);
    UBRRH = (uint8_t)(UBRR_VAL >> 8);
    UBRRL = (uint8_t)UBRR_VAL;
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);    /* 8N1 */
    UCSRB = (1 << RXEN) | (1 << TXEN) | (1 << RXCIE);
}

void uart_putc(char c)
{
    while (!(UCSRA & (1 << UDRE)));
    UDR = (uint8_t)c;
}

void uart_puts(const char *s)
{
    while (*s) uart_putc(*s++);
}

void uart_puts_P(const char *s)
{
    char c;
    while ((c = (char)pgm_read_byte(s++)) != 0) uart_putc(c);
}

void uart_put_u16(uint16_t v)
{
    char buf[6];
    fmt_u16(buf, v, 0, ' ');
    uart_puts(buf);
}

uint8_t uart_available(void)
{
    return rx_head != rx_tail;
}

int16_t uart_getc(void)
{
    if (rx_head == rx_tail) return -1;
    uint8_t c = rx_buf[rx_tail];
    rx_tail = (uint8_t)((rx_tail + 1) & (UART_RX_SIZE - 1));
    return c;
}

uint16_t uart_error_count(void)
{
    uint16_t e;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { e = rx_errors; }
    return e;
}
