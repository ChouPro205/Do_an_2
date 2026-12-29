/*
 * test_kit - chuong trinh kiem tra KIT ATmega16 sau khi han
 *
 * Fuse: DE NGUYEN mac dinh xuat xuong (LFUSE=0xE1, HFUSE=0x99)
 *       -> RC noi 1 MHz, JTAG bat (tat bang phan mem ben duoi).
 *
 * Hoat dong:
 *  - Khong nhan nut : LED 7 thanh dem 0..9, LED don PD2..PD7 chay duoi,
 *                     UART 9600 8N1 gui "KIT ATmega16 OK n", echo ky tu nhan duoc.
 *  - Giu PB1        : 7 thanh hien "1", sang het PD2..PD7
 *  - Giu PB2        : 7 thanh hien "2", LED xen ke 1-0-1-0
 *  - Giu PB3        : 7 thanh hien "3", LED xen ke 0-1-0-1
 *  - Giu PB4        : che do ADC: xoay bien tro VR1 (PA0),
 *                     7 thanh hien 0..9, LED PD2..PD7 sang dang thanh muc.
 *
 * An toan phan cung:
 *  - PB0..PB3 (nut PB1..PB4) luon la INPUT (nut noi thang GND).
 *  - PA0 luon la INPUT (con chay bien tro noi thang).
 *  - PD0 (RX) khong dat output.
 *  - Khong dung LCD (Port C dung cho LED 7 thanh, can cam jumper JP2).
 *  - PD5 la chan RW cua LCD o J7: luon giu muc 0 de LCD (neu dang cam) khong xuat
 *    du lieu nguoc ra Port C. Vi vay LED8 luon sang.
 */
#define F_CPU 1000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

/* ---- LED 7 thanh anode chung tren Port C, ghi 0 = sang ---- */
#define SEG_A  (1 << PC5)
#define SEG_B  (1 << PC4)
#define SEG_C  (1 << PC2)
#define SEG_D  (1 << PC1)
#define SEG_E  (1 << PC0)
#define SEG_F  (1 << PC6)
#define SEG_G  (1 << PC7)
#define SEG_DP (1 << PC3)

static const uint8_t digit_on[10] = {
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F,          /* 0 */
    SEG_B | SEG_C,                                          /* 1 */
    SEG_A | SEG_B | SEG_G | SEG_E | SEG_D,                  /* 2 */
    SEG_A | SEG_B | SEG_G | SEG_C | SEG_D,                  /* 3 */
    SEG_F | SEG_G | SEG_B | SEG_C,                          /* 4 */
    SEG_A | SEG_F | SEG_G | SEG_C | SEG_D,                  /* 5 */
    SEG_A | SEG_F | SEG_G | SEG_E | SEG_C | SEG_D,          /* 6 */
    SEG_A | SEG_B | SEG_C,                                  /* 7 */
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G,  /* 8 */
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_F | SEG_G,          /* 9 */
};

static void seg_show(uint8_t d, uint8_t dp)
{
    uint8_t on = digit_on[d % 10];
    if (dp) on |= SEG_DP;
    PORTC = (uint8_t)~on;          /* tich cuc muc 0 */
}

/* ---- LED don PD2..PD7, ghi 0 = sang. PD0/PD1 de cho UART ---- */
#define LED_MASK 0xFC
#define LCD_RW   (1 << PD5)       /* luon = 0 */

static void leds_show(uint8_t on_bits)  /* bit 2..7 = LED5..LED10 */
{
    PORTD = (PORTD & ~LED_MASK) | ((uint8_t)~on_bits & LED_MASK & ~LCD_RW);
}

/* ---- UART 9600 8N1 @ 1 MHz: U2X=1, UBRR=12 (sai so 0.2%) ---- */
static void uart_init(void)
{
    UCSRA = (1 << U2X);
    UBRRH = 0;
    UBRRL = 12;
    UCSRB = (1 << RXEN) | (1 << TXEN);
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
}

static void uart_putc(char c)
{
    while (!(UCSRA & (1 << UDRE)));
    UDR = c;
}

static void uart_puts(const char *s)
{
    while (*s) uart_putc(*s++);
}

static void uart_echo(void)
{
    while (UCSRA & (1 << RXC)) uart_putc(UDR);
}

/* ---- ADC kenh 0 (PA0), tham chieu AVCC, chia 8 -> 125 kHz ---- */
static void adc_init(void)
{
    ADMUX  = (1 << REFS0);                               /* AVCC, ADC0 */
    ADCSRA = (1 << ADEN) | (1 << ADPS1) | (1 << ADPS0);  /* /8 */
}

static uint16_t adc_read(void)
{
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));
    return ADCW;
}

int main(void)
{
    /* Tat JTAG (fuse mac dinh dang bat, chiem PC2..PC5): ghi JTD 2 lan trong 4 chu ky */
    uint8_t m = MCUCSR | (1 << JTD);
    MCUCSR = m;
    MCUCSR = m;

    DDRA  = 0x00;                 /* PA0 = ADC input */
    DDRB  = 0x00;                 /* PB0..PB3 (nut PB1..PB4): INPUT, R3 da keo len */
    PORTB = 0x00;
    DDRC  = 0xFF;                 /* LED 7 thanh */
    PORTC = 0xFF;                 /* tat */
    PORTD = (uint8_t)~LCD_RW;     /* LED tat (tru LED8), PD0 keo len noi */
    DDRD  = LED_MASK;             /* PD2..PD7 output, PD0 input */

    uart_init();
    adc_init();

    uart_puts("\r\n=== KIT ATmega16 test (1 MHz RC noi) ===\r\n");
    uart_puts("Giu PB1..PB3: xem LED; giu PB4: doc bien tro\r\n");

    uint8_t count = 0;
    uint8_t chase = 0;
    uint8_t tick  = 0;

    for (;;) {
        uint8_t keys = (uint8_t)~PINB & 0x0F;   /* nhan = 0 (nut PB1..PB4 = PB0..PB3) */

        if (keys & (1 << PB0)) {
            seg_show(1, 0);
            leds_show(0xFC);
        } else if (keys & (1 << PB1)) {
            seg_show(2, 0);
            leds_show(0xA8);
        } else if (keys & (1 << PB2)) {
            seg_show(3, 0);
            leds_show(0x54);
        } else if (keys & (1 << PB3)) {
            uint16_t v = adc_read();                       /* 0..1023 */
            seg_show((uint8_t)((v * 10UL) / 1024), 1);     /* 0..9, cham sang = che do ADC */
            uint8_t lvl = (uint8_t)((v * 7UL) / 1024);     /* 0..6 LED */
            uint8_t bar = 0;
            for (uint8_t i = 0; i < lvl; i++) bar |= (uint8_t)(1 << (2 + i));
            leds_show(bar);
        } else {
            seg_show(count, 0);
            leds_show((uint8_t)(1 << (2 + chase)));
        }

        uart_echo();
        _delay_ms(20);

        if (++tick >= 25) {                 /* ~0.5 s */
            tick = 0;
            if (++chase >= 6) chase = 0;
            if (!keys) {
                if (++count >= 10) count = 0;
                uart_puts("KIT ATmega16 OK ");
                uart_putc('0' + count);
                uart_puts("\r\n");
            }
        }
    }
}
