# KIT phát triển ATmega16 – Đồ án 2

<table>
<tr><td><b>Trường</b></td><td>Đại học Bách khoa Hà Nội – Trường Điện – Điện tử</td></tr>
<tr><td><b>Học phần</b></td><td>Đồ án 2 – Mã lớp 772645 – Học kỳ 20261</td></tr>
<tr><td><b>Đề tài</b></td><td>DA26111 – Thiết kế phát triển KIT ATmega16</td></tr>
<tr><td><b>Giảng viên hướng dẫn</b></td><td>Nguyễn Minh Đức</td></tr>
<tr><td><b>Sinh viên thực hiện</b></td><td>Lê Hải Châu – MSSV 20233283</td></tr>
</table>

<p align="center"><img src="docs/images/kit-mat-tren.jpg" width="640" alt="KIT ATmega16 thực tế sau khi hàn"><br><i>Bo mạch KIT ATmega16 thực tế sau khi hàn</i></p>

## Giới thiệu

Đây là KIT học tập và thực hành vi điều khiển **ATmega16A** thực hiện cho học phần Đồ án 2. Toàn bộ phần cứng (sơ đồ nguyên lý, mạch in 2 lớp, Gerber, BOM, mô hình 3D) được vẽ hoàn chỉnh trên **KiCad 10** bám sát bo mạch thực tế; đồng thời xây dựng bộ thư viện driver C và các bài thực hành mẫu cho GPIO, ngắt ngoài, Timer, PWM, ADC, UART, LCD 1602 (I2C PCF8574), bàn phím ma trận 4×4, còi và cảm biến nhiệt độ – độ ẩm **DHT22**.

Repo này lưu toàn bộ hồ sơ đồ án: thiết kế phần cứng KiCad, mã nguồn firmware, tài liệu phần cứng, ghi chép kiến thức, nhật ký thực hiện, lỗi gặp phải và cách khắc phục, số liệu đo kiểm.

**Tình trạng (22/12/2026):**
- Hoàn thiện thiết kế phần cứng KiCad 10 trong [hardware/](hardware/) (**0 lỗi ERC, 0 lỗi DRC, 0 sai lệch schematic**, sẵn sàng Gerber/BOM/STEP 3D).
- KIT thực tế đã hàn xong, nạp ISP ổn định (`1E 94 03`, fuse mặc định `0xE1 / 0x99`).
- Đã kiểm thử thực tế thành công **LCD 1602 I2C** (`08_lcd`), **cảm biến nhiệt độ – độ ẩm DHT22** (`13_dht_lcd`), xác minh nút nhấn `PB1–PB4` (`PB0–PB3`) và đồng bộ toàn bộ thư viện/bài mẫu (build sạch 17/17 chương trình). Tiến độ chi tiết xem ở [nhật ký](docs/nhat-ky/README.md).

### Mục tiêu (theo kế hoạch đã đăng ký)

- Hoàn thiện thiết kế sơ đồ nguyên lý, PCB 2 lớp và bộ KIT phát triển ATmega16 phục vụ học tập hệ nhúng cơ bản.
- Lắp ráp, hàn và kiểm tra từng khối phần cứng: nguồn 5 V, clock/reset, ISP, LED, nút nhấn, biến trở, UART, LCD I2C và cảm biến DHT22.
- Xây dựng chương trình mẫu cho GPIO, ngắt, Timer/PWM, ADC, UART, LCD 1602, bàn phím 4×4 và ứng dụng đo nhiệt độ – độ ẩm.
- Đo kiểm nguồn, xung clock, tín hiệu vào/ra; ghi nhận lỗi thực tế và cách khắc phục.

## Phần cứng tóm tắt

