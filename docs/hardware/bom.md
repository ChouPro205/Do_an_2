# Danh sách linh kiện (BOM)

## Linh kiện trên PCB

Giá trị lấy theo sơ đồ nguyên lý tham khảo. Cột *Kiểm tra* đánh dấu sau khi đã đối chiếu vòng màu hoặc ký hiệu trên linh kiện thật.

| Ký hiệu | Linh kiện | Giá trị / mã | SL | Kiểm tra |
|---|---|---|:-:|:-:|
| IC2 | Vi điều khiển | ATmega16A-PU, DIP-40 (+ đế 40 chân) | 1 | ☐ |
| IC1 | Ổn áp | LM7805, TO-220 | 1 | ☐ |
| D1 | Diode chống ngược | 1N4007 | 1 | ☐ |
| D2 | LED báo nguồn | LED 5 mm | 1 | ☐ |
| LED3–LED10 | LED đơn | LED xanh lá | 8 | ☐ |
| D11 | LED 7 thanh | 1 digit, anode chung | 1 | ☐ |
| XT1 | Thạch anh | 8 MHz, HC-49 | 1 | ☐ |
| C1, C2 | Tụ hóa | 1000 µF / 16 V | 2 | ☐ |
| C7 | Tụ hóa | 10 µF | 1 | ☐ |
| C3, C4, C5, C6 | Tụ gốm | 100 nF (104) | 4 | ☐ |
| C8, C9 | Tụ gốm | 22 pF | 2 | ☐ |
| R1 | Điện trở | 1 kΩ | 1 | ☐ |
| R2 | Điện trở | 10 kΩ | 1 | ☐ |
| R3 | Điện trở dãy (SIP 9 chân) | 10 kΩ | 1 | ☐ |
| R4 | Điện trở dãy (SIP 9 chân) | 1 kΩ (ghi "A102J") | 1 | ☐ |
| R5 | Điện trở (tương phản LCD) | 470 Ω (*) | 1 | ☑ |
| R6–R13 | Điện trở hạn dòng LED 7 thanh | 470 Ω (*) | 8 | ☑ |
| R14, R15 | Điện trở nối tiếp UART | 100 Ω | 2 | ☐ |
| VR1 | Biến trở tinh chỉnh | 10 kΩ | 1 | ☐ |
| B1–B4, RESET | Nút nhấn 4 chân | 6×6 mm | 5 | ☐ |
| JDC | Jack DC | 5,5/2,1 mm | 1 | ☐ |
| J2 | Box header | 2×5, 2,54 mm | 1 | ☐ |
| J7 | Header cái | 1×16 | 1 | ☐ |
| J8 | Header đực | 1×6 | 1 | ☐ |
| JP1, JP2 | Header đực + jumper | 1×2 | 2 | ☐ |
| JP3–JP6 | Header đực | 1×8 | 4 | ☐ |

(*) Giá trị trên bo thật, đọc theo vòng màu. Sơ đồ nguyên lý ghi 1 kΩ. Với 470 Ω, dòng qua mỗi đoạn LED 7 thanh khoảng 6,4 mA, vẫn an toàn cho chân vi điều khiển.

## Ngoại vi gắn ngoài

| Linh kiện | Thông số | SL | Ghi chú |
|---|---|:-:|---|
| LCD 16x2 | HD44780, 5 V, song song 8 bit | 1 | Cắm thẳng vào J7, xem [lap-ngoai-vi.md](lap-ngoai-vi.md) |
| Cảm biến DHT22 | Module 3 chân, 5 V | 1 | OUT nối PA1 (J3 chân 2), nguồn lấy từ J8 |
| Còi (buzzer) | 5 V, loại thụ động hoặc tích cực | 1 | |
| Transistor NPN | 2N3904 / C1815 / S8050 | 1 | Lái còi |
| Điện trở | 1 kΩ | 1 | Nối tiếp chân B transistor |
| Module USB-UART | CH340 / CP2102, **mức 5 V** | 1 | Nối J8 |
| Mạch nạp USBasp | | 1 | Mượn phòng thực hành |
| Adapter | 9–12 VDC, ≥ 500 mA | 1 | |

## So với kế hoạch ban đầu

- Kế hoạch ghi điện trở hạn dòng LED là 330 Ω. Bo thực tế dùng 1 kΩ (dòng LED khoảng 3 mA, vẫn đủ sáng và an toàn hơn cho chân I/O).
- Còi không có chỗ trên PCB, nên phải gắn ngoài qua header. Bàn phím 4x4 không sử dụng.
- LCD dùng giao tiếp song song như kế hoạch (cắm J7). Trước đó đã thử LCD qua module I2C PCF8574 (22/12), driver vẫn hỗ trợ cả hai.
- Thêm cảm biến DHT22 cho bài mở rộng.
