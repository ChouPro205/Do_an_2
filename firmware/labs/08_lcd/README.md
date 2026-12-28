# Bài 08 – LCD 16x2 HD44780

**Mục tiêu:** Khởi tạo LCD theo datasheet, ghi chuỗi, tạo ký tự riêng trong CGRAM.

**Phần cứng:** LCD 1602 I2C (SCL = PC0, SDA = PC1), **rút JP2**. Dùng LCD song song cắm J7 thì build với `-DLCD_USE_I2C=0`.

## Hoạt động

B1 chuyển giữa 4 màn hình: giới thiệu, thời gian chạy, ký tự tự tạo (♥ ☺ chuông °), chữ chạy.

## Ghi chú kỹ thuật

- RW luôn = 0, chỉ ghi, chờ bằng delay (lệnh thường 50 µs, clear/home 2 ms).
- Trình tự khởi tạo ở chế độ song song 8 bit: chờ 50 ms → gửi `0x30` ba lần → `0x38` (8 bit, 2 dòng) → `0x08` → `0x01` → `0x06` → `0x0C`.
- Địa chỉ DDRAM: dòng 1 bắt đầu từ `0x00`, dòng 2 từ `0x40`.

## Build và nạp

```powershell
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\08_lcd
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\08_lcd
```

## Kết quả trên KIT

- Ngày thử:
- Kết quả: ☐ chạy đúng như mô tả
- Nhận xét / lỗi gặp phải:
- Minh chứng (ảnh / video):
