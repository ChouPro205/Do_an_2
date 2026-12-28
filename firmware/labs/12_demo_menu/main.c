/*
 * Bai 12 - Chuong trinh demo tich hop (FR8): menu chon chuc nang tren LCD
 *
 * Phan cung: LCD I2C o PC0/PC1 (rut JP2), keypad 4x4, coi o PD4, USB-UART o J8 (tuy chon).
 *
 * Dieu khien menu:
 *   B1: len    B2: xuong    B3: chon    B4: thoat ve menu (trong moi chuc nang)
 *
 * Chuc nang:
 *   1 LED chay   - LED5/LED6 nhay, toc do theo bien tro
 *   2 Von ke     - ADC kenh 0
 *   3 PWM LED7   - do sang theo bien tro
 *   4 Ban phim   - hien phim, coi bip
 *   5 UART       - hien ky tu nhan tu may tinh, phan hoi lai
 *   6 Bam gio    - Timer0 1 ms; B1 chay/dung, B2 ve 0
 *   7 Coi        - B1/B2/B3 = Do/Mi/Sol
 *   8 Thong tin  - F_CPU, thoi gian chay
 */
#include "board.h"
#include "buttons.h"
#include "lcd.h"
#include "adc.h"
#include "uart.h"
#include "keypad.h"
#include "buzzer.h"
#include "pwm.h"
#include "tick.h"
#include "fmt.h"
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <util/delay.h>

#define POLL_MS 10

/* ------------------------------------------------------------------ */
static const char m1[] PROGMEM = "1.LED chay";
static const char m2[] PROGMEM = "2.Von ke ADC";
static const char m3[] PROGMEM = "3.PWM do sang";
static const char m4[] PROGMEM = "4.Ban phim 4x4";
static const char m5[] PROGMEM = "5.UART echo";
static const char m6[] PROGMEM = "6.Bam gio";
static const char m7[] PROGMEM = "7.Coi buzzer";
static const char m8[] PROGMEM = "8.Thong tin KIT";
static PGM_P const menu[] PROGMEM = { m1, m2, m3, m4, m5, m6, m7, m8 };
#define N_MENU ((uint8_t)(sizeof(menu) / sizeof(menu[0])))

static void title(const char *s1, const char *s2)
{
    lcd_clear();
    lcd_goto(0, 0);
    lcd_puts_P(s1);
    if (s2) {
        lcd_goto(1, 0);
        lcd_puts_P(s2);
    }
}

/* Tra ve 1 neu nhan B4 (thoat). Luu nut vua nhan vao *pressed. */
static uint8_t poll_exit(uint8_t *pressed)
{
    _delay_ms(POLL_MS);
    uint8_t p = btn_poll();
    if (pressed) *pressed = p;
    return (p & BTN4) != 0;
}

/* ------------------------------------------------------------------ */
static void app_led(void)
{
    title(PSTR("LED chay"), PSTR("VR1: toc do"));
    uint8_t i = 0;
    uint32_t last = 0;
    while (!poll_exit(0)) {
        uint16_t period = (uint16_t)(50 + (adc_read(POT_ADC_CH) >> 1));   /* 50..561 ms */
        if (millis() - last >= period) {
            last = millis();
            led_show3((uint8_t)(1 << i));        /* LED5 <-> LED6 (PD4 dang danh cho coi) */
            i ^= 1;
        }
    }
    led_write(0);
}

static void app_volt(void)
{
    title(PSTR("Von ke ADC0"), 0);
    char buf[8];
    while (!poll_exit(0)) {
        uint16_t raw = adc_read_avg(POT_ADC_CH, 8);
        lcd_goto(1, 0);
        lcd_put_u16(raw, 4);
        lcd_puts_P(PSTR("   "));
        fmt_volt(buf, adc_to_mv(raw));
        lcd_puts(buf);
        lcd_puts_P(PSTR(" V  "));
    }
}

static void app_pwm(void)
{
    title(PSTR("PWM LED7 (PD4)"), 0);
    pwm_init();
    uint8_t n = 0;
    while (!poll_exit(0)) {
        uint8_t duty = (uint8_t)(adc_read(POT_ADC_CH) >> 2);
        pwm_set(duty);
        if (++n >= 10) {
            n = 0;
            lcd_goto(1, 0);
            lcd_puts_P(PSTR("Duty: "));
            lcd_put_u16((uint16_t)((uint16_t)duty * 100 / 255), 3);
            lcd_putc('%');
        }
    }
    pwm_stop();
    buzzer_init();      /* tra PD4 ve cho coi */
}

