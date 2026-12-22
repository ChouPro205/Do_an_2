/*
 * dht.h - driver cam bien nhiet do - do am DHT11 / DHT22 (1-Wire)
 *
 * Mac dinh noi chan OUT cua DHT vao PC7 (J5 / Port-C chan tren cung),
 * VCC = 5V (J7 lo 2 hoac J8-4), GND = 0V (J7 lo 1 hoac J8-6).
 * Rut jumper JP2 khi dung LCD I2C + DHT tren Port C.
 *
 * Dung Timer1 do do rong xung o do phan giai chinh xac 1 us (ho tro ca 1 MHz va 8 MHz),
 * tu dong nhan dien dinh dang DHT11 va DHT22.
 */
#ifndef DHT_H
#define DHT_H

#include "board.h"

#ifndef DHT_PORT
#define DHT_PORT PORTC
#define DHT_DDR  DDRC
#define DHT_PINR PINC
#define DHT_BIT  PC7
#endif

typedef enum {
    DHT_OK = 0,
    DHT_ERR_NO_RESP = 1,
    DHT_ERR_TIMEOUT = 2,
    DHT_ERR_CHECKSUM = 3,
} dht_status_t;

typedef struct {
    int16_t  temp_x10;   /* nhiet do * 10 (vi du 275 = 27.5 C) */
    uint16_t humi_x10;   /* do am * 10    (vi du 650 = 65.0 %) */
    uint8_t  is_dht22;   /* 1 = DHT22/AM2302, 0 = DHT11 */
    uint8_t  raw[5];     /* 5 byte tho doc duoc */
} dht_data_t;

/* Khoi tao chan DHT (input co keo len noi, ho tro tro keo len tren module). */
void dht_init(void);

/* Doc cam bien (mat ~24 ms, tam khoa ngat ~4 ms khi lay mau 40 bit).
 * Khoang cach giua 2 lan doc toi thieu 1 s (DHT11) / 2 s (DHT22). */
dht_status_t dht_read(dht_data_t *out);

#endif