| Khối | Thành phần |
|---|---|
| Vi điều khiển | ATmega16A-PU (DIP-40), thạch anh 8 MHz (hiện chạy RC nội 1 MHz theo fuse mặc định, xem [fuse](docs/kien-thuc/01-fuse-va-xung-clock.md)) |
| Nguồn | Adapter 9–12 VDC → D1 1N4007 chống ngược → LM7805 → 5 V, tụ lọc 1000 µF, LED báo nguồn D2 |
| Nạp | Header ISP 10 chân chuẩn Atmel (`J2`), mạch nạp USBasp |
| Vào/ra trên bo | 8 LED đơn `D3–D10` (Port D, `JP1`), LED 7 thanh anode chung `D11` (Port C, `JP2`), 4 nút nhấn `PB1–PB4` (`PB0–PB3`), biến trở 10k `VR1` (`PA0`), nút `RESET` (`PB5`) |
| Giao tiếp & mở rộng | Header UART `J8`, 4 header mở rộng `J3` (Port-A), `J4` (Port-B), `J5` (Port-C), `J6` (Port-D), header LCD 16 chân `J7` |
| Ngoại vi gắn ngoài | LCD 1602 I2C PCF8574 (`PC0=SCL`, `PC1=SDA`), cảm biến DHT22 (`PC7`), bàn phím 4×4 (`PA1–PA7` + `PB4`), còi qua transistor (`PD4`), module USB-UART 5 V (`J8`) |

Chi tiết: [thiết kế KiCad](hardware/README.md) · [bảng chân](docs/hardware/pinout.md) · [BOM](docs/hardware/bom.md) · [lắp ngoại vi](docs/hardware/lap-ngoai-vi.md) · [kiểm tra sau khi hàn](docs/hardware/kiem-tra-sau-han.md)

### Sơ đồ nguyên lý và PCB (KiCad 10)

Thiết kế hoàn chỉnh trên **KiCad 10** (`100 × 84 mm`, 2 lớp, phủ đồng GND mặt dưới, **0 lỗi ERC / 0 lỗi DRC / 0 sai lệch schematic**), bố trí linh kiện khớp sát bo mạch thực tế. File gốc và gói đặt mạch xem tại [hardware/](hardware/) ([PDF nguyên lý](hardware/kit_atmega16_schematic.pdf) · [PDF mạch in 2D](hardware/kit_atmega16_pcb_2d.pdf) · [Gerber ZIP](hardware/kit_atmega16_gerbers.zip) · [BOM CSV](hardware/kit_atmega16_bom.csv) · [STEP 3D](hardware/kit_atmega16_3d.step)).

<p align="center"><img src="hardware/renders/schematic.svg" width="900" alt="Sơ đồ nguyên lý KIT ATmega16 trên KiCad 10"><br><i>Sơ đồ nguyên lý KIT ATmega16 (KiCad 10 – 0 lỗi ERC)</i></p>

<table>
<tr>
<td align="center"><img src="hardware/renders/pcb_2d.svg" width="440" alt="Mạch in 2 lớp KiCad"><br><i>Mạch in 2 lớp (F.Cu, B.Cu phủ GND, Silkscreen – 0 lỗi DRC)</i></td>
<td align="center"><img src="hardware/renders/pcb_3d_top.png" width="440" alt="Mô hình 3D mặt trên"><br><i>Mô hình 3D mặt trên (bố trí theo mạch thực tế)</i></td>
</tr>
<tr>
<td align="center"><img src="hardware/renders/pcb_3d_iso.png" width="440" alt="Mô hình 3D phối cảnh"><br><i>Mô hình 3D góc phối cảnh</i></td>
<td align="center"><img src="hardware/renders/pcb_3d_bottom.png" width="440" alt="Mô hình 3D mặt dưới"><br><i>Mô hình 3D mặt dưới (phủ đồng GND)</i></td>
</tr>
</table>

## Cấu trúc thư mục

