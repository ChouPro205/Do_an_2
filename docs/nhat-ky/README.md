# Nhật ký thực hiện

## Tiến độ theo tuần (kế hoạch ↔ thực tế)

Cột *Dự kiến* lấy từ bản kế hoạch đã đăng ký. Cột *Thực tế* ghi những gì đã làm được thật, có minh chứng đi kèm (ảnh, video, commit, log).

| Tuần | Thời gian | Dự kiến | Thực tế | Minh chứng |
|---|---|---|---|---|
| 1 | 16/09 – 22/09 | Khảo sát datasheet, chốt yêu cầu, sơ đồ khối, phân bổ chân I/O | | |
| 2 | 23/09 – 29/09 | Chốt BOM, chọn linh kiện, đặt mua / đăng ký mượn | | |
| 3 | 30/09 – 06/10 | Schematic các khối, ERC | | |
| 4 | 07/10 – 13/10 | PCB, DRC, Gerber | PCB do GVHD cung cấp | |
| 5 | 14/10 – 20/10 | Hàn linh kiện; kiểm tra chập, nguồn 5 V, clock, reset | | |
| 6 | 21/10 – 27/10 | GPIO, ngắt ngoài, Timer/PWM, ADC | | |
| 7 | 28/10 – 03/11 | UART, LCD 1602, keypad 4x4 | | |
| 8 | 04/11 – 10/11 | Tích hợp menu kiểm tra KIT; sửa lỗi | | |
| 9 | 11/11 – 17/11 | Đo kiểm theo tiêu chí nghiệm thu | | |
| 10 | 18/11 – 24/11 | Hoàn thiện KIT, mã nguồn, hướng dẫn, báo cáo | | |
| – | 25/11 – nay | (ngoài kế hoạch) | Nạp thành công lần đầu (03/12); dựng repo, thư viện driver và các bài mẫu (18/12) | |

## Nhật ký chi tiết

Mỗi lần làm việc với KIT thì thêm một mục ở **đầu** danh sách: ngày, làm gì, kết quả, vấn đề gặp phải. Ảnh và video để trong `docs/images/` hoặc gắn link.

### 18/12/2026 – Dựng repo, viết thư viện và bài mẫu

- Tạo cấu trúc repo, chuyển chương trình kiểm tra cũ vào `firmware/tests/`.
- Viết thư viện dùng chung `firmware/common/`: board, nút nhấn, LED 7 thanh, LCD, UART (ngắt nhận + bộ đệm vòng), ADC, tick 1 ms, keypad, còi, PWM.
- Viết 12 bài thực hành và demo menu tích hợp. Build thành công cả 15 chương trình với F_CPU 1 MHz và 8 MHz.
- Viết script build/nạp (`tools/build.ps1`, `tools/flash.ps1`) và công cụ kiểm thử UART (`tools/uart_test.py`).
- **Chưa kiểm tra trên KIT**: các bài 01–12, clock_check.
- Việc tiếp theo: nạp lần lượt bài 01–06 (chưa cần LCD), sau đó lắp LCD, keypad, còi, USB-UART.

### 03/12/2026 – Nạp chương trình lần đầu thành công

- Công cụ: USBasp + avrdude (lấy từ gói Arduino AVR của Arduino IDE). Driver USBasp cài bằng Zadig (libusbK).
- Chip của em đọc ID và nạp bình thường ngay. Khi thử nạp hộ chip của một bạn khác trên cùng KIT thì avrdude báo `target doesn't answer` (lỗi ở chip đó, không phải ở KIT; xem [lỗi 01](loi-va-khac-phuc.md)).
- Đọc chip ID `1E 94 03`, fuse `LFUSE = 0xE1`, `HFUSE = 0x99` (mặc định, RC nội 1 MHz, JTAG bật). Quyết định **chưa đổi fuse**.
- Nạp `tests/test_kit` thành công. *(bổ sung: khối nào đã chạy đúng – LED 7 thanh, LED đơn, nút, biến trở, UART)*

<!--
Mẫu cho mục mới:

### dd/mm/yyyy – Tiêu đề

- Làm gì:
- Kết quả:
- Vấn đề / cách xử lý:
- Minh chứng: ảnh / video / log / commit
-->
