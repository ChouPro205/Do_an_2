# Bài 09 – ADC – vôn kế hiển thị LCD

**Mục tiêu:** Đọc ADC 10 bit, đổi ra điện áp, vẽ thanh mức bằng ký tự tự tạo.

**Phần cứng:** VR1 (PA0), LCD (rút JP2), USB-UART (tùy chọn).

## Hoạt động

Dòng 1: giá trị ADC và điện áp. Dòng 2: thanh mức 80 nấc. Mỗi 0,5 s gửi `adc=… mv=…` ra UART.

## Ghi chú kỹ thuật

- U = ADC × 5000 / 1024 (mV), tham chiếu AVCC.
- Lấy trung bình 16 lần đọc để giảm nhiễu.
- Ghi log khi xoay biến trở để kiểm tra tính đơn điệu (TC5): `python tools/serial_log.py COMx --out docs/do-kiem/logs/adc.txt`.

## Build và nạp

```powershell
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\09_adc_lcd
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\09_adc_lcd
```

## Kết quả trên KIT

- Ngày thử:
- Kết quả: ☐ chạy đúng như mô tả
- Nhận xét / lỗi gặp phải:
- Minh chứng (ảnh / video):
