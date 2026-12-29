# Những lỗi code có thể làm cháy chân I/O

Chip vẫn nạp được bình thường, nhưng code viết sai có thể làm hỏng chân I/O vĩnh viễn. Sau đây là các trường hợp cụ thể trên KIT này và cách thư viện `firmware/common` tránh chúng.

## 1. Nút nhấn PB1–PB4 (chân PB0–PB3) nối thẳng GND

Bốn nút in nhãn PB1–PB4 trên bo nối vào chân **PB0–PB3** của chip. Nút nối thẳng từ chân xuống GND, không có điện trở nối tiếp. Nếu đặt chân làm output mức 1 rồi nhấn nút thì chân bị chập thẳng xuống GND, dòng vượt xa mức tối đa 40 mA.

→ **Chân PB0–PB3 luôn là input.** `board_init()` đặt `DDRB = 0x00`. Không cần bật pull-up nội vì đã có R3 10k kéo lên.

## 2. Biến trở nối thẳng PA0

Con chạy VR1 nối thẳng vào PA0. Khi xoay sát một đầu thì điện trở còn lại gần 0 Ω. Nếu PA0 là output thì sẽ bị chập lên VCC hoặc xuống GND.

→ **PA0 chỉ dùng làm ADC.** Driver keypad chỉ đụng tới PA1–PA7 (mask `0xFE`), không bật pull-up cho PA0. Pull-up sẽ làm sai số đọc ADC.

## 3. LCD: chân RW = PD5

Khi RW = 1 và E = 1, LCD xuất dữ liệu ra PC0–PC7. Nếu lúc đó Port C đang là output thì hai bên cùng xuất ngược nhau.

- PD5 cũng là LED8, PD7 (E) cũng là LED10. Một chương trình chạy LED bình thường có thể vô tình làm RW = 1 và E = 1 nếu LCD đang cắm.
- → `board_init()` **luôn giữ PD5 = 0**, và `led_write()` không bao giờ ghi vào PD5. Vì vậy LED8 luôn sáng.
- Trong `lcd_init()`, RW được kéo về 0 **trước** khi đặt `DDRC = 0xFF`.
- Muốn đọc busy flag thì phải đặt `DDRC = 0x00` trước khi cho RW = 1. Thư viện này không đọc busy, chỉ dùng delay.

## 4. Port C dùng chung LED 7 thanh và LCD

Không dùng cả hai cùng lúc. Khi dùng LCD thì rút JP2 để tắt anode của LED 7 thanh.

LCD cắm ở J7 dùng cả PC0–PC7 làm bus dữ liệu, nên không nối thêm cảm biến vào Port C. Ví dụ DHT22 nối vào PC7 sẽ kéo chân xuống 0 đúng lúc vi điều khiển đang xuất mức 1 cho D7. Vì vậy DHT22 được đặt ở PA1.

## 5. UART

- PD0 (RX) không đặt output khi đang cắm module USB-UART, vì TX của module cũng đang xuất vào chân này.
- Module USB-UART phải ở mức logic 5 V. TX của AVR xuất 5 V, có thể làm hỏng module 3,3 V.

## 6. Các chân dùng chung trong thư viện

`board_led_mask` cho biết chân LED nào `led_write()` còn được ghi:

| Driver | Lấy chân | Bỏ khỏi mask LED |
|---|---|---|
| `board_init` | PD5 (RW) | luôn bỏ |
| `lcd_init` | PD6 (RS), PD7 (E) | có |
| `buzzer_init` / `pwm_init` | PD4 | có |

Nhờ vậy một bài vừa dùng LCD vừa ghi LED không thể làm hỏng tín hiệu điều khiển LCD.

## 7. Giới hạn khác

- Dòng mỗi chân ≤ 20 mA khi dùng lâu dài, tổng cả chip khoảng 200 mA. LED trên KIT có R 1k: I ≈ (5 − 2) / 1000 ≈ 3 mA mỗi LED, an toàn.
- EEPROM chịu khoảng 100.000 lần ghi. Không ghi EEPROM trong vòng lặp liên tục.
- PB5–PB7 (MOSI/MISO/SCK) không dùng để lái tải mạnh, vì sẽ ảnh hưởng việc nạp.
- Code không bao giờ tự ghi fuse hoặc lock bit.
