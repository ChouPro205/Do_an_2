/*
 * Bai 04 - Ngat ngoai INT2 tren PB2 (nut PB3 tren bo SET-HUST)
 *
 * INT0 = PD2, INT1 = PD3 dang noi LED; INT2 = PB2 trung dung nut PB3 nen dung INT2.
 * INT2 chi co ngat theo canh: ISC2 = 0 -> canh xuong (luc nhan nut).
 *
 *   PB3 (BTN3) : moi lan nhan -> ngat -> dem++ (hien tren LED 7 thanh 0..9)
 *   PB1 (BTN1) : bat/tat chong doi. Khi TAT chong doi (cham 7 thanh sang), moi lan
 *        nhan co the dem nhay 2-3 don vi do tiep diem bi doi -> thay ro hien tuong doi phim.
 * LED5..LED7 hien so dem dang nhi phan (3 bit thap).
 */
#include "board.h"
#include "buttons.h"
#include "seg7.h"
#include <avr/interrupt.h>
#include <util/delay.h>

static volatile uint8_t count;
static volatile uint8_t pending;
static volatile uint8_t debounce = 1;

ISR(INT2_vect)
{
    if (debounce) {
        GICR &= (uint8_t)~(1 << INT2);    /* khoa ngat, main xu ly chong doi */
        pending = 1;
    } else {
        count++;                          /* dem moi canh, ke ca canh do doi */
    }
}

static void int2_enable(void)
{
    GIFR = (1 << INTF2);                  /* xoa co cu */
    GICR |= (1 << INT2);
}

int main(void)
{
    board_init();
    seg7_init();

    /* Doi ISC2 phai tat INT2 truoc, doi xong xoa co roi moi bat lai */
    GICR   &= (uint8_t)~(1 << INT2);
    MCUCSR &= (uint8_t)~(1 << ISC2);      /* canh xuong */
    int2_enable();
    sei();

    for (;;) {
        if (pending) {
            _delay_ms(20);
            if (btn_raw() & BTN3) count++;          /* van con nhan -> tinh 1 lan */
            while (btn_raw() & BTN3);               /* cho nha nut */
            _delay_ms(20);
            pending = 0;
            int2_enable();
        }

        if (btn_poll() & BTN1) {
            debounce = !debounce;
            pending = 0;
            int2_enable();
        }

        uint8_t c = count;
        seg7_digit(c % 10, !debounce);
        led_show3(c);
        _delay_ms(10);
    }
}
