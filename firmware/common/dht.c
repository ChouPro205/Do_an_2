#include "dht.h"
#include <avr/interrupt.h>
#include <util/delay.h>

#define DHT_MASK (1 << DHT_BIT)

/* Prescaler Timer2 (8-bit, 1 lenh in/out) sao cho 1 tick = 1 us:
 *   F_CPU = 1 MHz -> /1 (CS20)
 *   F_CPU = 8 MHz -> /8 (CS21) */
#if F_CPU >= 4000000UL
#define DHT_T2_CS (1 << CS21)
#else
#define DHT_T2_CS (1 << CS20)
#endif

void dht_init(void)
{
    DHT_DDR  &= (uint8_t)~DHT_MASK;
    DHT_PORT |= DHT_MASK;
}

dht_status_t dht_read(dht_data_t *out)
{
    uint8_t b[5] = { 0, 0, 0, 0, 0 };

    /* 1. Tin hieu Start: keo LOW 20 ms (tuong thich ca DHT11 va DHT22) */
    DHT_PORT &= (uint8_t)~DHT_MASK;
    DHT_DDR  |= DHT_MASK;
    _delay_ms(20);

    /* Luu trang thai ngat va Timer2; khoa ngat trong ~4 ms doc 40 bit */
    uint8_t sreg  = SREG;
    uint8_t tccr2 = TCCR2;
    cli();

    TCCR2 = DHT_T2_CS;

    /* 2. Nha bus (input + pull-up) va cho phan hoi tu DHT */
    DHT_DDR  &= (uint8_t)~DHT_MASK;
    DHT_PORT |= DHT_MASK;

    dht_status_t st = DHT_OK;

    /* Cho DHT keo LOW (~20..40 us) */
    TCNT2 = 0;
    while (DHT_PINR & DHT_MASK) {
        if (TCNT2 > 120) { st = DHT_ERR_NO_RESP; goto done; }
    }
    /* Cho DHT giu LOW (~80 us) roi len HIGH */
    TCNT2 = 0;
    while (!(DHT_PINR & DHT_MASK)) {
        if (TCNT2 > 130) { st = DHT_ERR_TIMEOUT; goto done; }
    }
    /* Cho DHT giu HIGH (~80 us) roi keo LOW bat dau bit 0 */
    TCNT2 = 0;
    while (DHT_PINR & DHT_MASK) {
        if (TCNT2 > 130) { st = DHT_ERR_TIMEOUT; goto done; }
    }

    /* 3. Doc 40 bit (5 byte, MSB truoc) - vong lap inline + TCNT2 8-bit
     *    Khong ton overhead goi ham tai 1 MHz:
     *    Bit 0 (~26-28 us HIGH) -> TCNT2 ~22..28; Bit 1 (~70 us HIGH) -> TCNT2 ~64..72 */
    for (uint8_t idx = 0; idx < 5; idx++) {
        uint8_t val = 0;
        for (uint8_t bit = 0; bit < 8; bit++) {
            /* Cho het pha LOW (~50 us) */
            TCNT2 = 0;
            while (!(DHT_PINR & DHT_MASK)) {
                if (TCNT2 > 110) { st = DHT_ERR_TIMEOUT; goto done; }
            }
            /* Do pha HIGH ngay lap tuc (chi tre ~2-5 us tai 1 MHz) */
            TCNT2 = 0;
            while (DHT_PINR & DHT_MASK) {
                if (TCNT2 > 120) { st = DHT_ERR_TIMEOUT; goto done; }
            }
            val <<= 1;
            if (TCNT2 > 45) {
                val |= 1;
            }
        }
        b[idx] = val;
    }

done:
    /* Khoi phuc Timer2 va ngat */
    TCCR2 = tccr2;
    SREG  = sreg;

    if (st != DHT_OK) return st;

    /* 4. Kiem tra checksum */
    uint8_t sum = (uint8_t)(b[0] + b[1] + b[2] + b[3]);
    if (sum != b[4]) return DHT_ERR_CHECKSUM;

    for (uint8_t i = 0; i < 5; i++) out->raw[i] = b[i];

    /* 5. Tu dong phan biet DHT22 vs DHT11:
     *    - DHT22: raw[0..1] la do am * 10 (0..1000) => raw[0] nam trong 0..4
     *    - DHT11: raw[0] la phan nguyen do am (20..95) => raw[0] > 4 */
    if (b[0] <= 4 && (b[2] & 0x7F) <= 4) {
        out->is_dht22 = 1;
        out->humi_x10 = (uint16_t)(((uint16_t)b[0] << 8) | b[1]);
        uint16_t t = (uint16_t)(((uint16_t)(b[2] & 0x7F) << 8) | b[3]);
        out->temp_x10 = (b[2] & 0x80) ? (int16_t)-(int16_t)t : (int16_t)t;
    } else {
        out->is_dht22 = 0;
        uint8_t h_dec = (b[1] <= 9) ? b[1] : 0;
        uint8_t t_dec = (b[3] <= 9) ? b[3] : 0;
        out->humi_x10 = (uint16_t)((uint16_t)b[0] * 10U + h_dec);
        out->temp_x10 = (int16_t)((int16_t)b[2] * 10 + (int16_t)t_dec);
    }

    return DHT_OK;
}
