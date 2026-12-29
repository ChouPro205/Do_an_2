# KIT phát triển ATmega16 – Đồ án 2

<table>
<tr><td><b>Trường</b></td><td>Đại học Bách khoa Hà Nội – Trường Điện – Điện tử</td></tr>
<tr><td><b>Học phần</b></td><td>Đồ án 2 – Mã lớp 772645 – Học kỳ 20261</td></tr>
<tr><td><b>Đề tài</b></td><td>DA26111 – Thiết kế phát triển KIT ATmega16</td></tr>
<tr><td><b>Giảng viên hướng dẫn</b></td><td>Nguyễn Minh Đức</td></tr>
<tr><td><b>Sinh viên thực hiện</b></td><td>Lê Hải Châu – MSSV 20233283</td></tr>
</table>

<p align="center"><img src="docs/images/kit-mat-tren.jpg" width="640" alt="KIT ATmega16 sau khi hàn"><br><i>KIT ATmega16 sau khi hàn</i></p>

## Giới thiệu

KIT dùng vi điều khiển ATmega16A để học lập trình hệ nhúng cơ bản. Trên bo có nguồn 5 V, đầu nạp ISP, nút nhấn, biến trở, LED đơn, LED 7 thanh, đầu nối LCD 16x2 và UART. Các chân vào ra được đưa ra header để gắn thêm ngoại vi.

Repo gồm bản vẽ mạch trên KiCad 10, thư viện driver và 12 bài thực hành viết bằng C, các mạch mô phỏng Proteus, tài liệu và báo cáo.

**Báo cáo cuối kỳ:** [docs/bao-cao-cuoi-ky/](docs/bao-cao-cuoi-ky/) (Word và PDF)

## Kết quả

Tính đến ngày 29/12/2026:

| Hạng mục | Kết quả |
|---|---|
| Thiết kế mạch | Sơ đồ nguyên lý và mạch in 2 lớp trên KiCad 10, ERC và DRC 0 lỗi |
| Bo mạch | Đã hàn xong, nạp chương trình qua ISP bình thường |
| Chương trình | 10 trong 12 bài thực hành chạy đúng trên KIT |
| Bài UART và bài còi | Mới chạy đúng trên [mô phỏng Proteus](simulation/README.md), vì không có module USB-UART, còi và transistor |
| Khối nguồn LM7805 | Mới kiểm tra bằng mô phỏng, chưa đo trên bo thật |

Chi tiết: [biên bản đo kiểm](docs/do-kiem/README.md) · [nhật ký thực hiện](docs/nhat-ky/README.md) · [lỗi đã gặp và cách khắc phục](docs/nhat-ky/loi-va-khac-phuc.md)

<table>
<tr>
<td align="center"><img src="docs/images/bai-12-demo-menu.jpg" width="430" alt="Chương trình demo có menu"><br><i>Chương trình demo có menu (bài 12)</i></td>
<td align="center"><img src="docs/images/bai-13-dht-lcd.jpg" width="430" alt="Đo nhiệt độ, độ ẩm bằng DHT22"><br><i>Đo nhiệt độ, độ ẩm bằng DHT22 (bài 13)</i></td>
</tr>
</table>

## Phần cứng

| Khối | Thành phần |
|---|---|
| Vi điều khiển | ATmega16A-PU (DIP-40), chạy bộ dao động RC nội 1 MHz; trên bo có sẵn thạch anh 8 MHz |
| Nguồn | Adapter 9–12 VDC, đi-ốt chống ngược cực 1N4007, ổn áp LM7805 |
| Nạp chương trình | Đầu ISP 10 chân `J2`, mạch nạp USBasp |
| Đầu vào | 4 nút nhấn `PB1–PB4` (nối chân PB0–PB3), biến trở `VR1` (PA0), nút RESET |
| Hiển thị | 8 LED đơn (cổng D, jumper `JP1`), LED 7 thanh (cổng C, jumper `JP2`), đầu nối LCD 16x2 `J7` |
| Kết nối | UART `J8`, header `J3–J6` cho bốn cổng A, B, C, D |
| Gắn ngoài | LCD 16x2 ở `J7`, DHT22 ở PA1, còi qua transistor ở PD4 |

<p align="center"><img src="hardware/renders/schematic.svg" width="900" alt="Sơ đồ nguyên lý"><br><i>Sơ đồ nguyên lý</i></p>

<table>
<tr>
<td align="center"><img src="hardware/renders/pcb_2d.svg" width="430" alt="Mạch in 2 lớp"><br><i>Mạch in 2 lớp, 100 × 84 mm</i></td>
<td align="center"><img src="hardware/renders/pcb_3d_iso.png" width="430" alt="Mô hình 3D"><br><i>Mô hình 3D</i></td>
</tr>
</table>

Tài liệu phần cứng: [thiết kế KiCad và file gia công](hardware/README.md) · [bảng chân](docs/hardware/pinout.md) · [danh sách linh kiện](docs/hardware/bom.md) · [lắp ngoại vi](docs/hardware/lap-ngoai-vi.md) · [kiểm tra sau khi hàn](docs/hardware/kiem-tra-sau-han.md)

## Các bài thực hành

