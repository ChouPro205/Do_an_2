# Nhật ký thực hiện

## Tiến độ theo tuần (kế hoạch ↔ thực tế)

Cột *Dự kiến* lấy từ bản kế hoạch đã đăng ký. Cột *Thực tế* ghi những gì đã làm được thật, có minh chứng đi kèm (ảnh, video, commit, log).

| Tuần | Thời gian | Dự kiến | Thực tế | Minh chứng |
|---|---|---|---|---|
| 1 | 16/09 – 22/09 | Khảo sát datasheet, chốt yêu cầu, sơ đồ khối, phân bổ chân I/O | Khảo sát tài liệu ATmega16, lập sơ đồ khối và quy hoạch chân I/O | [bảng chân](../hardware/pinout.md) |
| 2 | 23/09 – 29/09 | Chốt BOM, chọn linh kiện, đặt mua / đăng ký mượn | Chốt danh mục 12 mục vật tư; mua linh kiện, mượn USBasp theo danh mục. BOM chi tiết đưa lên repo 18/12 | [BOM](../hardware/bom.md) |
| 3 | 30/09 – 06/10 | Schematic các khối, ERC | Nghiên cứu sơ đồ nguyên lý mẫu của GVHD; bản vẽ lại trên KiCad 10, ERC 0 lỗi, xong 22/12 | [ERC](../../hardware/reports/erc_report.json) |
| 4 | 07/10 – 13/10 | PCB, DRC, Gerber | Bo mạch vật lý làm theo thiết kế mẫu GVHD; sau đó vẽ lại hoàn chỉnh toàn bộ schematic & PCB 2 lớp trên KiCad 10 khớp bo thật (22/12) | [hardware/](../../hardware/) |
| 5 | 14/10 – 20/10 | Hàn linh kiện; kiểm tra chập, nguồn 5 V, clock, reset | Hàn xong bo mạch; nạp `test_kit` lần đầu 03/12. Chưa có bảng số liệu đo | [ảnh bo](../images/kit-mat-tren.jpg) |
| 6 | 21/10 – 27/10 | GPIO, ngắt ngoài, Timer/PWM, ADC | Driver và bài 01–06, 09 đưa lên repo 18/12; chạy đúng trên KIT 29/12 | [đo kiểm](../do-kiem/README.md), `0e08429`, `b756d56`, `beffbe8` |
| 7 | 28/10 – 03/11 | UART, LCD 1602, keypad 4x4 | UART, LCD, keypad đưa lên repo 18/12; LCD I2C chạy trên KIT 22/12, chuyển sang LCD song song và chạy đúng 29/12; UART mới chạy mô phỏng Proteus vì không có module USB-UART; bỏ phần thử keypad vì không có bàn phím | `beffbe8`, `4b7cd26`, [mô phỏng](../../simulation/README.md) |
| 8 | 04/11 – 10/11 | Tích hợp menu kiểm tra KIT; sửa lỗi | Demo menu đưa lên repo 18/12, chạy đúng trên KIT 29/12; ghi lại các lỗi và cách xử lý | [lỗi](loi-va-khac-phuc.md) |
| 9 | 11/11 – 17/11 | Đo kiểm theo tiêu chí nghiệm thu | Có biên bản và công cụ đo; TC1 đạt, TC3 chạy đúng 10/12 bài trên KIT; TC2, TC4, TC5 mới có số liệu mô phỏng Proteus | [đo kiểm](../do-kiem/README.md) |
| 10 | 18/11 – 24/11 | Hoàn thiện KIT, mã nguồn, hướng dẫn, báo cáo | Xong mã nguồn và hướng dẫn sử dụng; báo cáo cuối kỳ xong 29/12; chưa có slide | [hướng dẫn](../huong-dan-su-dung.md), [báo cáo](../bao-cao-cuoi-ky/) |
| – | 25/11 – nay | (ngoài kế hoạch) | Nạp thành công lần đầu (03/12); dựng repo & 12 bài mẫu (18/12); hoàn thiện KiCad 10 (0 ERC/DRC), chạy thực tế LCD 1602 I2C, xác minh nút `PB0–PB3` và đo cảm biến DHT22 (22/12) | `9e28cf7`, [hardware/](../../hardware/), `08_lcd`, `13_dht_lcd` |

