/*
 * Bai 07 - UART 9600 8N1 giao tiep voi may tinh
 *
 * Noi module USB-UART (muc 5V) vao J8: TX module -> chan 3 (AVR_RX),
 * RX module -> chan 2 (AVR_TX), GND -> chan 6. Khong noi 5V neu da cam adapter.
 * Mo terminal (PuTTY, Hercules, Arduino Serial Monitor...) 9600 8N1.
 *
 * Lenh (go roi Enter):
 *   help        danh sach lenh
 *   led <0-7>   hien so 0..7 dang nhi phan tren LED5..LED7
 *   adc         doc bien tro VR1
 *   btn         trang thai nut B1..B4
 *   err         so loi nhan UART tu luc khoi dong
 *   echo        che do phan hoi thuan (dung cho tools/uart_test.py), ESC de thoat
 */
#include "board.h"
#include "buttons.h"
#include "uart.h"
#include "adc.h"
#include "fmt.h"
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <string.h>

#define LINE_MAX 32

static char line[LINE_MAX];
static uint8_t len;

static void prompt(void)
{
    uart_puts_P(PSTR("\r\n> "));
}

static void echo_mode(void)
{
    uart_puts_P(PSTR("ECHO MODE (ESC de thoat)\r\n"));
    for (;;) {
        int16_t c = uart_getc();
        if (c < 0) continue;
        if (c == 0x1B) break;
        uart_putc((char)c);
    }
    uart_puts_P(PSTR("\r\nThoat echo"));
}

static void run_cmd(void)
{
    char buf[8];

    if (strcmp_P(line, PSTR("help")) == 0) {
        uart_puts_P(PSTR("help | led <0-7> | adc | btn | err | echo"));
    } else if (strncmp_P(line, PSTR("led "), 4) == 0) {
        uint8_t v = (uint8_t)(line[4] - '0');
        if (v <= 7 && line[5] == '\0') {
            led_show3(v);
            uart_puts_P(PSTR("OK"));
        } else {
            uart_puts_P(PSTR("Gia tri 0..7"));
        }
    } else if (strcmp_P(line, PSTR("adc")) == 0) {
        uint16_t raw = adc_read_avg(POT_ADC_CH, 8);
        uart_puts_P(PSTR("ADC0 = "));
        uart_put_u16(raw);
        uart_puts_P(PSTR("  U = "));
        fmt_volt(buf, adc_to_mv(raw));
        uart_puts(buf);
        uart_puts_P(PSTR(" V"));
    } else if (strcmp_P(line, PSTR("btn")) == 0) {
        uint8_t b = btn_raw();
        uart_puts_P(PSTR("B1..B4 = "));
        uart_putc(b & BTN1 ? '1' : '0');
        uart_putc(b & BTN2 ? '1' : '0');
        uart_putc(b & BTN3 ? '1' : '0');
        uart_putc(b & BTN4 ? '1' : '0');
    } else if (strcmp_P(line, PSTR("err")) == 0) {
        uart_puts_P(PSTR("Loi nhan: "));
        uart_put_u16(uart_error_count());
    } else if (strcmp_P(line, PSTR("echo")) == 0) {
        echo_mode();
    } else if (len) {
        uart_puts_P(PSTR("Khong hieu lenh, go help"));
    }
}

int main(void)
{
    board_init();
    adc_init();
    uart_init();
    sei();

    uart_puts_P(PSTR("\r\n=== KIT ATmega16 - Bai 07 UART ===\r\nGo help de xem lenh"));
    prompt();

    for (;;) {
        int16_t c = uart_getc();
        if (c < 0) continue;

        if (c == '\r' || c == '\n') {
            if (c == '\n' && len == 0) continue;       /* bo \n sau \r */
            line[len] = '\0';
            uart_puts_P(PSTR("\r\n"));
            run_cmd();
            len = 0;
            prompt();
        } else if (c == 0x08 || c == 0x7F) {           /* backspace */
            if (len) {
                len--;
                uart_puts_P(PSTR("\b \b"));
            }
        } else if (len < LINE_MAX - 1 && c >= ' ') {
            line[len++] = (char)c;
            uart_putc((char)c);
        }
    }
}
