# Bài 08 – LCD 16x2 HD44780

**Mục tiêu:** Khởi tạo LCD theo datasheet, ghi chuỗi, tạo ký tự riêng trong CGRAM.

**Phần cứng:** LCD 16x2 song song cắm vào J7, **rút JP2**. Dùng LCD gắn module I2C (SCL = PC0, SDA = PC1) thì build thêm `-LcdI2C`.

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

LCD qua I2C: đã chạy đúng ngày 22/12/2026. LCD song song ở J7:

- Ngày thử: 29/12/2026
- Kết quả: ☑ chạy đúng như mô tả
- Nhận xét / lỗi gặp phải: Nội dung hiển thị đúng cả 4 màn hình. Chữ mờ, nhìn nghiêng mới rõ, nhìn thẳng không đọc được; có thể do đèn nền không được nối và độ tương phản cố định bằng `R5` (470 Ω).
- Minh chứng (ảnh / video):
