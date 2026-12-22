# Lắp ngoại vi gắn ngoài

Luôn **rút nguồn** trước khi cắm hoặc rút ngoại vi.

## 1. LCD 16x2 I2C (PCF8574 – cấu hình mặc định `LCD_USE_I2C=1`)

1. Rút jumper **JP2** để tắt LED 7 thanh (PC0/PC1 dùng chung).
2. Nối 4 dây Dupont cái–cái từ module I2C sau lưng LCD vào KIT:
   - `GND` → `J8` chân 6 (`0V`)
   - `VCC` → `J8` chân 4 (`5V`)
   - `SDA` → `J5` (`Port-C`) chân 2 từ dưới lên (`PC1`)
   - `SCL` → `J5` (`Port-C`) chân 1 dưới cùng (`PC0`)
3. Cấp nguồn, xoay biến trở xanh ở mặt sau module I2C chỉnh độ tương phản, nạp bài `08_lcd`.

*(Nếu dùng LCD song song 8 bit cắm thẳng vào `J7`, build với `-DLCD_USE_I2C=0`: chân 1 `VSS` trùng lỗ dưới cùng của `J7`, độ tương phản qua `R5 = 1k`, chân 15/16 không nối.)*

## 2. Bàn phím ma trận 4x4

Bàn phím 8 chân thường có thứ tự R1 R2 R3 R4 C1 C2 C3 C4 (nhìn từ mặt phím, trái sang phải). Port A chỉ còn 7 chân trống vì PA0 đã nối biến trở, còn trên Port B các chân PB0–PB3 đã gắn nút PB1–PB4 nên cột C4 đi sang **PB4 (`J4` chân 5)**.

| Chân bàn phím | Tín hiệu | Nối vào KIT |
|:-:|---|---|
| 1 | R1 | `J3` (`Port-A`) chân 5 (PA4) |
| 2 | R2 | `J3` (`Port-A`) chân 6 (PA5) |
| 3 | R3 | `J3` (`Port-A`) chân 7 (PA6) |
| 4 | R4 | `J3` (`Port-A`) chân 8 (PA7) |
| 5 | C1 | `J3` (`Port-A`) chân 2 (PA1) |
| 6 | C2 | `J3` (`Port-A`) chân 3 (PA2) |
| 7 | C3 | `J3` (`Port-A`) chân 4 (PA3) |
| 8 | C4 | `J4` (`Port-B`) chân 5 (PB4) |

**Không nối gì vào `J3` chân 1 (PA0) và không nối vào `J4` chân 1–4 (nút PB1–PB4).**

Kiểm tra bằng bài `10_keypad`. Nếu phím hiện sai vị trí (ví dụ nhấn 1 ra A), có thể bàn phím đang cắm ngược chiều. Khi đó đảo lại dây, hoặc sửa bảng `keymap` trong `firmware/common/keypad.c`.

Vì sao không bị chập khi nhấn nhiều phím cùng lúc: mỗi lần quét chỉ một hàng được kéo xuống 0, các hàng còn lại để input (trở kháng cao). Các cột luôn là input có pull-up.

## 3. Còi qua transistor (PD4)

```
            VCC (5 V)
              │
           ┌──┴──┐
           │ còi │  (+) lên VCC
           └──┬──┘
              │
              C
PD4 ──[1k]──B    NPN (2N3904 / C1815 / S8050)
              E
              │
             GND
```

- PD4 lấy từ `J6` (`Port-D`) chân 5. VCC và GND lấy từ `J8` chân 4 và chân 6, vì header `J3–J6` không có chân nguồn.
- Còi thụ động: phát đúng tần số (bài 11). Còi tích cực: kêu một tần số cố định, nên dùng `buzzer_on()` / `buzzer_off()`.
- LED7 trên bo cũng nối PD4, nên LED7 sẽ sáng hoặc nháy theo còi. Đây là bình thường.
- Khi chạy bài 06 (PWM) mà còi vẫn nối thì còi sẽ rít ở 3,9 kHz. Nên tháo còi ra khi chạy bài này.

## 4. Module USB-UART (J8)

| Module | J8 |
|---|---|
| TXD | chân 3 (AVR_RX) |
| RXD | chân 2 (AVR_TX) |
| GND | chân 6 |
| 5V | **Không nối** nếu đã cắm adapter |

- Module phải đặt ở **mức logic 5 V**, vì TX của AVR xuất 5 V.
- Chân 4 của J8 nối thẳng VCC của KIT. Không được cấp hai nguồn 5 V cùng lúc.
- Khi đang cắm module, không đặt PD0 làm output.
- Terminal: 9600 baud, 8 bit, không parity, 1 stop bit (9600 8N1).

## 5. Cảm biến nhiệt độ – độ ẩm DHT22 (PC7)

Module DHT22 3 chân (`+`, `-`, `OUT`, đã có điện trở kéo lên trên mạch module):

| Chân DHT22 | Nối vào KIT |
|---|---|
| `OUT` (DATA) | `J5` (`Port-C`) chân 8 trên cùng (`PC7`) |
| `+` (VCC) | `5V` (`J7` lỗ 2 từ dưới lên, hoặc chia từ `J8` chân 4 qua breadboard) |
| `-` (GND) | `GND` (`J7` lỗ 1 dưới cùng cạnh chữ `No.`, hoặc chia từ `J8` chân 6) |

- Luôn **rút jumper `JP2`** để tắt LED 7 thanh dùng chung Port C.
- Kiểm tra bằng bài `13_dht_lcd` (hiển thị nhiệt độ, độ ẩm lên LCD 1602 I2C và gửi log UART; bấm `PB1` để đổi giữa màn hình tổng quan và chi tiết).
