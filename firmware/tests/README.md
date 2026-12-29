# Chương trình kiểm tra phần cứng

| Chương trình | Dùng khi | Mô tả |
|---|---|---|
| [test_kit](test_kit/main.c) | Ngay sau khi hàn xong | LED 7 thanh đếm, LED đơn chạy, giữ B1–B3 đổi kiểu LED, giữ B4 đọc biến trở, UART gửi "KIT ATmega16 OK" và phản hồi lại ký tự nhận được. **Đã nạp thành công 03/12/2026** |
| [test_7seg](test_7seg/main.c) | LED 7 thanh thiếu đoạn | Sáng tất cả đoạn, rồi sáng lần lượt a → b → c → d → e → f → g → dp, mỗi đoạn 1 s |
| [test_lcd_i2c](test_lcd_i2c/main.c) | LCD gắn module I2C không hiện chữ | Dò địa chỉ PCF8574, nháy đèn nền 3 lần nếu tìm thấy. Luôn build ở chế độ I2C (`cflags.txt`). **Đã chạy 22/12/2026** |
| [clock_check](clock_check/main.c) | Đo clock thật của chip | Xuất xung 1 kHz ra PD4 (JP6 chân 5), đo bằng oscilloscope để tính sai số của RC nội |

`test_kit` và `test_7seg` được viết trước khi có thư viện `common/` nên tự cấu hình thanh ghi. Cả hai giữ PD5 = 0 (RW của LCD) nên LED8 luôn sáng. Khi chạy thì **tháo LCD khỏi `J7`** và cắm JP2, vì LCD che LED 7 thanh và dùng chung Port C.
