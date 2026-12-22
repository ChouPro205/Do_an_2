#include "board.h"

uint8_t board_led_mask = LED_SAFE;

void board_init(void)
{
    /* Tat JTAG (fuse mac dinh dang bat, chiem PC2..PC5).
     * Phai ghi JTD hai lan trong vong 4 chu ky may. */
    uint8_t m = MCUCSR | (1 << JTD);
    MCUCSR = m;
    MCUCSR = m;

    /* Port A: tat ca input, khong pull-up (PA0 la bien tro) */
    DDRA  = 0x00;
    PORTA = 0x00;

    /* Port B: tat ca input. PB0..PB3 la nut PB1..PB4, PB4 tu do (keypad C4), PB5..PB7 la ISP */
    DDRB  = 0x00;
    PORTB = 0x00;

    /* Port C: de input cho toi khi seg7_init() hoac lcd_init() nhan quyen */
    DDRC  = 0x00;
    PORTC = 0x00;

    /* Port D: PD2..PD7 output, LED tat (muc 1), rieng PD5 (RW) = 0.
     * PD0 (RX) input co pull-up, PD1 (TX) do UART dieu khien. */
    PORTD = (uint8_t)((0xFF & ~(1 << PD5)));
    DDRD  = LED_ALL;
}

void led_write(uint8_t on)
{
    uint8_t mask = board_led_mask;
    LED_PORT = (uint8_t)((LED_PORT & ~mask) | (~on & mask));
}

void led_show3(uint8_t v)
{
    led_write((uint8_t)((v & 0x07) << PD2));
}
