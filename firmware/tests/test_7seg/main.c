/*
 * test_7seg - chan doan LED 7 thanh tung doan
 * Fuse mac dinh (RC 1 MHz, JTAG bat -> tat bang phan mem).
 *
 * Moi vong:
 *   1) Sang TAT CA 8 doan ("8.") trong 2 s
 *   2) Sang TUNG doan, moi doan 1 s, theo thu tu:
 *        a (tren) -> b (tren phai) -> c (duoi phai) -> d (duoi)
 *        -> e (duoi trai) -> f (tren trai) -> g (giua) -> dp (cham)
 *      LED don PD2..PD7 sang tuong ung so thu tu buoc (1..6), buoc 7/8 sang het.
 *   3) Tat het 1 s
 *
 * a=PC5 b=PC4 c=PC2 d=PC1 e=PC0 f=PC6 g=PC7 dp=PC3, ghi 0 = sang.
 * PD5 (RW cua LCD o J7) luon = 0 de LCD khong xuat nguoc ra Port C -> LED8 luon sang.
 */
#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

static const uint8_t seg_order[8] = {
    1 << PC5, /* a  */
    1 << PC4, /* b  */
    1 << PC2, /* c  */
    1 << PC1, /* d  */
    1 << PC0, /* e  */
    1 << PC6, /* f  */
    1 << PC7, /* g  */
    1 << PC3, /* dp */
};

static void leds_step(uint8_t n)   /* n = 0..8: so LED don sang */
{
    uint8_t on = 0;
    for (uint8_t i = 0; i < n && i < 6; i++) on |= (uint8_t)(1 << (2 + i));
    PORTD = (PORTD & 0x03) | ((uint8_t)~on & 0xFC & ~(1 << PD5));
}

int main(void)
{
    uint8_t m = MCUCSR | (1 << JTD);
    MCUCSR = m;
    MCUCSR = m;

    DDRA = 0x00;               /* PA0 bien tro: input */
    DDRB = 0x00;               /* PB1..PB4 nut: input */
    DDRC = 0xFF;
    PORTC = 0xFF;
    PORTD = (uint8_t)~(1 << PD5);
    DDRD = 0xFC;               /* PD0 input */

    for (;;) {
        PORTC = 0x00;          /* tat ca doan sang */
        leds_step(6);
        _delay_ms(2000);

        for (uint8_t i = 0; i < 8; i++) {
            PORTC = (uint8_t)~seg_order[i];
            leds_step(i + 1);
            _delay_ms(1000);
        }

        PORTC = 0xFF;
        leds_step(0);
        _delay_ms(1000);
    }
}
