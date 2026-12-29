# Bảng phân bổ chân I/O

Đối chiếu từ sơ đồ nguyên lý và kiểm tra trên bo. Cột *Lưu ý* là những điều phải tuân theo khi viết code để không làm hỏng chân.

## Port A – header JP3 (chân 1 = PA0 … chân 8 = PA7)

| Chân | Chân chip | Trên KIT | Dùng trong code | Lưu ý |
|---|:-:|---|---|---|
| PA0 / ADC0 | 40 | Con chạy biến trở VR1 (nối thẳng) + C6 | ADC kênh 0 | **Không đặt output, không bật pull-up.** Xoay biến trở sát VCC/GND là chập chân |
| PA1 | 39 | – | **DHT22 (`OUT`)**; keypad cột C1 nếu gắn bàn phím | `J3` chân 2. Không dùng hai thứ cùng lúc |
| PA2 | 38 | – | Keypad cột C2 | |
| PA3 | 37 | – | Keypad cột C3 | |
| PA4 | 36 | – | Keypad hàng R1 | |
| PA5 | 35 | – | Keypad hàng R2 | |
| PA6 | 34 | – | Keypad hàng R3 | |
| PA7 | 33 | – | Keypad hàng R4 | |

## Port B – header J4 (chân 1 = PB0 … chân 8 = PB7). R3 10k kéo lên toàn bộ PB0–PB7

| Chân | Chân chip | Trên KIT | Dùng trong code | Lưu ý |
|---|:-:|---|---|---|
| PB0 / T0 | 1 | Nút PB1 → GND | Nút 1 (`BTN1`) | **Không bao giờ đặt output** |
| PB1 / T1 | 2 | Nút PB2 → GND | Nút 2 (`BTN2`) | **Không bao giờ đặt output** |
| PB2 / INT2 | 3 | Nút PB3 → GND | Nút 3 (`BTN3`), ngắt ngoài INT2 | **Không bao giờ đặt output** |
| PB3 / OC0 | 4 | Nút PB4 → GND | Nút 4 (`BTN4`) | **Không bao giờ đặt output**, vì vậy không dùng được PWM OC0 |
| PB4 / SS | 5 | – | Keypad cột C4 | Tự do, đã có R3 10k kéo lên |
| PB5 / MOSI | 6 | ISP J2-1 | – | Đường nạp, không nối tải mạnh |
| PB6 / MISO | 7 | ISP J2-9 | – | Đường nạp |
| PB7 / SCK | 8 | ISP J2-7 | – | Đường nạp |

## Port C – header J5 (chân 1 = PC0 ở DƯỚI CÙNG … chân 8 = PC7 ở TRÊN CÙNG)

Dùng chung cho LED 7 thanh và LCD. **Không dùng cả hai cùng lúc**: khi dùng LCD thì rút JP2. LCD cắm ở `J7` chiếm cả 8 chân nên không nối thiết bị khác vào `J5`.
PC2–PC5 bị JTAG chiếm nếu fuse JTAGEN còn bật. Code tắt JTAG bằng phần mềm trong `board_init()`.

| Chân | Chân chip | LED 7 thanh | LCD song song `J7` (mặc định) | LCD I2C (build với `-LcdI2C`) |
|---|:-:|:-:|---|---|
| PC0 / SCL | 22 | e | D0 | SCL (`J5` chân 1 – dưới cùng) |
| PC1 / SDA | 23 | d | D1 | SDA (`J5` chân 2 – thứ 2 từ dưới) |
| PC2 / TCK | 24 | c | D2 | – |
| PC3 / TMS | 25 | dp | D3 | – |
| PC4 / TDO | 26 | b | D4 | – |
| PC5 / TDI | 27 | a | D5 | – |
| PC6 / TOSC1 | 28 | f | D6 | – |
| PC7 / TOSC2 | 29 | g | D7 | – |

## Port D – header JP6 (chân 1 = PD0 … chân 8 = PD7)

