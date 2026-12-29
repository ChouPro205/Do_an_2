# Bài 01 – GPIO output – LED chạy

**Mục tiêu:** Làm quen với thanh ghi `DDRx` / `PORTx`, hiểu LED tích cực mức 0.

**Phần cứng:** LED5–LED10 (PD2–PD7), cắm JP1.

## Hoạt động

LED chạy lần lượt qua 4 hiệu ứng: chạy đơn, chạy qua lại, lấp đầy rồi xóa dần, nháy xen kẽ. LED8 luôn sáng vì PD5 là RW của LCD, phải luôn giữ mức 0 (xem `board.h`).

## Ghi chú kỹ thuật

- `DDRD |= 0xFC`: đặt PD2–PD7 làm output.
- LED nối VCC → R 1k → LED → chân, nên ghi 0 thì LED sáng. `led_write()` tự đảo bit để code viết theo kiểu 1 = sáng.

## Build và nạp

```powershell
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\01_gpio_led
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\01_gpio_led
```

## Kết quả trên KIT

- Ngày thử: 29/12/2026
- Kết quả: ☑ chạy đúng như mô tả
- Nhận xét / lỗi gặp phải: bốn hiệu ứng chạy đúng, LED8 luôn sáng như thiết kế.
- Minh chứng (ảnh / video): [ảnh](../../../docs/images/bai-01-gpio-led.jpg)
