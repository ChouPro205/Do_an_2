# KIT phát triển ATmega16 – Đồ án 2

<table>
<tr><td><b>Trường</b></td><td>Đại học Bách khoa Hà Nội – Trường Điện – Điện tử</td></tr>
<tr><td><b>Học phần</b></td><td>Đồ án 2 – Mã lớp 772645 – Học kỳ 20261</td></tr>
<tr><td><b>Đề tài</b></td><td>DA26111 – Thiết kế phát triển KIT ATmega16</td></tr>
<tr><td><b>Giảng viên hướng dẫn</b></td><td>Nguyễn Minh Đức</td></tr>
<tr><td><b>Sinh viên thực hiện</b></td><td>Lê Hải Châu – MSSV 20233283</td></tr>
</table>

<p align="center"><img src="docs/images/kit-mat-tren.jpg" width="640" alt="KIT ATmega16 sau khi hàn"></p>

## Giới thiệu

Đây là KIT học tập dùng vi điều khiển ATmega16. PCB do giảng viên cung cấp, em tự hàn linh kiện, kiểm tra từng khối, rồi viết chương trình mẫu cho các ngoại vi: GPIO, ngắt ngoài, Timer, PWM, ADC, UART, LCD 16x2 và bàn phím ma trận 4x4.

Repo này lưu toàn bộ quá trình làm đồ án: mã nguồn, tài liệu phần cứng, ghi chép kiến thức, nhật ký theo tuần, lỗi gặp phải và cách sửa, số liệu đo kiểm.

### Mục tiêu (theo kế hoạch đã đăng ký)

- Hoàn thiện KIT phát triển ATmega16 phục vụ học tập và thực hành hệ nhúng cơ bản.
- Lắp ráp, hàn và kiểm tra từng khối phần cứng: nguồn 5 V, clock/reset, ISP, LED, nút nhấn, biến trở, UART, LCD.
- Viết chương trình mẫu cho GPIO, ngắt, Timer/PWM, ADC, UART, LCD 1602 và bàn phím 4x4.
- Đo kiểm nguồn, xung clock, tín hiệu vào/ra. Ghi lại lỗi và cách khắc phục.

## Phần cứng tóm tắt

| Khối | Thành phần |
|---|---|
| Vi điều khiển | ATmega16A DIP-40, thạch anh 8 MHz (hiện đang chạy RC nội 1 MHz, xem [fuse](docs/kien-thuc/01-fuse-va-xung-clock.md)) |
| Nguồn | Adapter 9–12 VDC → 1N4007 chống ngược → LM7805 → 5 V, LED báo nguồn |
| Nạp | Header ISP 10 chân (J2), mạch nạp USBasp |
| Vào/ra trên bo | 8 LED đơn (Port D), LED 7 thanh anode chung (Port C), 4 nút nhấn (PB1–PB4), biến trở 10k (PA0), nút RESET |
| Giao tiếp | Header UART J8 (nối module USB-UART), LCD 16x2 (J7), 4 header mở rộng Port A/B/C/D |
| Gắn ngoài | Bàn phím 4x4 (PA1–PA7 + PB0), còi qua transistor (PD4) |

Chi tiết: [bảng chân](docs/hardware/pinout.md) · [BOM](docs/hardware/bom.md) · [lắp ngoại vi](docs/hardware/lap-ngoai-vi.md) · [kiểm tra sau khi hàn](docs/hardware/kiem-tra-sau-han.md)

## Cấu trúc thư mục

```
├── firmware/
│   ├── common/          thư viện dùng chung: board, nút, LED 7 thanh, LCD, UART, ADC, tick, keypad, còi, PWM
│   ├── labs/            các bài thực hành 01 → 12
│   ├── tests/           chương trình kiểm tra phần cứng (sau khi hàn, đo clock)
│   └── Makefile
├── tools/               build.ps1, flash.ps1, serial_log.py, uart_test.py
└── docs/
    ├── hardware/        bảng chân, BOM, lắp ngoại vi, kiểm tra sau hàn
    ├── kien-thuc/       ghi chép kiến thức đã học
    ├── nhat-ky/         nhật ký theo tuần, lỗi và cách khắc phục
    ├── do-kiem/         biên bản kiểm thử TC1–TC6, số liệu đo, log
    ├── ke-hoach/        kế hoạch đồ án đã đăng ký
    └── huong-dan-su-dung.md
```

## Bắt đầu nhanh