LED3–LED10 nối PD0–PD7 qua R4 1k, **tích cực mức 0**, cấp nguồn qua jumper JP1.

| Chân | Chân chip | LED | Chức năng khác | Dùng trong code | Lưu ý |
|---|:-:|:-:|---|---|---|
| PD0 / RXD | 14 | LED3 | J8-3 (AVR_RX) qua R15 | UART RX | Không đặt output khi cắm USB-UART |
| PD1 / TXD | 15 | LED4 | J8-2 (AVR_TX) qua R14 | UART TX | |
| PD2 / INT0 | 16 | LED5 | | LED | |
| PD3 / INT1 | 17 | LED6 | | LED | |
| PD4 / OC1B | 18 | LED7 | | LED, PWM, còi | Chân PWM duy nhất còn tự do |
| PD5 / OC1A | 19 | LED8 | LCD RW (J7-5) | Luôn = 0 | **Luôn giữ mức 0**, nên LED8 luôn sáng |
| PD6 / ICP1 | 20 | LED9 | LCD RS (J7-4) | LED / LCD | |
| PD7 / OC2 | 21 | LED10 | LCD E (J7-6) | LED / LCD | |

Vì sao PD5 luôn bằng 0: nếu RW = 1 và E = 1 thì LCD xuất dữ liệu ra PC0–PC7. Lúc đó nếu Port C đang là output (LED 7 thanh hoặc ghi LCD) thì hai bên cùng xuất, gây chập. LCD có thể vẫn cắm ở J7 khi chạy bài LED, nên `board_init()` luôn giữ PD5 = 0 cho an toàn.

## Đầu nối

### J2 – ISP (chuẩn Atmel 10 chân)

| Chân | Tín hiệu | Chân | Tín hiệu |
|:-:|---|:-:|---|
| 1 | MOSI (PB5) | 2 | VCC |
| 3 | NC | 4 | GND |
| 5 | RESET | 6 | GND |
| 7 | SCK (PB7) | 8 | GND |
| 9 | MISO (PB6) | 10 | GND |

### J8 – UART

| Chân | Tín hiệu |
|:-:|---|
| 1 | – |
| 2 | AVR_TX (PD1) qua R14 100 Ω → nối RX của module |
| 3 | AVR_RX (PD0) qua R15 100 Ω → nối TX của module |
| 4 | VCC (nối thẳng 5 V của KIT) |
| 5 | – |
| 6 | GND |

### J7 – LCD 16x2

| Chân | Tín hiệu | Chân | Tín hiệu |
|:-:|---|:-:|---|
| 1 | VSS (GND) | 9–14 | D2–D7 (PC2–PC7) |
| 2 | VDD (5 V) | 15 | A (đèn nền +), **không nối** |
| 3 | V0, qua R5 xuống GND | 16 | K (đèn nền −), **không nối** |
| 4 | RS (PD6) | | |
| 5 | RW (PD5) | | |
| 6 | E (PD7) | | |
| 7–8 | D0–D1 (PC0–PC1) | | |

### Jumper

| Jumper | Chức năng |
|---|---|
| JP1 | Cấp VCC cho dãy LED đơn. Rút ra thì tắt toàn bộ LED đơn |
| JP2 | Cấp VCC cho anode LED 7 thanh. **Rút ra khi dùng LCD** |

## Tài nguyên ngoại vi trong chip

| Ngoại vi | Chân | Dùng được? |
|---|---|---|
| INT0 / INT1 | PD2 / PD3 | Có, nhưng trên bo chỉ nối LED, không có nút |
| INT2 | PB2 | Có, trùng nút PB3 (dùng ở bài 04) |
| OC0 (PWM Timer0) | PB3 | **Không**: trùng nút PB4 |
| OC1A | PD5 | **Không**: là RW của LCD |
| OC1B | PD4 | Có (bài 06, 11) |
| OC2 | PD7 | Chỉ khi không dùng LCD |
| ADC0 | PA0 | Có (biến trở) |
| USART | PD0/PD1 | Có (J8) |
