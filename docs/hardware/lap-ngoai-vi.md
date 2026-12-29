# Lắp ngoại vi gắn ngoài

Luôn **rút nguồn** trước khi cắm hoặc rút ngoại vi.

## 1. LCD 16x2 song song cắm vào `J7` (cấu hình mặc định)

1. **Rút jumper JP2** trước (JP2 nằm dưới LCD, cắm LCD rồi thì không với tới được). LED 7 thanh dùng chung Port C với LCD.
2. Cắm LCD vào `J7`: chân 1 (`GND`/`VSS`) của LCD vào **lỗ dưới cùng** của `J7`, phía gần `J8`. Kiểm tra không bị lệch một chân.
3. Nhìn từ cạnh bên: mặt sau LCD không được chạm vào chân JP2, chân VR1, tụ C2 hay LED 7 thanh. Nếu sát quá thì lót một miếng giấy cách điện.
4. Đo VCC – GND không chập rồi mới cấp nguồn, nạp bài `08_lcd`.

- Độ tương phản do điện trở `R5` (chân V0 xuống GND) quyết định, không có biến trở chỉnh. R5 trên bo là 470 Ω nên độ tương phản đã khá mạnh. Hiện ô đen đậm che chữ thì tăng R5.
- Chân 15/16 (đèn nền) không nối, cần đủ ánh sáng để nhìn. Nếu nhìn thẳng thấy mờ thì chiếu thêm sáng hoặc nhìn hơi nghiêng.
- LED9 và LED10 nháy theo LCD vì dùng chung chân RS, E. LED8 luôn sáng vì RW luôn = 0. Đây là bình thường.
- **Không nối gì vào `J5` khi LCD đang cắm**, vì PC0–PC7 là bus dữ liệu của LCD.

### LCD gắn module I2C (PCF8574)

Đã thử trên KIT ngày 22/12/2026. Rút LCD song song khỏi `J7`, rút JP2 rồi nối 4 dây:

| Module I2C | Nối vào KIT |
|---|---|
| `GND` | `J8` chân 6 |
| `VCC` | `J8` chân 4 |
| `SDA` | `J5` chân 2 từ dưới lên (PC1) |
| `SCL` | `J5` chân 1 dưới cùng (PC0) |

Build với tham số `-LcdI2C`, ví dụ `tools\build.ps1 firmware\labs\08_lcd -LcdI2C`. Chỉnh độ tương phản bằng biến trở ở mặt sau module.

## 2. Bàn phím ma trận 4x4 (chưa sử dụng)

Hiện không có bàn phím nên phần này chưa thử trên KIT. Sơ đồ nối dưới đây khớp với driver `firmware/common/keypad.c`, để dùng khi cần mở rộng.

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

PA1 hiện dùng cho DHT22. Nếu gắn bàn phím thì phải chuyển DHT22 sang chân khác (sửa `DHT_*` trong `dht.h`).

**Không nối gì vào `J3` chân 1 (PA0) và không nối vào `J4` chân 1–4 (nút PB1–PB4).**

Nếu phím hiện sai vị trí (ví dụ nhấn 1 ra A), có thể bàn phím đang cắm ngược chiều. Khi đó đảo lại dây, hoặc sửa bảng `keymap` trong `firmware/common/keypad.c`.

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

## 5. Cảm biến nhiệt độ – độ ẩm DHT22 (PA1)

Module DHT22 3 chân (`+`, `-`, `OUT`, đã có điện trở kéo lên trên mạch module):

| Chân DHT22 | Nối vào KIT |
|---|---|
| `OUT` (DATA) | `J3` (`Port-A`) chân 2 (`PA1`, thông với chân 39 của chip) |
| `+` (VCC) | `J8` chân 4 (`5V`) |
| `-` (GND) | `J8` chân 6 (`0V`) |

- **Hướng đếm chân:** `J3` đếm từ phía LED nguồn `D2` xuống (chân 1 = `PA0` ở sát `R1`, `D2`), ngược với `J5` (chân 1 = `PC0` ở dưới cùng, phía `J8`). Đếm nhầm đầu thì `OUT` rơi vào chân 7 (`PA6`) và LCD báo `Khong phan hoi!`.
- **Không nối `OUT` vào `PC7`** khi LCD cắm ở `J7`: PC7 là D7 của LCD, cảm biến và vi điều khiển sẽ xuất ngược nhau trên cùng một chân.
- **Không nối nhầm sang `J3` chân 1 (PA0)**, chân này đã nối biến trở VR1. Trước khi cấp nguồn, đo thông mạch từ dây `OUT` tới chân 39 của chip.
- Nếu dùng cả USB-UART thì hai thiết bị cùng cần `J8` chân 6. Chia `5V` và `0V` ra breadboard.
- Kiểm tra bằng bài `13_dht_lcd` (hiển thị nhiệt độ, độ ẩm lên LCD và gửi log UART; bấm `PB1` để đổi giữa màn hình tổng quan và chi tiết). LED5 sáng là đọc đúng, LED6 sáng là lỗi.