static void app_keypad(void)
{
    title(PSTR("Ban phim 4x4"), PSTR("Phim: "));
    uint8_t col = 6;
    while (!poll_exit(0)) {
        char k = keypad_poll();
        if (k) {
            if (col >= 16) {
                lcd_fill(1, 6, 10, ' ');
                col = 6;
            }
            lcd_goto(1, col++);
            lcd_putc(k);
            buzzer_beep(1000, 30);
        }
    }
}

static void app_uart(void)
{
    title(PSTR("UART 9600 8N1"), 0);
    uart_puts_P(PSTR("\r\n[DEMO] Go ky tu bat ky, KIT se phan hoi\r\n"));
    uint8_t col = 0;
    while (!poll_exit(0)) {
        int16_t c;
        while ((c = uart_getc()) >= 0) {
            uart_putc((char)c);
            if (c < ' ' || c > '~') continue;
            if (col >= 16) {
                lcd_fill(1, 0, 16, ' ');
                col = 0;
            }
            lcd_goto(1, col++);
            lcd_putc((char)c);
        }
    }
}

static void app_stopwatch(void)
{
    title(PSTR("Bam gio  B1 B2"), 0);
    uint32_t start = millis();
    uint32_t acc = 0;
    uint8_t run = 0;
    uint8_t p;
    while (!poll_exit(&p)) {
        if (p & BTN1) {
            if (run) acc += millis() - start; else start = millis();
            run = !run;
        }
        if (p & BTN2) {
            acc = 0;
            start = millis();
        }
        uint32_t t = acc + (run ? millis() - start : 0);
        uint16_t cs = (uint16_t)(t / 10 % 100);
        uint16_t s  = (uint16_t)(t / 1000 % 60);
        uint16_t m  = (uint16_t)(t / 60000 % 100);
        lcd_goto(1, 0);
        lcd_put_u16(m, 2);  lcd_putc(':');
        lcd_put_u16(s, 2);  lcd_putc('.');
        lcd_put_u16(cs, 2);
        lcd_puts_P(run ? PSTR(" chay ") : PSTR(" dung "));
    }
}

static void app_buzzer(void)
{
    title(PSTR("Coi: B1 B2 B3"), PSTR("Do  Mi  Sol"));
    uint16_t playing = 0;
    while (!poll_exit(0)) {
        uint8_t b = btn_state();
        uint16_t f = (b & BTN1) ? 262 : (b & BTN2) ? 330 : (b & BTN3) ? 392 : 0;
        if (f != playing) {
            playing = f;
            buzzer_tone(f);
        }
    }
    buzzer_off();
}

static void app_info(void)
{
    char buf[8];
    title(PSTR("ATmega16 "), 0);
    fmt_u16(buf, (uint16_t)(F_CPU / 1000000UL), 0, ' ');
    lcd_puts(buf);
    lcd_puts_P(PSTR(" MHz"));
    while (!poll_exit(0)) {
        lcd_goto(1, 0);
        lcd_puts_P(PSTR("Uptime "));
        lcd_put_u16((uint16_t)(millis() / 1000), 5);
        lcd_putc('s');
    }
}

typedef void (*app_fn)(void);
static const app_fn apps[N_MENU] PROGMEM = {
    app_led, app_volt, app_pwm, app_keypad, app_uart, app_stopwatch, app_buzzer, app_info
};

/* ------------------------------------------------------------------ */
static void draw_menu(uint8_t sel)
{
    uint8_t next = (uint8_t)((sel + 1) % N_MENU);
    lcd_clear();
    lcd_goto(0, 0);
    lcd_putc('>');
    lcd_puts_P((PGM_P)pgm_read_word(&menu[sel]));
    lcd_goto(1, 1);
    lcd_puts_P((PGM_P)pgm_read_word(&menu[next]));
}

int main(void)
{
    board_init();
    lcd_init();
    adc_init();
    uart_init();
    keypad_init();
    buzzer_init();
    tick_init();
    sei();

    title(PSTR("KIT ATmega16 DA2"), PSTR("B1/B2 chon, B3 OK"));
    uart_puts_P(PSTR("\r\n=== KIT ATmega16 - demo tich hop ===\r\n"));
    buzzer_beep(880, 80);
    _delay_ms(1500);

    uint8_t sel = 0;
    draw_menu(sel);

    for (;;) {
        _delay_ms(POLL_MS);
        uint8_t p = btn_poll();

        if (p & BTN1) {
            sel = (uint8_t)(sel ? sel - 1 : N_MENU - 1);
            draw_menu(sel);
        } else if (p & BTN2) {
            sel = (uint8_t)((sel + 1) % N_MENU);
            draw_menu(sel);
        } else if (p & BTN3) {
            app_fn fn = (app_fn)pgm_read_word(&apps[sel]);
            fn();
            draw_menu(sel);
        }
    }
}
