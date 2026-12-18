# Chương trình kiểm tra phần cứng

| Chương trình | Dùng khi | Mô tả |
|---|---|---|
| [test_kit](test_kit/main.c) | Ngay sau khi hàn xong | LED 7 thanh đếm, LED đơn chạy, giữ B1–B3 đổi kiểu LED, giữ B4 đọc biến trở, UART gửi "KIT ATmega16 OK" và phản hồi lại ký tự nhận được. **Đã nạp thành công 03/12/2026** |
| [test_7seg](test_7seg/main.c) | LED 7 thanh thiếu đoạn | Sáng tất cả đoạn, rồi sáng lần lượt a → b → c → d → e → f → g → dp, mỗi đoạn 1 s |
| [clock_check](clock_check/main.c) | Đo clock thật của chip | Xuất xung 1 kHz ra PD4 (JP6 chân 5), đo bằng oscilloscope để tính sai số của RC nội |

`test_kit` và `test_7seg` được viết trước khi có thư viện `common/` nên tự cấu hình thanh ghi. Hai chương trình này ghi PD5 = 1 (tắt LED8), vì vậy **chỉ chạy khi chưa cắm LCD**.
