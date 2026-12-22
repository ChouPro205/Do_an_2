#include "lcd.h"
#include "fmt.h"
#include <util/delay.h>

#if LCD_USE_I2C

/* ============================================================================
 * Driver LCD 16x2 qua module I2C PCF8574 / PCF8574A (TWI phan cung ATmega16)
 *   SCL = PC0 (J5 chan 1), SDA = PC1 (J5 chan 2)
 *   Anh xa PCF8574 chuan: P0=RS, P1=RW, P2=E, P3=Backlight, P4..P7=D4..D7
 * ============================================================================ */
#define LCD_PIN_RS  (1 << 0)
#define LCD_PIN_RW  (1 << 1)
#define LCD_PIN_EN  (1 << 2)
#define LCD_PIN_BL  (1 << 3)

#define TWI_TIMEOUT 5000U

static uint8_t lcd_i2c_addr = 0x27;   /* tu dong cap nhat trong lcd_init() */
static uint8_t lcd_i2c_found = 0;     /* dia chi tim thay (0 = khong ACK) */
static uint8_t lcd_bl_mask = LCD_PIN_BL;

static uint8_t twi_wait(void)
{
    uint16_t t = TWI_TIMEOUT;
    while (!(TWCR & (1 << TWINT))) {
        if (--t == 0) return 0;
    }
    return 1;
}

static void twi_init(void)
{
    /* Bat keo len noi ho tro PC0 (SCL), PC1 (SDA); module I2C da co tro 4.7k ngoai */
    DDRC  &= (uint8_t)~((1 << PC0) | (1 << PC1));
    PORTC |= (1 << PC0) | (1 << PC1);

    TWSR = 0x00;   /* Prescaler = 1 */
    /* 1 MHz -> TWBR=12 (~25 kHz); 8 MHz -> TWBR=32 (~100 kHz).
     * PCF8574 hoat dong on dinh <= 100 kHz, TWBR >= 10 theo khuyen cao datasheet. */
#if F_CPU >= 4000000UL
    TWBR = (uint8_t)(((F_CPU / 100000UL) - 16UL) / 2UL);
#else
    TWBR = 12;
#endif
    TWCR = (1 << TWEN);
}

static uint8_t twi_start_write(uint8_t addr7)
{
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    if (!twi_wait()) return 0;
    uint8_t st = TWSR & 0xF8;
    if (st != 0x08 && st != 0x10) return 0;   /* START / RepSTART */

    TWDR = (uint8_t)(addr7 << 1);             /* SLA+W */
    TWCR = (1 << TWINT) | (1 << TWEN);
    if (!twi_wait()) return 0;
    return (TWSR & 0xF8) == 0x18;             /* SLA+W ACK */
}

static uint8_t twi_write_byte(uint8_t data)
{
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    if (!twi_wait()) return 0;
    return (TWSR & 0xF8) == 0x28;             /* DATA ACK */
}

static void twi_stop(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
    uint16_t t = TWI_TIMEOUT;
    while ((TWCR & (1 << TWSTO)) && --t) { }
    _delay_us(10);   /* dam bao t_BUF >= 4.7 us truoc START tiep theo */
}

static uint8_t twi_probe(uint8_t addr7)
{
    uint8_t ok = twi_start_write(addr7);
    twi_stop();
    _delay_us(50);
    return ok;
}

static void pcf_write(uint8_t b)
{
    if (twi_start_write(lcd_i2c_addr)) {
        twi_write_byte(b);
    }
    twi_stop();
}

static void lcd_write_nibble(uint8_t high_nibble, uint8_t rs)
{
    uint8_t base = (uint8_t)((high_nibble & 0xF0) | lcd_bl_mask | (rs ? LCD_PIN_RS : 0));
    /* Dat RS, RW=0 va D4..D7 on dinh TRUOC khi keo E len 1 (dam bao t_AS >= 40 ns) */
    pcf_write(base);
    pcf_write((uint8_t)(base | LCD_PIN_EN));
    _delay_us(5);
    pcf_write(base);
    _delay_us(50);
}

static void lcd_write(uint8_t v, uint8_t rs)
{
    lcd_write_nibble(v & 0xF0, rs);
    lcd_write_nibble((uint8_t)(v << 4), rs);
}

void lcd_cmd(uint8_t c)
{
    lcd_write(c, 0);
    if (c <= 0x03) _delay_ms(2);
}

