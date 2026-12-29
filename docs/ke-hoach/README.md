# Kế hoạch triển khai Đồ án 2 – Học kỳ 20261

Bản chép lại từ bản kế hoạch đã nộp (lập ngày 14/09/2026), kèm phần điều chỉnh thực tế ở cuối.

## I. Thông tin chung

| | |
|---|---|
| Mã lớp đồ án | 772645 |
| Mã đề tài | DA26111 |
| Tên đề tài | Thiết kế phát triển KIT ATmega16 |
| Giảng viên hướng dẫn | Nguyễn Minh Đức |
| Sinh viên | Lê Hải Châu – 20233283 |
| Vai trò | Thiết kế mạch – lắp ráp – lập trình – đo kiểm |

Đề tài truyền thống (hàn + lập trình KIT ATmega16), 1 sinh viên/nhóm.

**Yêu cầu của đề tài (theo danh mục của GVHD):**
- Vẽ mạch nguyên lý và mạch in theo schematic tham khảo, tự hàn và kiểm tra bo mạch.
- Lập trình theo các bài mẫu: GPIO, ngắt, Timer, ADC, UART, LCD, ma trận phím.
- Lập trình bài tập tổng hợp theo yêu cầu của giảng viên hướng dẫn.
- Đo kiểm và báo cáo: kiểm tra nguồn, tín hiệu, ghi nhận lỗi và cách khắc phục.

## II. Mô tả đề tài

**Mục tiêu**
- Thiết kế KIT phát triển dùng ATmega16 phục vụ học tập và thực hành hệ nhúng cơ bản.
- Hoàn thiện sơ đồ nguyên lý và PCB, lắp ráp, hàn và kiểm tra từng khối phần cứng.
- Xây dựng chương trình mẫu cho GPIO, ngắt, Timer/PWM, ADC, UART, LCD 1602 và bàn phím ma trận 4x4.
- Đo kiểm nguồn, xung clock, tín hiệu vào/ra; đánh giá độ ổn định và khắc phục lỗi phần cứng, phần mềm.

**Phạm vi**
- Thực hiện: khối nguồn 5 V, clock/reset, đầu nạp ISP, GPIO, LED, nút nhấn, biến trở ADC, UART, LCD, keypad và buzzer.
- Firmware viết bằng C cho AVR, tổ chức theo từng driver và bài thực hành, có chương trình demo tích hợp.
- Không thực hiện: kết nối Internet/IoT, hệ điều hành thời gian thực, sản xuất hàng loạt.

**Yêu cầu chức năng**

| Mã | Yêu cầu | Thực hiện trong repo |
|---|---|---|
| FR1 | Khối nguồn 5 V ổn định, có bảo vệ cơ bản và LED báo nguồn | Phần cứng, đo ở TC2 |
| FR2 | ATmega16 khởi động ổn định với clock, reset và nạp qua ISP | `tests/test_kit`, `tools/flash.ps1` |
| FR3 | GPIO với LED, nút nhấn; ít nhất một ngắt ngoài | Bài 01–04 |
| FR4 | Timer tạo ngắt định kỳ và PWM điều khiển LED hoặc buzzer | Bài 05, 06, 11 |
| FR5 | ADC đọc biến trở, hiển thị trên LCD 1602 | Bài 08, 09 |
| FR6 | UART với máy tính, kiểm tra bằng terminal | Bài 07, `tools/uart_test.py` |
| FR7 | Quét bàn phím 4x4, hiển thị phím trên LCD | Không thực hiện, vì không có bàn phím (xem mục V) |
| FR8 | Demo tích hợp chọn và kiểm tra các chức năng | Bài 12 |

**Tiêu chí nghiệm thu:** TC1–TC6, xem [biên bản đo kiểm](../do-kiem/README.md).

## III. Kế hoạch theo tuần

