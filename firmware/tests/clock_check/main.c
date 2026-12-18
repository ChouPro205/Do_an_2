/*
 * clock_check - xuat xung vuong 1 kHz ra PD4 (OC1B) de do bang oscilloscope
 *
 * Timer1 CTC dao OC1B: f = F_CPU / (2 * (1 + OCR1A)) voi OCR1A = 499 -> 1000 Hz
 * neu F_CPU dung bang 1 MHz. Do f thuc te tren PD4 (header JP6 chan 5, hoac chan 18
 * cua chip), suy ra:
 *     F_CPU_thuc = F_CPU * f_do / 1000
 * Chip dang chay RC noi nen sai so vai % la binh thuong (datasheet: +-3% sau hieu chinh
 * tai 5 V, 25 do C). Thach anh 8 MHz se cho sai so rat nho.
 *
 * LED7 (PD4) sang mo vi chan dang dao 1 kHz. LED5 nhay 1 Hz de biet chip dang chay.
 */
#include "board.h"
#include "buzzer.h"
#include <util/delay.h>

int main(void)
{
    board_init();
    buzzer_init();          /* dung lai ham tao tan so cua coi */
    buzzer_tone(1000);

    for (;;) {
        led_write(1 << PD2);
        _delay_ms(500);
        led_write(0);
        _delay_ms(500);
    }
}
