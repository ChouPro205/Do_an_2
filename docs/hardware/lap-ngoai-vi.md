# Lắp ngoại vi gắn ngoài

Luôn **rút nguồn** trước khi cắm hoặc rút ngoại vi.

## 1. LCD 16x2 (J7)

1. Rút jumper **JP2** để tắt LED 7 thanh (Port C dùng chung).
2. Cắm LCD vào J7 sao cho chân 1 (VSS) của LCD trùng chân 1 của J7.
3. Cấp nguồn, nạp bài `08_lcd`.

Nếu không thấy chữ:
- Chỉ thấy hàng ô vuông đen ở dòng 1: LCD có nguồn nhưng chưa khởi tạo được. Kiểm tra lại RS/E/D0–D7 và JTAG đã tắt chưa.
- Không thấy gì: độ tương phản đang cố định bởi R5 1k. Thử thay R5 bằng biến trở 10k để chỉnh.
- LCD không có đèn nền vì chân 15/16 không nối trên mạch. Muốn có đèn nền thì câu dây: chân 15 (A) qua điện trở khoảng 100 Ω lên VCC, chân 16 (K) xuống GND.

## 2. Bàn phím ma trận 4x4

Bàn phím 8 chân thường có thứ tự R1 R2 R3 R4 C1 C2 C3 C4 (nhìn từ mặt phím, trái sang phải). Port A chỉ còn 7 chân trống vì PA0 đã nối biến trở, nên cột C4 đi sang PB0.

| Chân bàn phím | Tín hiệu | Nối vào KIT |
|:-:|---|---|
| 1 | R1 | JP3 chân 5 (PA4) |
| 2 | R2 | JP3 chân 6 (PA5) |
| 3 | R3 | JP3 chân 7 (PA6) |
| 4 | R4 | JP3 chân 8 (PA7) |
| 5 | C1 | JP3 chân 2 (PA1) |
| 6 | C2 | JP3 chân 3 (PA2) |
| 7 | C3 | JP3 chân 4 (PA3) |
| 8 | C4 | JP4 chân 1 (PB0) |

**Không nối gì vào JP3 chân 1 (PA0).**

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

- PD4 lấy từ JP6 chân 5. VCC và GND lấy từ J8 chân 4 và chân 6, vì header JP3–JP6 không có chân nguồn.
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