| Tuần | Thời gian | Nội dung | Sản phẩm đầu ra |
|---|---|---|---|
| 1 | 16/09 – 22/09 | Khảo sát datasheet, chốt yêu cầu, sơ đồ khối, phân bổ chân I/O | Bản yêu cầu; sơ đồ khối; bảng chân I/O |
| 2 | 23/09 – 29/09 | Chốt BOM; chọn linh kiện; đặt mua hoặc đăng ký mượn | BOM, kế hoạch mua/mượn |
| 3 | 30/09 – 06/10 | Schematic các khối; ERC | Schematic; báo cáo ERC |
| 4 | 07/10 – 13/10 | Bố trí, đi dây PCB; DRC; Gerber | PCB; DRC; Gerber |
| 5 | 14/10 – 20/10 | Hàn linh kiện; kiểm tra chập, nguồn 5 V, clock, reset | Bo đã hàn; ảnh, số liệu đo |
| 6 | 21/10 – 27/10 | Driver GPIO, ngắt ngoài, Timer/PWM, ADC | Mã nguồn; video/ảnh demo |
| 7 | 28/10 – 03/11 | UART, LCD 1602, keypad 4x4; chuẩn hóa driver | Driver; log UART; ảnh LCD/keypad |
| 8 | 04/11 – 10/11 | Menu kiểm tra KIT; sửa lỗi phần cứng và firmware | Firmware demo; danh sách lỗi |
| 9 | 11/11 – 17/11 | Đo kiểm theo tiêu chí nghiệm thu | Biên bản kiểm thử; số liệu, hình ảnh |
| 10 | 18/11 – 24/11 | Hoàn thiện KIT, mã nguồn, hướng dẫn, báo cáo | KIT; source code; báo cáo; slide |

## IV. Rủi ro và phương án dự phòng

| Rủi ro | Mức độ | Phương án |
|---|---|---|
| Linh kiện về chậm / sai thông số | TB | Đặt sớm, kiểm tra mã, mượn tạm phòng thực hành |
| Sai schematic/PCB | Cao | Đối chiếu datasheet, nhờ GVHD duyệt, chừa test point |
| Chập nguồn, lỗi hàn, chip không khởi động | Cao | Đo thông mạch trước khi cấp nguồn; kiểm tra lần lượt 5 V, reset, clock, ISP |
| Firmware chậm / xung đột chân | TB | Chốt bảng chân từ đầu; driver độc lập; quản lý phiên bản bằng Git |

## V. Điều chỉnh so với kế hoạch

| Hạng mục | Kế hoạch | Thực tế | Lý do |
|---|---|---|---|
| Schematic / PCB (tuần 3–4) | Tự vẽ bằng KiCad/Altium, ERC/DRC, Gerber | Bo mạch làm theo schematic và PCB mẫu của GVHD; vẽ lại hoàn chỉnh trên KiCad 10, ERC/DRC 0 lỗi, xuất Gerber (22/12) | Đề tài truyền thống, có sẵn thiết kế mẫu nên lắp mạch trước, vẽ lại sau |
| Tiến độ | Kết thúc 24/11 | Bo mạch hàn xong theo kế hoạch; nạp lần đầu 03/12, firmware đưa lên repo 18/12, bản vẽ KiCad xong 22/12 | Firmware và bản vẽ KiCad hoàn thiện sau khi bo đã nạp được |
| Keypad 4x4 | Gắn vào KIT, nhận đúng 16/16 phím | Không thực hiện. Thư viện vẫn có driver `keypad` (PA1–PA7, PB4) nhưng chưa thử trên phần cứng | Không có bàn phím; PCB cũng không có chỗ gắn |
| Buzzer | Gắn trên KIT | Gắn ngoài qua transistor, chân PD4 (OC1B) | PCB không có chỗ cho còi; PD4 là chân PWM duy nhất còn tự do |
| PWM | Timer bất kỳ | Chỉ dùng được OC1B (PD4) | OC0 = PB3 trùng nút, OC1A = PD5 (RW LCD), OC2 = PD7 (E LCD) |
| LCD 1602 | Giao tiếp song song | Song song 8 bit, cắm J7 (từ 29/12). Trước đó thử qua module I2C PCF8574 (22/12) | Đúng đầu nối có sẵn trên bo, không cần dây rời; driver hỗ trợ cả hai |
| DHT22 | Không có | Thêm bài 13 đo nhiệt độ, độ ẩm (PA1) | Mở rộng ngoài kế hoạch |
| Clock | Thạch anh 8 MHz | Đang chạy RC nội 1 MHz (fuse mặc định) | Chưa cần đổi fuse; tránh rủi ro khóa chip. Code hỗ trợ cả 8 MHz |
