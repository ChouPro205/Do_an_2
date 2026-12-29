# Bài 06 – PWM – chỉnh độ sáng LED

**Mục tiêu:** Dùng Fast PWM 8 bit của Timer1, đọc ADC để điều khiển duty.

**Phần cứng:** LED7 (PD4 / OC1B), VR1 (PA0), LED 7 thanh.

## Hoạt động

Chế độ thủ công: xoay VR1 để chỉnh độ sáng LED7. B1 chuyển sang chế độ tự động: LED sáng rồi tối dần. LED 7 thanh hiện mức 0–9.

## Ghi chú kỹ thuật

- Chỉ OC1B (PD4) dùng được: OC0 = PB3 trùng nút, OC1A = PD5 là RW của LCD, OC2 = PD7 là E của LCD.
- LED tích cực mức 0 nên dùng chế độ đảo (COM1B1:0 = 11).
- Khi duty = 0 thì ngắt OC1B khỏi chân, vì ở chế độ đảo OCR1B = 0 vẫn có một xung nhỏ.
- Đang gắn còi ở PD4 thì nên tháo ra trước khi chạy bài này.

## Build và nạp

```powershell
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\06_pwm
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\06_pwm
```

## Kết quả trên KIT

- Ngày thử: 29/12/2026
- Kết quả: ☑ chạy đúng như mô tả
- Nhận xét / lỗi gặp phải: VR1 chỉnh độ sáng LED7 đúng, LED 7 thanh hiện mức 0–9, nút PB1 chuyển sang chế độ tự động sáng/tối dần đúng.
- Minh chứng (ảnh / video): 