| Bài | Nội dung | Chân sử dụng | Trên KIT |
|---|---|---|:-:|
| [01_gpio_led](firmware/labs/01_gpio_led) | LED chạy, 4 hiệu ứng | PD2–PD7 | ☑ |
| [02_button](firmware/labs/02_button) | Nút nhấn, chống dội | PB0–PB3 | ☑ |
| [03_seg7](firmware/labs/03_seg7) | Đếm 0–F trên LED 7 thanh | Cổng C | ☑ |
| [04_ext_int](firmware/labs/04_ext_int) | Ngắt ngoài INT2 | PB2 (nút `PB3`) | ☑ |
| [05_timer](firmware/labs/05_timer) | Timer1 CTC, đếm giây | Cổng C | ☑ |
| [06_pwm](firmware/labs/06_pwm) | PWM chỉnh độ sáng LED | PD4, PA0 | ☑ |
| [07_uart](firmware/labs/07_uart) | Nhận lệnh từ máy tính qua UART | PD0, PD1 | Mô phỏng |
| [08_lcd](firmware/labs/08_lcd) | LCD 16x2, ký tự tự tạo, chữ chạy | `J7` | ☑ |
| [09_adc_lcd](firmware/labs/09_adc_lcd) | Vôn kế ADC hiển thị trên LCD | PA0, `J7` | ☑ |
| [11_buzzer](firmware/labs/11_buzzer) | Phát nốt nhạc ra còi | PD4 | Mô phỏng |
| [12_demo_menu](firmware/labs/12_demo_menu) | Chương trình demo có menu trên LCD | Nhiều khối | ☑ |
| [13_dht_lcd](firmware/labs/13_dht_lcd) | Đo nhiệt độ, độ ẩm bằng DHT22 | PA1, `J7` | ☑ |

Các bài đánh số theo thư mục, không có số 10. Thư viện dùng chung và cách thêm bài mới: [firmware/README.md](firmware/README.md).

## Biên dịch và nạp

Cần có avr-gcc và avrdude (có sẵn khi cài Arduino IDE), mạch nạp USBasp và driver libusbK. Chạy từ thư mục gốc của repo:

```powershell
# Biên dịch một bài, hoặc tất cả
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\12_demo_menu
powershell -ExecutionPolicy Bypass -File tools\build.ps1 -All

# Đọc mã chip, phải ra 1E 94 03 rồi mới nạp
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 -Read
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\12_demo_menu
```

Hướng dẫn đầy đủ và cách xử lý sự cố: [docs/huong-dan-su-dung.md](docs/huong-dan-su-dung.md).

## Lưu ý để không hỏng mạch

- Chỉ cấp một nguồn 5 V. Đã cắm adapter thì tháo jumper cấp nguồn trên USBasp.
- Cắm cáp ISP đúng chiều, chân 1 là MOSI.
- Rút `JP2` trước khi cắm LCD vào `J7`. Khi LCD đang cắm thì không nối gì vào `J5`.
- Chỉ nạp Flash, không ghi fuse và lock bit. Chip đang dùng fuse mặc định `LFUSE = 0xE1`, `HFUSE = 0x99`. Chọn sai nguồn xung nhịp hoặc tắt bit SPIEN thì chip không nạp ISP được nữa.
- Trong code, không đặt PB0–PB3 và PA0 làm ngõ ra vì các chân này nối thẳng với nút nhấn và biến trở. Luôn giữ PD5 (chân RW của LCD) ở mức 0.

Giải thích chi tiết: [fuse và xung clock](docs/kien-thuc/01-fuse-va-xung-clock.md) · [nạp ISP bằng USBasp](docs/kien-thuc/02-nap-isp-usbasp.md) · [lưu ý khi viết code](docs/kien-thuc/03-luu-y-phan-cung-khi-viet-code.md)

## Cấu trúc thư mục

```
├── hardware/             thiết kế KiCad, Gerber, BOM, mô hình 3D, báo cáo ERC/DRC
├── firmware/
│   ├── common/           thư viện driver dùng chung
│   ├── labs/             12 bài thực hành
│   └── tests/            chương trình kiểm tra phần cứng
├── simulation/           mạch mô phỏng Proteus và kết quả
├── tools/                script biên dịch, nạp và kiểm tra UART
└── docs/
    ├── bao-cao-cuoi-ky/  báo cáo cuối kỳ
    ├── bao-cao-tuan/     phiếu báo cáo tuần
    ├── ke-hoach/         kế hoạch đồ án
    ├── nhat-ky/          nhật ký, lỗi và cách khắc phục
    ├── do-kiem/          biên bản đo kiểm TC1–TC6
    ├── hardware/         bảng chân, danh sách linh kiện, lắp ngoại vi
    ├── kien-thuc/        ghi chép kiến thức
    ├── images/           ảnh chụp KIT
    └── huong-dan-su-dung.md
```

## Tài liệu tham khảo

1. Microchip, [ATmega16A Datasheet](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-8154-8-bit-AVR-ATmega16A_Datasheet.pdf)
2. Hitachi, [HD44780U Dot Matrix Liquid Crystal Display Controller/Driver](https://www.sparkfun.com/datasheets/LCD/HD44780.pdf)
3. NXP, [PCF8574 Remote 8-bit I/O Expander for I2C-bus](https://www.nxp.com/docs/en/data-sheet/PCF8574_PCF8574A.pdf)
4. Aosong, [AM2302/DHT22 Digital Temperature and Humidity Sensor](https://cdn-shop.adafruit.com/datasheets/Digital+humidity+and+temperature+sensor+AM2302.pdf)
5. Texas Instruments, [LM340, LM340A and LM7805 Fixed Voltage Regulators](https://www.ti.com/lit/ds/symlink/lm340.pdf)
6. [avr-libc User Manual](https://www.nongnu.org/avr-libc/user-manual/)
7. Thomas Fischl, [USBasp – USB programmer for Atmel AVR controllers](https://www.fischl.de/usbasp/)
8. [AVRDUDE](https://github.com/avrdudes/avrdude)
9. Trường Điện – Điện tử, Đại học Bách khoa Hà Nội, *Tài liệu kỹ thuật mô tả thiết kế mạch KIT phát triển cho vi điều khiển AVR*