void lcd_init(void)
{
    twi_init();
    _delay_ms(50);

    /* Tu dong do dia chi PCF8574 (0x27) hoac PCF8574A (0x3F), sau do quet day chuan */
    lcd_i2c_found = 0;
    if (twi_probe(0x27)) {
        lcd_i2c_addr = 0x27; lcd_i2c_found = 0x27;
    } else if (twi_probe(0x3F)) {
        lcd_i2c_addr = 0x3F; lcd_i2c_found = 0x3F;
    } else {
        for (uint8_t a = 0x20; a <= 0x27 && !lcd_i2c_found; a++) {
            if (twi_probe(a)) { lcd_i2c_addr = a; lcd_i2c_found = a; }
        }
        for (uint8_t a = 0x38; a <= 0x3F && !lcd_i2c_found; a++) {
            if (twi_probe(a)) { lcd_i2c_addr = a; lcd_i2c_found = a; }
        }
    }

    lcd_bl_mask = LCD_PIN_BL;
    pcf_write(lcd_bl_mask);         /* bat den nen */
    _delay_ms(10);

    /* Trinh tu khoi tao HD44780 che do 4-bit theo datasheet */
    lcd_write_nibble(0x30, 0); _delay_ms(5);
    lcd_write_nibble(0x30, 0); _delay_us(200);
    lcd_write_nibble(0x30, 0); _delay_us(200);
    lcd_write_nibble(0x20, 0); _delay_us(200);   /* chuyen sang 4-bit */

    lcd_cmd(0x28);   /* 4-bit, 2 dong, font 5x8 */
    lcd_cmd(0x08);   /* tat hien thi */
    lcd_cmd(0x01);   /* xoa man hinh */
    lcd_cmd(0x06);   /* tu tang con tro, khong dich man hinh */
    lcd_cmd(0x0C);   /* bat hien thi, tat con tro */
}

uint8_t lcd_i2c_detected_addr(void)
{
    return lcd_i2c_found;
}

void lcd_backlight(uint8_t on)
{
    lcd_bl_mask = on ? LCD_PIN_BL : 0;
    pcf_write(lcd_bl_mask);
}

#else

/* ============================================================================
 * Driver LCD 16x2 song song 8-bit cam thang vao J7
 *   RS=PD6, RW=PD5 (luon = 0), E=PD7, D0..D7=PC0..PC7
 * ============================================================================ */
#define LCD_RS (1 << PD6)
#define LCD_RW (1 << PD5)
#define LCD_E  (1 << PD7)

static void lcd_write(uint8_t v, uint8_t rs)
{
    if (rs) PORTD |= LCD_RS; else PORTD &= (uint8_t)~LCD_RS;
    PORTD &= (uint8_t)~LCD_RW;           /* luon o che do ghi */
    PORTC = v;
    PORTD |= LCD_E;                       /* xung E >= 450 ns */
    _delay_us(1);
    PORTD &= (uint8_t)~LCD_E;
    _delay_us(50);                        /* lenh thuong can 37 us */
}

void lcd_cmd(uint8_t c)
{
    lcd_write(c, 0);
    if (c <= 0x03) _delay_ms(2);          /* clear/home can 1.52 ms */
}

void lcd_init(void)
{
    /* LCD giu PD6, PD7 -> khong cho led_write() dong vao nua */
    board_led_mask &= (uint8_t)~(LCD_RS | LCD_RW | LCD_E);

    /* RW = 0 TRUOC roi moi cho Port C xuat, tranh hai ben cung xuat */
    PORTD &= (uint8_t)~(LCD_RS | LCD_RW | LCD_E);
    DDRD  |= LCD_RS | LCD_RW | LCD_E;
    PORTC = 0x00;
    DDRC  = 0xFF;

    _delay_ms(50);                        /* cho LCD on dinh sau khi cap nguon */
    lcd_write(0x30, 0); _delay_ms(5);     /* trinh tu khoi tao theo datasheet */
    lcd_write(0x30, 0); _delay_us(150);
    lcd_write(0x30, 0);

    lcd_cmd(0x38);   /* 8 bit, 2 dong, font 5x8 */
    lcd_cmd(0x08);   /* tat hien thi */
    lcd_cmd(0x01);   /* xoa man hinh */
    lcd_cmd(0x06);   /* tu tang con tro, khong dich man hinh */
    lcd_cmd(0x0C);   /* bat hien thi, tat con tro */
}

uint8_t lcd_i2c_detected_addr(void)
{
    return lcd_i2c_found;
}

void lcd_backlight(uint8_t on)
{
    lcd_bl_mask = on ? LCD_PIN_BL : 0;
    pcf_write(lcd_bl_mask);
}

#endif

void lcd_clear(void)
{
    lcd_cmd(0x01);
}

void lcd_goto(uint8_t row, uint8_t col)
{
    lcd_cmd((uint8_t)(0x80 | ((row ? 0x40 : 0x00) + (col & 0x0F))));
}

void lcd_putc(char c)
{
    lcd_write((uint8_t)c, 1);
}

void lcd_puts(const char *s)
{
    while (*s) lcd_putc(*s++);
}

void lcd_puts_P(const char *s)
{
    char c;
    while ((c = (char)pgm_read_byte(s++)) != 0) lcd_putc(c);
}

void lcd_put_u16(uint16_t v, uint8_t width)
{
    char buf[8];
    fmt_u16(buf, v, width, ' ');
    lcd_puts(buf);
}

void lcd_fill(uint8_t row, uint8_t col, uint8_t n, char c)
{
    lcd_goto(row, col);
    while (n--) lcd_putc(c);
}

void lcd_create_char(uint8_t idx, const uint8_t *pattern_P)
{
    lcd_cmd((uint8_t)(0x40 | ((idx & 0x07) << 3)));   /* dia chi CGRAM */
    for (uint8_t i = 0; i < 8; i++) lcd_write(pgm_read_byte(&pattern_P[i]), 1);
    lcd_cmd(0x80);                                      /* quay ve DDRAM */
}