## Nhật ký chi tiết

Mỗi lần làm việc với KIT thì thêm một mục ở **đầu** danh sách: ngày, làm gì, kết quả, vấn đề gặp phải. Ảnh và video để trong `docs/images/` hoặc gắn link.

### 29/12/2026 – Chuyển sang LCD song song, dời DHT22 sang PA1

- Cắm LCD 16x2 song song thẳng vào `J7`, đúng đầu nối có sẵn trên bo, thay cho LCD I2C nối dây rời.
- Đổi mặc định của `lcd.h` sang song song (`LCD_USE_I2C = 0`), sửa lỗi không biên dịch được ở chế độ này (xem [lỗi 07](loi-va-khac-phuc.md)). Vẫn dùng được LCD I2C bằng tham số `-LcdI2C` của `build.ps1`.
- PC7 giờ là D7 của LCD nên chuyển chân DHT22 sang `PA1` (`J3` chân 2). LED báo lỗi của bài 13 chuyển từ PD7 sang PD3.
- `test_kit` và `test_7seg` trước đây xuất PD5 = 1 (RW của LCD). Sửa lại luôn giữ PD5 = 0 để an toàn nếu lỡ chạy khi đang cắm LCD.
- Build lại 16/16 chương trình, không lỗi, không cảnh báo.
- Đọc vòng màu R5–R13 trên bo: 470 Ω, khác với 1 kΩ ghi trên sơ đồ. Đã sửa [BOM](../hardware/bom.md).
- Nạp và chạy lần lượt trên KIT (nguồn 5 V từ USBasp): `test_kit`, bài 01–06, 08, 09, 12, 13 đều chạy đúng. DHT22 lúc đầu không phản hồi do cắm sai chân ([lỗi 08](loi-va-khac-phuc.md)).
- LCD hiện đúng nội dung nhưng nhìn thẳng thì mờ, phải nhìn nghiêng mới rõ.
- Bài 07 và 11 không chạy được trên KIT vì không có module USB-UART, còi và transistor. Dựng mô phỏng Proteus cho hai bài này, thêm khối nguồn, ADC, DHT22, xung nhịp và phép thử UART 10 phút. Mạch và kết quả để trong [simulation/](../../simulation/README.md).
- Khi mô phỏng DHT22 ở nhiệt độ âm thì thấy bài 13 bị mất chữ `C` trên LCD, đã sửa ([lỗi 09](loi-va-khac-phuc.md)).
- **Việc tiếp theo:** nạp lại bài 13 bản đã sửa lên KIT; đo nguồn và RESET khi có đồng hồ; thử UART và còi khi có linh kiện.

### 28/12/2026 – Rà soát tài liệu

- Sửa các chỗ còn ghi theo bản cũ: chân nút nhấn (PB0–PB3), cột C4 của keypad (PB4), cách nối LCD I2C, biên bản TC1 và bảng tiến độ theo tuần.
- Build lại toàn bộ: 17/17 chương trình không lỗi.
- Bỏ bài `10_keypad` và mục bàn phím trong `12_demo_menu` (menu còn 7 mục) vì không có bàn phím 4x4. Driver `keypad` vẫn giữ trong thư viện. Còn 16 chương trình, build không lỗi.
- **Việc tiếp theo:** chạy thử các bài còn lại trên KIT, đo TC2–TC5, viết báo cáo cuối kỳ.

### 22/12/2026 – Hoàn thiện KiCad 10, chạy thực tế LCD 1602 I2C và cảm biến DHT22