```
├── hardware/            thiết kế KiCad 10 (schematic, PCB 2 lớp, Gerber, BOM, STEP 3D, renders, báo cáo ERC/DRC)
├── firmware/
│   ├── common/          thư viện dùng chung: board, nút, LED 7 thanh, LCD I2C, DHT11/22, UART, ADC, tick, keypad, còi, PWM
│   ├── labs/            các bài thực hành 01 → 13 (kèm bài đo nhiệt độ – độ ẩm DHT22 & menu tích hợp)
│   ├── tests/           chương trình kiểm tra phần cứng (test_kit, test_7seg, test_lcd_i2c, clock_check)
│   └── Makefile
├── tools/               build.ps1, flash.ps1, serial_log.py, uart_test.py
└── docs/
    ├── hardware/        bảng chân, BOM, lắp ngoại vi, kiểm tra sau hàn
    ├── images/          ảnh thực tế bo mạch và kết quả chạy thử
    ├── kien-thuc/       ghi chép kiến thức đã học
    ├── nhat-ky/         nhật ký theo tuần, lỗi và cách khắc phục
    ├── do-kiem/         biên bản kiểm thử TC1–TC6, số liệu đo, log
    ├── ke-hoach/        kế hoạch đồ án đã đăng ký
    └── huong-dan-su-dung.md
```

## Quy tắc nạp an toàn

Những quy tắc này để chip không bị khóa và mạch không bị hỏng. Giải thích chi tiết: [fuse](docs/kien-thuc/01-fuse-va-xung-clock.md), [nạp ISP](docs/kien-thuc/02-nap-isp-usbasp.md), [lưu ý khi viết code](docs/kien-thuc/03-luu-y-phan-cung-khi-viet-code.md).

**Trước khi nạp**
1. Chip cắm đúng chiều. Cáp ISP đúng chiều: chân 1 là MOSI, chân 2 là VCC.
2. Chỉ cấp **một** nguồn 5 V. Đã cắm adapter thì bỏ jumper cấp nguồn trên USBasp, và không lấy 5 V từ module USB-UART.
3. Đọc chip ID trước (`flash.ps1 -Read`). Phải thấy `1E 94 03`. Báo lỗi thì dừng lại, không nạp tiếp.

**Khi nạp**
- Chỉ ghi Flash (Chip Erase + Program Flash + Verify). **Không** tích Program Fuse hoặc Program Lock. `tools/flash.ps1` không bao giờ ghi fuse.
- Fuse hiện tại giữ nguyên mặc định `LFUSE = 0xE1`, `HFUSE = 0x99` (RC nội 1 MHz). Code build với `F_CPU = 1000000UL` và nạp với SCK chậm (`-B 32`).
- Không chọn External Clock (`CKSEL = 0000`), thạch anh tần số thấp hay RC ngoài. Không đụng vào bit `SPIEN`. Nếu ghi sai các fuse này thì chip không nạp ISP được nữa.
- Nếu đổi sang thạch anh 8 MHz thì chỉ dùng đúng `LFUSE = 0xFF`, `HFUSE = 0xD9`, gõ thẳng giá trị hex; đọc fuse cũ ra trước khi ghi và không rút cáp khi đang ghi fuse.
- Trong ProGISP: khi đổi loại chip, khung Fuse hiện giá trị mặc định của phần mềm chứ không phải fuse thật trong chip. Phải kiểm tra danh sách thao tác trước khi bấm Auto.

**Trong code**
- `PB0–PB3` (4 nút nhấn `PB1–PB4` nối thẳng GND) và `PA0` (biến trở `VR1` nối thẳng) **không bao giờ đặt làm output**.
- Không dùng LED 7 thanh cùng lúc với LCD / DHT trên Port C: luôn **rút jumper `JP2`** khi dùng LCD I2C và cảm biến DHT22.
- Code không được tự ghi fuse hoặc lock bit.

## Danh sách bài thực hành

