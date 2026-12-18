/*
 * Bai 11 - Coi (buzzer) qua transistor tren PD4, tao tan so bang Timer1 CTC
 *
 *   f = F_CPU / (2 * N * (1 + OCR1A)); 1 MHz, N = 1, 262 Hz -> OCR1A = 1907
 *
 *   B1: Do (262 Hz)   B2: Re (294 Hz)   B3: Mi (330 Hz)
 *   B4: chay thang am Do -> Do cao
 * Giu nut thi coi keu, nha thi tat. LED 7 thanh hien so not (1..8). Can cam JP2.
 * Coi tich cuc (co mach dao dong san) van keu nhung am bi rung; coi thu dong
 * moi phat dung tan so.
 */
#include "board.h"
#include "buttons.h"
#include "seg7.h"
#include "buzzer.h"
#include <avr/pgmspace.h>
#include <util/delay.h>

static const uint16_t scale[8] PROGMEM = { 262, 294, 330, 349, 392, 440, 494, 523 };

static void play_note(uint8_t i, uint16_t ms)
{
    seg7_digit((uint8_t)(i + 1), 0);
    buzzer_beep(pgm_read_word(&scale[i]), ms);
}

int main(void)
{
    board_init();
    seg7_init();
    buzzer_init();

    play_note(0, 100);
    play_note(7, 100);
    seg7_off();

    uint8_t playing = 0xFF;

    for (;;) {
        btn_poll();
        uint8_t b = btn_state();
        uint8_t want = 0xFF;

        if (b & BTN1) want = 0;
        else if (b & BTN2) want = 1;
        else if (b & BTN3) want = 2;

        if (b & BTN4) {
            for (uint8_t i = 0; i < 8; i++) {
                play_note(i, 250);
                _delay_ms(50);
            }
            seg7_off();
            continue;
        }

        if (want != playing) {
            playing = want;
            if (want == 0xFF) {
                buzzer_off();
                seg7_off();
            } else {
                buzzer_tone(pgm_read_word(&scale[want]));
                seg7_digit((uint8_t)(want + 1), 0);
            }
        }
        _delay_ms(10);
    }
}
