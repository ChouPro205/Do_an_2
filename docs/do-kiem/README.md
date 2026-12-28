# Biên bản đo kiểm và nghiệm thu

Các tiêu chí TC1–TC6 lấy từ bản kế hoạch đã đăng ký. Ô kết quả chỉ điền sau khi đã đo hoặc thử thật trên KIT, kèm ngày và minh chứng (ảnh màn hình đồng hồ đo / oscilloscope, file log trong [logs/](logs/)).

**Thiết bị đo:** *(ghi tên đồng hồ vạn năng, oscilloscope đã dùng)*

---

## TC1 – Thiết kế nguyên lý và PCB

> Kế hoạch: *Sơ đồ nguyên lý vượt ERC và PCB vượt DRC; file thiết kế, Gerber và BOM được lưu đầy đủ.*

Bo mạch đang dùng làm theo thiết kế mẫu của GVHD. Sơ đồ nguyên lý và PCB 2 lớp đã được vẽ lại hoàn chỉnh trên KiCad 10, bám theo bo thật (22/12/2026). Hồ sơ gồm [thiết kế KiCad](../../hardware/README.md), [bảng chân](../hardware/pinout.md) và [BOM](../hardware/bom.md).

| Hạng mục | Kết quả |
|---|---|
| Sơ đồ nguyên lý, ERC 0 lỗi, 0 cảnh báo (22/12/2026) | ☑ [erc_report.json](../../hardware/reports/erc_report.json) |
| PCB 2 lớp, DRC 0 lỗi, 0 dây chưa nối (22/12/2026) | ☑ [drc_report.json](../../hardware/reports/drc_report.json) |
| File thiết kế, Gerber và BOM lưu đầy đủ | ☑ [hardware/](../../hardware/) |
| BOM đối chiếu với bo thật | ☐ |
| Bảng phân bổ chân | ☐ |

## TC2 – Nguồn 5 V

> Kế hoạch: *Không có chập nguồn; điện áp 5 V nằm trong 4,75–5,25 V ở chế độ hoạt động bình thường.*

| # | Điều kiện | Điểm đo | Giá trị đo | Đạt (4,75–5,25 V) |
|:-:|---|---|---|:-:|
| 1 | Chưa cắm chip, chỉ có LED nguồn | VCC – GND (chân 10 – 11) | | ☐ |
| 2 | Chạy `test_kit` | VCC – GND | | ☐ |
| 3 | Chạy demo, LCD + nhiều LED sáng | VCC – GND | | ☐ |
| 4 | Đầu vào LM7805 | IN – GND | | – |
| 5 | Kiểm tra chập VCC – GND khi chưa cấp nguồn | | ☐ không chập | ☐ |

Dòng tiêu thụ (tùy chọn, đo nối tiếp ở đầu vào adapter): ……… mA

## TC3 – Nạp ISP và các bài chạy trên KIT

> Kế hoạch: *Nạp firmware qua ISP thành công; các bài GPIO, ngắt, Timer/PWM, ADC, UART, LCD và keypad đều chạy trên KIT.*

| Bài | Ngày thử | Kết quả | Minh chứng |
|---|---|:-:|---|
| Đọc chip ID `1E 94 03` | 03/12/2026 | ☑ | |
| tests/test_kit | 03/12/2026 | ☑ | |
| 01_gpio_led | | ☐ | |
| 02_button | | ☐ | |
| 03_seg7 | | ☐ | |
| 04_ext_int | | ☐ | |
| 05_timer | | ☐ | |
| 06_pwm | | ☐ | |
| 07_uart | | ☐ | |
| 08_lcd | 22/12/2026 | ☑ | [nhật ký 22/12](../nhat-ky/README.md) |
| 09_adc_lcd | | ☐ | |
| 10_keypad | | ☐ | |
| 11_buzzer | | ☐ | |
| 12_demo_menu | | ☐ | |
| 13_dht_lcd (mở rộng) | 22/12/2026 | ☑ | [nhật ký 22/12](../nhat-ky/README.md) |

## TC4 – UART 9600 bps chạy liên tục 10 phút

> Kế hoạch: *UART 9600 bps truyền/nhận ổn định trong phép thử liên tục 10 phút; không xuất hiện ký tự sai quan sát được.*

Cách thử: nạp `07_uart`, chạy `python tools/uart_test.py COMx`. Script gửi dữ liệu ngẫu nhiên trong 600 s, so sánh với dữ liệu KIT phản hồi và lưu báo cáo vào `logs/`.

| Ngày | Cổng / module | Thời gian | Tổng byte | Byte sai/mất | Kết quả | File log |
|---|---|---|---|---|:-:|---|
| | | | | | ☐ | |

## TC5 – LCD, keypad, ADC

> Kế hoạch: *LCD hiển thị rõ; nhận đúng 16/16 phím trong 20 lần thử mỗi phím; ADC thay đổi đơn điệu khi xoay biến trở.*

**LCD:** ☐ hiển thị rõ cả 2 dòng (ảnh: ………)

**Keypad** (bài `10_keypad`, nhấn mỗi phím 20 lần, dòng 2 của LCD hiện đủ 16 ký tự là đạt):

| Phím | 1 | 2 | 3 | A | 4 | 5 | 6 | B | 7 | 8 | 9 | C | * | 0 | # | D |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Số lần nhận đúng / 20 | | | | | | | | | | | | | | | | |

Log UART: `python tools/serial_log.py COMx --out docs/do-kiem/logs/keypad.txt`

**ADC** (bài `09_adc_lcd`, xoay VR1 từ đầu này sang đầu kia):

| Vị trí | ADC đọc | U tính (V) | U đo bằng đồng hồ tại PA0 (V) | Sai lệch |
|---|---|---|---|---|
| Sát GND | | | | |
| 1/4 | | | | |
| 1/2 | | | | |
| 3/4 | | | | |
| Sát VCC | | | | |

☐ Giá trị tăng đơn điệu khi xoay (log: `logs/adc.txt`)

## TC6 – Bàn giao

| Hạng mục | Trạng thái |
|---|:-:|
| KIT hoạt động | ☐ |
| Mã nguồn có chú thích (repo này) | ☐ |
| Hướng dẫn sử dụng ([huong-dan-su-dung.md](../huong-dan-su-dung.md)) | ☐ |
| Số liệu đo (file này) | ☐ |
| Báo cáo cuối kỳ | ☐ |

---

## Đo tín hiệu bổ sung

### Clock (chương trình `tests/clock_check`)

Xung lý thuyết 1000 Hz ở PD4 (JP6 chân 5) nếu F_CPU đúng 1 MHz.

| Ngày | f đo (Hz) | F_CPU thực = 1 MHz × f/1000 | Sai số so với 1 MHz | Ảnh oscilloscope |
|---|---|---|---|---|
| | | | | |

### Chân RESET

| Đại lượng | Lý thuyết | Đo |
|---|---|---|
| Hằng số thời gian τ = R2·C7 | 0,1 s | |
| Mức khi không nhấn | 5 V | |
| Mức khi nhấn RESET | 0 V | |
