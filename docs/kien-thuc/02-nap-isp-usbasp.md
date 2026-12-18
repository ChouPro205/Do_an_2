# Nạp chương trình qua ISP bằng USBasp

## ISP hoạt động thế nào

Khi chân RESET bị kéo xuống 0, ATmega16 chuyển sang chế độ nạp nối tiếp. Mạch nạp gửi lệnh qua MOSI (PB5), clock qua SCK (PB7) và đọc phản hồi ở MISO (PB6). Vì vậy ba chân này không nên nối tải mạnh. Trên KIT chúng chỉ có R3 10k kéo lên.

Điều kiện quan trọng: **tần số SCK phải nhỏ hơn 1/4 tần số clock của chip**.

| Clock chip | SCK tối đa | Tùy chọn avrdude |
|---|---|---|
| RC nội 1 MHz | < 250 kHz | `-B 32` (khoảng 30 kHz) là chắc chắn |
| Thạch anh 8 MHz | < 2 MHz | có thể bỏ `-B` |

USBasp mặc định chạy SCK khoảng 375 kHz, nhanh hơn mức cho phép khi chip chạy 1 MHz. Vì vậy script `tools/flash.ps1` luôn thêm `-B 32`. Ngoài ra chân RESET có tụ C7 10 µF làm sườn xung reset chậm, nên SCK chậm cũng giúp nạp ổn định hơn.

## Chuẩn bị trên Windows

1. Cài Arduino IDE và gói *Arduino AVR Boards*. Gói này có sẵn `avr-gcc` và `avrdude` trong `%LOCALAPPDATA%\Arduino15\packages\arduino\tools\`.
2. Cắm USBasp, dùng [Zadig](https://zadig.akeo.ie/) cài driver **libusbK** cho thiết bị "USBasp".

## Quy trình nạp an toàn

1. Chip cắm đúng chiều. **Chỉ một nguồn 5 V**: đã cắm adapter thì bỏ jumper cấp nguồn trên USBasp, và không cấp 5 V từ module USB-UART. J2 chân 2 và J8 chân 4 đều nối thẳng VCC của KIT.
2. Cáp ISP đúng chiều: chân 1 (MOSI) có dấu tam giác trên box header.
3. Đọc chip ID trước:
   ```powershell
   powershell -ExecutionPolicy Bypass -File tools\flash.ps1 -Read
   ```
   Phải thấy `Device signature = 0x1e9403`. Báo lỗi thì **dừng**, kiểm tra lại phần cứng, không nạp tiếp.
4. Nạp:
   ```powershell
   powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\01_gpio_led
   ```
   avrdude tự xóa chip (`-e`), ghi Flash và verify.

Lệnh avrdude mà script chạy:

```
avrdude -c usbasp -p m16 -B 32 -U lfuse:r:-:h -U hfuse:r:-:h      # đọc
avrdude -c usbasp -p m16 -B 32 -e -U flash:w:<file.hex>:i          # nạp Flash
```

## Nếu dùng ProGISP

- Chọn đúng **ATmega16** và **USBASP**. Bấm **RD** để đọc chip ID trước.
- Chỉ tích *Chip Erase*, *Program FLASH*, *Verify*. **Bỏ tích** *Program Fuse* và *Program Lock*.
- Không tích "Ignore Chip ID".
- Khi đổi loại chip, khung Fuse hiện giá trị mặc định của phần mềm, **không phải** fuse thật trong chip. Nếu ô Program Fuse đang tích mà bấm Auto thì fuse sẽ bị ghi đè.

## Lỗi nào không làm hỏng chip

| Tình huống | Xử lý |
|---|---|
| Code sai hoặc treo | Nạp lại bình thường (Flash chịu khoảng 10.000 lần ghi) |
| Rút cáp khi đang ghi Flash | Nạp lại |
| Lock bit đã bật | Chip Erase là mở khóa |
| `F_CPU` không khớp fuse | Delay sai, UART ra rác. Sửa `F_CPU` |
| ISP lúc được lúc không | Thường do sườn RESET chậm (C7) hoặc SCK quá nhanh. Dùng `-B 32` hoặc chậm hơn |

Thao tác **nguy hiểm**: rút cáp hoặc ngắt nguồn **khi đang ghi fuse**.
