/*
 * dht.h - driver cam bien nhiet do - do am DHT11 / DHT22 (1-Wire)
 *
 * Mac dinh noi chan OUT cua DHT vao PA1 (J3 chan 2, chan 39 cua chip),
 * VCC = 5V (J8-4), GND = 0V (J8-6).
 * KHONG noi vao Port C khi LCD song song dang cam J7: PC0..PC7 la bus du lieu LCD,
 * DHT va vi dieu khien se cung xuat nguoc nhau tren mot chan.
 *
 * Dung Timer2 do do rong xung o do phan giai chinh xac 1 us (ho tro ca 1 MHz va 8 MHz),
 * tu dong nhan dien dinh dang DHT11 va DHT22.
 */
#ifndef DHT_H
#define DHT_H

#include "board.h"

#ifndef DHT_PORT
#define DHT_PORT PORTA
#define DHT_DDR  DDRA
#define DHT_PINR PINA
#define DHT_BIT  PA1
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
