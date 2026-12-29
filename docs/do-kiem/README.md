# Biên bản đo kiểm và nghiệm thu

Các tiêu chí TC1–TC6 lấy từ bản kế hoạch đã đăng ký. Ô kết quả chỉ điền sau khi đã đo hoặc thử thật trên KIT, kèm ngày và minh chứng. Phần chỉ mới mô phỏng trên Proteus thì ghi riêng và nói rõ là mô phỏng (mạch trong [simulation/](../../simulation/README.md)) (ảnh màn hình đồng hồ đo / oscilloscope, file log trong [logs/](logs/)).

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

**Mô phỏng khối nguồn** (Proteus, 29/12/2026, tải 100 Ω, [ảnh](../../simulation/anh/khoi-nguon.png)):

| Nguồn vào | Sau D1 (V) | Ra LM7805 (V) | Kết quả |
|---|---|---|:-:|
| 9 V | 8,23 | 5,00 | ☑ |
| 12 V | 11,2 | 5,00 | ☑ |
| 12 V cắm ngược cực | 0,00 | 0,00 | ☑ D1 chặn được |

Bảng đo trên KIT ở trên vẫn để trống vì chưa có đồng hồ. Khi chạy các bài ngày 29/12/2026, KIT lấy 5 V từ USBasp.

Dòng tiêu thụ (tùy chọn, đo nối tiếp ở đầu vào adapter): ……… mA

## TC3 – Nạp ISP và các bài chạy trên KIT

> Kế hoạch: *Nạp firmware qua ISP thành công; các bài GPIO, ngắt, Timer/PWM, ADC, UART, LCD và keypad đều chạy trên KIT.*

| Bài | Ngày thử | Kết quả | Minh chứng |
|---|---|:-:|---|
| Đọc chip ID `1E 94 03` | 03/12/2026 | ☑ | |
| tests/test_kit | 03/12/2026, chạy lại 29/12/2026 | ☑ | [ảnh](../images/test-kit-2912.jpg) |
| 01_gpio_led | 29/12/2026 | ☑ | [ảnh](../images/bai-01-gpio-led.jpg) |
| 02_button | 29/12/2026 | ☑ | [ảnh](../images/bai-02-button.jpg) |
| 03_seg7 | 29/12/2026 | ☑ | [ảnh](../images/bai-03-seg7.jpg) |
| 04_ext_int | 29/12/2026 | ☑ | [ảnh](../images/bai-04-ext-int.jpg) |
| 05_timer | 29/12/2026 | ☑ |  |
| 06_pwm | 29/12/2026 | ☑ |  |
| 07_uart | 29/12/2026 (mô phỏng) | ☐ KIT, ☑ mô phỏng | Không có module USB-UART. [Terminal](../../simulation/anh/bai07-terminal.png) |
| 08_lcd (LCD qua I2C) | 22/12/2026 | ☑ | [nhật ký 22/12](../nhat-ky/README.md) |
| 08_lcd (LCD song song ở `J7`) | 29/12/2026 | ☑ | Nội dung đúng cả 4 màn hình; chữ mờ khi nhìn thẳng (đèn nền không nối, tương phản cố định bằng `R5`) |
| 09_adc_lcd | 29/12/2026 | ☑ | [ảnh](../images/bai-09-adc-lcd.jpg) |
| 11_buzzer | 29/12/2026 (mô phỏng) | ☐ KIT, ☑ mô phỏng | Không có còi và transistor. [Ảnh](../../simulation/anh/bai11-coi-do-262hz.png): 262 / 294 / 330 Hz |
| 12_demo_menu | 29/12/2026 | ☑ | [ảnh](../images/bai-12-demo-menu.jpg) |
| 13_dht_lcd (LCD qua I2C, DHT22 ở `PC7`) | 22/12/2026 | ☑ | [nhật ký 22/12](../nhat-ky/README.md) |
| 13_dht_lcd (LCD song song ở `J7`, DHT22 ở `PA1`) | 29/12/2026 | ☑ | [ảnh](../images/bai-13-dht-lcd.jpg): 22,7 °C, 52,6 % |

## TC4 – UART 9600 bps chạy liên tục 10 phút

> Kế hoạch: *UART 9600 bps truyền/nhận ổn định trong phép thử liên tục 10 phút; không xuất hiện ký tự sai quan sát được.*

Cách thử: nạp `07_uart`, chạy `python tools/uart_test.py COMx`. Script gửi dữ liệu ngẫu nhiên trong 600 s, so sánh với dữ liệu KIT phản hồi và lưu báo cáo vào `logs/`.

| Ngày | Cổng / module | Thời gian | Tổng byte | Byte sai/mất | Kết quả | File log |
|---|---|---|---|---|:-:|---|
| | | | | | ☐ | |
| 29/12/2026 | **Mô phỏng Proteus**, ATmega16 thứ hai thay cho máy tính | 600 s | 529.472 | 0 | ☑ mô phỏng | [ảnh](../../simulation/anh/tc4-uart-10-phut.png) |

Khi cho xung nhịp lệch ±2 % và ±4 %, mô phỏng 60 s vẫn không có byte sai; lệch ±6 % thì bắt đầu sai (xem [simulation/](../../simulation/README.md)).

## TC5 – LCD, ADC

> Kế hoạch: *LCD hiển thị rõ; nhận đúng 16/16 phím trong 20 lần thử mỗi phím; ADC thay đổi đơn điệu khi xoay biến trở.*

**LCD:** nội dung đúng cả 2 dòng ([ảnh](../images/bai-09-adc-lcd.jpg)), nhưng chữ mờ khi nhìn thẳng (đèn nền không nối, tương phản cố định bằng `R5` 470 Ω).

**Bàn phím 4x4:** không thực hiện, vì không có bàn phím để thử (xem [điều chỉnh so với kế hoạch](../ke-hoach/README.md)).

**ADC** (bài `09_adc_lcd`, xoay VR1 từ đầu này sang đầu kia):

| Vị trí | ADC đọc | U tính (V) | U đo bằng đồng hồ tại PA0 (V) | Sai lệch |
|---|---|---|---|---|
| Sát GND | | | | |
| 1/4 | | | | |
| 1/2 | | | | |
| 3/4 | | | | |
| Sát VCC | | | | |

**Mô phỏng** (Proteus, 29/12/2026, [ảnh](../../simulation/anh/bai09-adc-50.png)):

| Vị trí biến trở | ADC đọc | U tính (V) | U vôn kế tại PA0 (V) |
|:-:|:-:|:-:|:-:|
| 0 % | 0 | 0,00 | 0,00 |
| 25 % | 256 | 1,25 | 1,25 |
| 50 % | 512 | 2,50 | 2,50 |
| 75 % | 768 | 3,75 | 3,75 |
| 100 % | 1023 | 5,00 | 5,00 |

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
