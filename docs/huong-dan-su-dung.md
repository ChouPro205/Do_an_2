# Hướng dẫn sử dụng KIT ATmega16

## 1. Cấp nguồn

- Dùng adapter **9–12 VDC**, jack 5,5/2,1 mm, cực dương ở giữa. Diode D1 bảo vệ nếu cắm ngược, khi đó KIT không chạy nhưng cũng không hỏng.
- LED D2 sáng là có nguồn 5 V.
- **Chỉ một nguồn 5 V tại một thời điểm.** Đã cắm adapter thì bỏ jumper cấp nguồn trên USBasp và không nối chân 5V của module USB-UART.

## 2. Jumper

| Jumper | Cắm | Rút |
|---|---|---|
| JP1 | LED đơn LED3–LED10 hoạt động | Tắt toàn bộ LED đơn |
| JP2 | LED 7 thanh hoạt động | Tắt LED 7 thanh. **Bắt buộc rút khi dùng LCD** |

## 3. Nạp chương trình

Xem chi tiết ở [kien-thuc/02-nap-isp-usbasp.md](kien-thuc/02-nap-isp-usbasp.md). Tóm tắt:

```powershell
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 -Read                         # đọc chip ID, fuse
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\12_demo_menu    # build
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\12_demo_menu    # nạp
```

Không ghi fuse khi chỉ nạp code. Fuse hiện tại: `LFUSE = 0xE1`, `HFUSE = 0x99`.

## 4. Chương trình demo tích hợp (bài 12)

Chuẩn bị: rút JP2, cắm LCD vào J7 (chân 1 ở lỗ dưới cùng), nối còi (xem [lắp ngoại vi](hardware/lap-ngoai-vi.md)). Còi và module USB-UART là tùy chọn.

| Nút | Trong menu | Trong chức năng |
|---|---|---|
| B1 | Lên | Tùy chức năng |
| B2 | Xuống | Tùy chức năng |
| B3 | Chọn | Tùy chức năng |
| B4 | – | Thoát về menu |

| Mục | Chức năng |
|---|---|
| 1. LED chạy | LED5/LED6 nháy, tốc độ chỉnh bằng biến trở VR1 |
| 2. Vôn kế ADC | Hiện giá trị ADC và điện áp tại PA0 |
| 3. PWM độ sáng | Độ sáng LED7 theo VR1, hiện % duty |
| 4. UART echo | Ký tự gõ từ máy tính hiện trên LCD và được gửi trả lại |
| 5. Bấm giờ | B1 chạy/dừng, B2 về 0 |
| 6. Còi | Giữ B1/B2/B3 để phát Do/Mi/Sol |
| 7. Thông tin KIT | Tần số chip, thời gian đã chạy |

## 5. Kết nối máy tính qua UART

1. Nối module USB-UART 5 V vào J8: TXD → chân 3, RXD → chân 2, GND → chân 6.
2. Mở terminal (PuTTY, Arduino Serial Monitor…): **9600 baud, 8N1**.
3. Với bài 07: gõ `help` rồi Enter để xem danh sách lệnh.

## 6. Xử lý sự cố

| Hiện tượng | Kiểm tra |
|---|---|
| LED nguồn không sáng | Adapter, cực tính jack, D1, LM7805 |
| avrdude không nhận chip | Nguồn 5 V, chiều cáp ISP, chip cắm đúng chiều, thêm `-B 32` |
| LED 7 thanh thiếu đoạn a, b, c hoặc dp | JTAG chưa tắt (code phải gọi `board_init()`), hoặc mối hàn R6–R13 |
| LCD trống trơn | LCD cắm lệch chân J7, hoặc tương phản quá thấp do R5 lớn (xem [lắp ngoại vi](hardware/lap-ngoai-vi.md)). VR1 trên bo không chỉnh tương phản |
| LCD chỉ hiện ô đen | LCD chưa khởi tạo: kiểm tra JP2 đã rút, chương trình đã build đúng loại LCD (mặc định là song song, LCD I2C phải thêm `-LcdI2C`) |
| Bài 13 báo `Khong phan hoi!` | Dây OUT của DHT22 phải vào J3 chân 2 (PA1), nguồn lấy từ J8 chân 4 và 6 |
| UART ra ký tự rác | Sai baud trên terminal, hoặc `F_CPU` build không khớp fuse |
| LED8 luôn sáng, LED9 và LED10 nháy theo LCD | Bình thường: ba chân này dùng chung với RW, RS, E của LCD |
| Delay chạy nhanh hoặc chậm gấp 8 lần | `F_CPU` build không khớp fuse (1 MHz ↔ 8 MHz) |