**Cần có:** avr-gcc và avrdude (có sẵn khi cài Arduino IDE + gói *Arduino AVR Boards*), mạch nạp USBasp. Trên Windows, driver USBasp cài bằng [Zadig](https://zadig.akeo.ie/) (chọn libusbK).

```powershell
# 1. Đọc chip ID và fuse (chỉ đọc, không ghi gì)
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 -Read

# 2. Build một bài
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\01_gpio_led

# 3. Nạp (chỉ ghi Flash, script không bao giờ ghi fuse/lock)
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\01_gpio_led
```

Trên Linux hoặc Git Bash có make: `cd firmware && make LAB=labs/01_gpio_led flash`.

> Trước khi nạp: chỉ cấp **một** nguồn 5 V (đã cắm adapter thì bỏ jumper cấp nguồn trên USBasp), cáp ISP đúng chiều (chân 1 = MOSI). Quy trình đầy đủ: [nạp ISP](docs/kien-thuc/02-nap-isp-usbasp.md).

## Danh sách bài thực hành

| Bài | Nội dung | Ngoại vi / chân | Yêu cầu | Đã chạy trên KIT |
|---|---|---|---|:-:|
| [01_gpio_led](firmware/labs/01_gpio_led) | LED chạy, 4 hiệu ứng | PD2–PD7 | FR3 | ☐ |
| [02_button](firmware/labs/02_button) | Nút nhấn, chống dội | PB1–PB4, LED, 7 thanh | FR3 | ☐ |
| [03_seg7](firmware/labs/03_seg7) | Đếm hex trên LED 7 thanh | Port C | FR3 | ☐ |
| [04_ext_int](firmware/labs/04_ext_int) | Ngắt ngoài INT2, quan sát dội phím | PB2 | FR3 | ☐ |
| [05_timer](firmware/labs/05_timer) | Timer1 CTC ngắt 1 s, đồng hồ giây | Timer1 | FR4 | ☐ |
| [06_pwm](firmware/labs/06_pwm) | PWM chỉnh độ sáng LED7 | OC1B = PD4, PA0 | FR4 | ☐ |
| [07_uart](firmware/labs/07_uart) | Dòng lệnh qua UART, chế độ echo | PD0/PD1, J8 | FR6 | ☐ |
| [08_lcd](firmware/labs/08_lcd) | LCD 16x2, ký tự tự tạo, chữ chạy | J7 | FR5 | ☐ |
| [09_adc_lcd](firmware/labs/09_adc_lcd) | Vôn kế ADC, thanh mức trên LCD | PA0, J7 | FR5 | ☐ |
| [10_keypad](firmware/labs/10_keypad) | Bàn phím 4x4, đếm số lần nhấn từng phím | PA1–PA7, PB0 | FR7 | ☐ |
| [11_buzzer](firmware/labs/11_buzzer) | Còi, tạo tần số bằng Timer1 | PD4 | FR4 | ☐ |
| [12_demo_menu](firmware/labs/12_demo_menu) | Demo tích hợp: menu trên LCD | tất cả | FR8 | ☐ |

Chương trình kiểm tra phần cứng: [tests/](firmware/tests). Trong đó `test_kit` đã nạp thành công ngày 03/12/2026.

## Tiến độ và nghiệm thu

- Nhật ký theo tuần: [docs/nhat-ky](docs/nhat-ky/README.md)
- Lỗi đã gặp và cách khắc phục: [docs/nhat-ky/loi-va-khac-phuc.md](docs/nhat-ky/loi-va-khac-phuc.md)
- Biên bản kiểm thử theo tiêu chí TC1–TC6: [docs/do-kiem](docs/do-kiem/README.md)

## Tài liệu tham khảo

1. Microchip, *ATmega16A Datasheet* – https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-8154-8-bit-AVR-ATmega16A_Datasheet.pdf
2. Hitachi, *HD44780U (LCD-II) Datasheet* – https://www.sparkfun.com/datasheets/LCD/HD44780.pdf
3. *avr-libc User Manual* – https://www.nongnu.org/avr-libc/user-manual/
4. Thomas Fischl, *USBasp – USB programmer for Atmel AVR* – https://www.fischl.de/usbasp/
5. *AVRDUDE* – https://github.com/avrdudes/avrdude
6. Sơ đồ nguyên lý tham khảo và PCB KIT ATmega16 do GVHD cung cấp.

## Giấy phép

Mã nguồn phát hành theo giấy phép MIT, xem [LICENSE](LICENSE).