- **Thiết kế phần cứng KiCad 10 (`hardware/`):**
  - Vẽ hoàn chỉnh sơ đồ nguyên lý (`kit_atmega16.kicad_sch`) và PCB 2 lớp `100 × 84 mm` phủ đồng GND mặt dưới (`kit_atmega16.kicad_pcb`) bám sát sơ đồ tham khảo `SET HUST` và bố trí linh kiện trên bo mạch thật.
  - Kiểm tra **ERC: 0 lỗi, 0 cảnh báo**; **DRC (`--refill-zones --schematic-parity`): 0 vi phạm, 0 net hở, 0 sai lệch schematic**.
  - Xuất đầy đủ gói chế tạo và trình bày: PDF nguyên lý, PDF mạch in 2D, 22 file Gerber/khoan (`kit_atmega16_gerbers.zip`), BOM CSV, mô hình 3D STEP và ảnh render 2D/3D (commit `9e28cf7`).
- **Kiểm thử thực tế LCD 1602 I2C (PCF8574):**
  - Nâng cấp `firmware/common/lcd.h/.c` sang chế độ mặc định hardware TWI I2C (`LCD_USE_I2C=1`, `PC0=SCL`, `PC1=SDA`, tự dò địa chỉ `0x27`/`0x3F`, giữ nguyên nhánh 8-bit song song khi build `-DLCD_USE_I2C=0`).
  - Lắp LCD I2C (`GND`→`J8-6`, `VCC`→`J8-4`, `SDA`→`J5-2`, `SCL`→`J5-1`, rút `JP2`), viết chương trình chẩn đoán `firmware/tests/test_lcd_i2c`, khắc phục lỗi tương phản và timing `t_AS` (xem [lỗi 04](loi-va-khac-phuc.md)), nạp chạy thành công `test_lcd_i2c` và `08_lcd`.
- **Xác minh chân nút nhấn trên bo thật & đồng bộ firmware:**
  - Phát hiện thực tế khi bấm `08_lcd`: 4 nút `PB1–PB4` trên bo nối vào **`PB0–PB3`** (không phải `PB1–PB4`; xem [lỗi 05](loi-va-khac-phuc.md)).
  - Đồng bộ lại `board.h`, `buttons.h`, `keypad.h/.c` (chuyển cột C4 sang chân trống `PB4`), `04_ext_int`, `test_kit` và tài liệu phần cứng (`pinout.md`, `lap-ngoai-vi.md`).
- **Lắp và kiểm thử cảm biến nhiệt độ – độ ẩm DHT22:**
  - Nối module DHT22 3 chân (`OUT`→`J5-8/PC7`, `+`/`-`→`5V/GND`), viết driver `firmware/common/dht.h/.c` và bài `firmware/labs/13_dht_lcd` hiển thị nhiệt độ, độ ẩm lên LCD I2C + gửi log UART.
  - Khắc phục lỗi `Sai checksum!` không ổn định ở `F_CPU = 1 MHz` bằng vòng đọc 40 bit nội tuyến + `Timer2` (`TCNT2` 8 bit, 1 µs/tick; xem [lỗi 06](loi-va-khac-phuc.md)). Nạp an toàn (`LFUSE=0xE1`, `HFUSE=0x99`) và xác nhận hiển thị ổn định trên KIT.
- **Đồng bộ hồ sơ dự án:**
  - Build sạch **16/16** chương trình (`tools/build.ps1 -All`, 0 lỗi, 0 cảnh báo).
  - Cập nhật `README.md` và `docs/hardware/README.md`: thay toàn bộ ảnh báo cáo mẫu bằng ảnh bo thật và bản vẽ KiCad 10 của dự án, xóa 3 ảnh mẫu cũ và mục Bắt đầu nhanh.
- **Việc tiếp theo:** nạp kiểm thử các bài còn lại (`09_adc_lcd`, `01–07`, `10–12`), tích hợp màn hình DHT22 vào `12_demo_menu`, hoàn thiện bảng đo kiểm TC2–TC6 và viết báo cáo đồ án.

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
