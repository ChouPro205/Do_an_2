# Tính toán thông số ngoại vi

Các bảng dưới đây được tính cho hai trường hợp: F_CPU = 1 MHz (fuse hiện tại) và 8 MHz (nếu đổi sang thạch anh).

## UART – tốc độ baud

Chế độ thường (U2X = 0): `UBRR = F_CPU / (16 · baud) − 1`
Chế độ gấp đôi (U2X = 1): `UBRR = F_CPU / (8 · baud) − 1`

| F_CPU | Chế độ | UBRR | Baud thực | Sai số |
|---|---|:-:|---|---|
| 1 MHz | U2X = 0 | 6 | 1 000 000 / (16 · 7) = 8929 | **−7,0 %**, không dùng được |
| 1 MHz | U2X = 1 | 12 | 1 000 000 / (8 · 13) = 9615 | +0,16 % |
| 8 MHz | U2X = 0 | 51 | 8 000 000 / (16 · 52) = 9615 | +0,16 % |
| 8 MHz | U2X = 1 | 103 | 8 000 000 / (8 · 104) = 9615 | +0,16 % |

Sai số cho phép khoảng ±2 %. Vì vậy với 1 MHz bắt buộc phải bật U2X. Đây là lý do `uart.c` luôn dùng U2X = 1.

Ngoài ra RC nội có sai số riêng (datasheet: ±3 % sau khi hiệu chỉnh ở 5 V, 25 °C). Nếu UART bị lỗi thì nên đo clock thật bằng `tests/clock_check`.

## Timer0 – nhịp 1 ms (CTC)

`f_ngắt = F_CPU / (N · (1 + OCR0))`

| F_CPU | N | f timer | OCR0 | f ngắt |
|---|:-:|---|:-:|---|
| 1 MHz | 8 | 125 kHz | 124 | 1000 Hz |
| 8 MHz | 64 | 125 kHz | 124 | 1000 Hz |

## Timer1 – ngắt 1 giây (CTC, bài 05)

| F_CPU | N | f timer | OCR1A | f ngắt |
|---|:-:|---|:-:|---|
| 1 MHz | 64 | 15 625 Hz | 15 624 | 1 Hz |
| 8 MHz | 256 | 31 250 Hz | 31 249 | 1 Hz |

## Timer1 – PWM 8 bit (bài 06)

Fast PWM 8 bit, TOP = 255: `f_PWM = F_CPU / (N · 256)`. Với 1 MHz và N = 1 thì f_PWM ≈ 3,9 kHz, không thấy nhấp nháy.

LED tích cực mức 0 nên dùng chế độ đảo (COM1B1:0 = 11). Chân xuống 0 từ BOTTOM tới khi khớp OCR1B, nên thời gian sáng tỉ lệ với OCR1B.

## Timer1 – tạo âm cho còi (bài 11)

CTC mode 4, OC1B đảo trạng thái mỗi chu kỳ: `f = F_CPU / (2 · N · (1 + OCR1A))`

| Nốt | f (Hz) | OCR1A (1 MHz, N = 1) |
|---|:-:|:-:|
| Do | 262 | 1907 |
| Re | 294 | 1699 |
| Mi | 330 | 1514 |
| Fa | 349 | 1431 |
| Sol | 392 | 1274 |
| La | 440 | 1135 |
| Si | 494 | 1011 |
| Do cao | 523 | 955 |

## ADC

- Tham chiếu AVCC = 5 V (REFS1:0 = 01). AREF chỉ có tụ xuống GND.
- `U (mV) = ADC · 5000 / 1024`. Một bước ≈ 4,88 mV.
- Clock ADC phải nằm trong 50–200 kHz để đạt đủ 10 bit. Với 1 MHz chọn chia 8 → 125 kHz. Với 8 MHz chọn chia 64 → 125 kHz.
- Một lần chuyển đổi mất 13 chu kỳ clock ADC ≈ 104 µs.

## Reset

R2 = 10 kΩ, C7 = 10 µF → τ = 0,1 s. Sau khi cấp nguồn, chân RESET lên mức 1 chậm. Điều này giúp reset chắc chắn, nhưng sườn chậm như vậy có thể làm ISP lúc được lúc không.

## Chống dội phím

Tiếp điểm cơ khí dội trong vài ms khi nhấn hoặc nhả. Cách dùng trong thư viện: lấy mẫu mỗi 10 ms, chỉ chấp nhận trạng thái mới khi hai lần lấy mẫu liên tiếp giống nhau. Bài 04 có chế độ tắt chống dội để quan sát hiện tượng này: nhấn một lần mà bộ đếm tăng 2–3.
