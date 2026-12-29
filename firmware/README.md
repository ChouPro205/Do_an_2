# Firmware

Viết bằng C (avr-gcc, avr-libc) cho ATmega16. Mặc định `F_CPU = 1 MHz` (RC nội, fuse mặc định).

## Cấu trúc

| Thư mục | Nội dung |
|---|---|
| `common/` | Thư viện dùng chung. Khi build được đóng gói thành `libkit.a`, nên bài nào chỉ link phần nó dùng |
| `labs/` | Các bài thực hành, mỗi bài một thư mục có `main.c` và `README.md` |
| `tests/` | Chương trình kiểm tra phần cứng: `test_kit` (sau khi hàn), `test_7seg` (từng đoạn LED 7 thanh), `clock_check` (đo clock) |

## Thư viện `common/`

| File | Chức năng |
|---|---|
| `board.h/.c` | Mô tả chân KIT, `board_init()` tắt JTAG và đặt hướng chân an toàn, `led_write()` |
| `buttons` | Đọc B1–B4, chống dội, phát hiện cạnh nhấn |
| `seg7` | LED 7 thanh anode chung |
| `lcd` | LCD 16x2 HD44780 song song 8 bit ở `J7` (mặc định) hoặc qua I2C PCF8574 (`-LcdI2C`), ký tự CGRAM |
| `dht` | Cảm biến DHT11/DHT22 ở PA1, đo độ rộng xung bằng Timer2 |
| `uart` | USART 9600 8N1, nhận bằng ngắt + bộ đệm vòng, đếm lỗi |
| `adc` | ADC 10 bit, tham chiếu AVCC, đổi ra mV |
| `tick` | Timer0 CTC 1 ms, `millis()` |
| `keypad` | Quét bàn phím 4x4 (PA1–PA7, PB4). Chưa thử trên phần cứng vì không có bàn phím; trùng PA1 với DHT22 |
| `buzzer` | Còi ở PD4, tạo tần số bằng Timer1 |
| `pwm` | Fast PWM 8 bit trên OC1B (PD4) |
| `fmt` | Đổi số ra chuỗi (thay `printf`) |

Mọi bài đều gọi `board_init()` đầu tiên. Các quy tắc an toàn (không đặt output cho PB0–PB3 và PA0, luôn giữ PD5 = 0…) được giải thích trong [docs/kien-thuc/03-luu-y-phan-cung-khi-viet-code.md](../docs/kien-thuc/03-luu-y-phan-cung-khi-viet-code.md).

## Build

```powershell
# Windows (từ thư mục gốc repo)
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\05_timer
powershell -ExecutionPolicy Bypass -File tools\build.ps1 -All
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\05_timer -FCpu 8000000UL   # chỉ khi đã đổi fuse
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\08_lcd -LcdI2C             # LCD gắn module I2C
```

```sh
# Linux / Git Bash có make (từ thư mục firmware/)
make LAB=labs/05_timer
make LAB=labs/05_timer flash
make all-labs
```

## Dung lượng (F_CPU = 1 MHz, avr-gcc 7.3.0, -Os)

| Chương trình | Flash | RAM |
|---|---:|---:|
| 01_gpio_led | 552 B | 2 B |
| 02_button | 422 B | 4 B |
| 03_seg7 | 504 B | 12 B |
| 04_ext_int | 568 B | 6 B |
| 05_timer | 510 B | 5 B |
| 06_pwm | 474 B | 4 B |
| 07_uart | 1846 B | 103 B |
| 08_lcd | 1650 B | 8 B |
| 09_adc_lcd | 1874 B | 74 B |
| 11_buzzer | 838 B | 4 B |
| 12_demo_menu | 3762 B | 76 B |
| 13_dht_lcd | 2574 B | 76 B |

ATmega16 có 16 KB Flash và 1 KB SRAM.