| Bài | Nội dung | Ngoại vi / chân | Yêu cầu | Đã chạy trên KIT |
|---|---|---|---|:-:|
| [01_gpio_led](firmware/labs/01_gpio_led) | LED chạy, 4 hiệu ứng | `PD2–PD7` | FR3 | ☐ |
| [02_button](firmware/labs/02_button) | Nút nhấn, chống dội | `PB0–PB3`, LED, 7 thanh | FR3 | ☐ |
| [03_seg7](firmware/labs/03_seg7) | Đếm hex trên LED 7 thanh | Port C (`JP2`) | FR3 | ☐ |
| [04_ext_int](firmware/labs/04_ext_int) | Ngắt ngoài `INT2`, quan sát dội phím | `PB2` (nút `PB3`) | FR3 | ☐ |
| [05_timer](firmware/labs/05_timer) | Timer1 CTC ngắt 1 s, đồng hồ giây | Timer1 | FR4 | ☐ |
| [06_pwm](firmware/labs/06_pwm) | PWM chỉnh độ sáng LED7 | `OC1B` = `PD4`, `PA0` | FR4 | ☐ |
| [07_uart](firmware/labs/07_uart) | Dòng lệnh qua UART, chế độ echo | `PD0/PD1`, `J8` | FR6 | ☐ |
| [08_lcd](firmware/labs/08_lcd) | LCD 1602 I2C, ký tự tự tạo, chữ chạy | `PC0/PC1` (I2C), `PB0` | FR5 | ☑ |
| [09_adc_lcd](firmware/labs/09_adc_lcd) | Vôn kế ADC, thanh mức trên LCD | `PA0`, LCD I2C | FR5 | ☐ |
| [10_keypad](firmware/labs/10_keypad) | Bàn phím 4×4, đếm số lần nhấn từng phím | `PA1–PA7`, `PB4` | FR7 | ☐ |
| [11_buzzer](firmware/labs/11_buzzer) | Còi, tạo tần số bằng Timer1 | `PD4` | FR4 | ☐ |
| [12_demo_menu](firmware/labs/12_demo_menu) | Demo tích hợp: menu trên LCD | tất cả | FR8 | ☐ |
| [13_dht_lcd](firmware/labs/13_dht_lcd) | Đo nhiệt độ & độ ẩm DHT22, hiển thị LCD I2C | `PC7` (DHT22), LCD I2C | Mở rộng | ☑ |

Chương trình kiểm tra phần cứng: [tests/](firmware/tests) (`test_kit` đã chạy ngày 03/12/2026; `test_lcd_i2c` đã chạy ngày 22/12/2026).

## Tiến độ và nghiệm thu

- Nhật ký theo tuần: [docs/nhat-ky](docs/nhat-ky/README.md)
- Lỗi đã gặp và cách khắc phục: [docs/nhat-ky/loi-va-khac-phuc.md](docs/nhat-ky/loi-va-khac-phuc.md)
- Biên bản kiểm thử theo tiêu chí TC1–TC6: [docs/do-kiem](docs/do-kiem/README.md)

## Tài liệu tham khảo

1. Microchip, *ATmega16A Datasheet* – https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-8154-8-bit-AVR-ATmega16A_Datasheet.pdf
2. Hitachi, *HD44780U (LCD-II) Datasheet* – https://www.sparkfun.com/datasheets/LCD/HD44780.pdf
3. NXP, *PCF8574 Remote 8-bit I/O Expander for I2C-bus* – https://www.nxp.com/docs/en/data-sheet/PCF8574_PCF8574A.pdf
4. Aosong, *AM2302 / DHT22 Digital Temperature & Humidity Sensor Datasheet* – https://cdn-shop.adafruit.com/datasheets/Digital+humidity+and+temperature+sensor+AM2302.pdf
5. *avr-libc User Manual* – https://www.nongnu.org/avr-libc/user-manual/
6. Thomas Fischl, *USBasp – USB programmer for Atmel AVR* – https://www.fischl.de/usbasp/
7. *AVRDUDE* – https://github.com/avrdudes/avrdude
8. Tài liệu kỹ thuật mô tả thiết kế mạch KIT phát triển cho VĐK AVR – Trường Điện – Điện tử, ĐHBK Hà Nội.

## Giấy phép

Mã nguồn phát hành theo giấy phép MIT, xem [LICENSE](LICENSE).
