# Bài 12 – Demo tích hợp – menu trên LCD

**Mục tiêu:** Ghép tất cả driver thành một chương trình kiểm tra KIT (FR8).

**Phần cứng:** LCD cắm J7 (rút JP2), còi và USB-UART (tùy chọn).

## Hoạt động

Menu 7 mục: LED chạy, vôn kế, PWM, UART echo, bấm giờ, còi, thông tin KIT. B1/B2 di chuyển, B3 chọn, B4 thoát.

## Ghi chú kỹ thuật

- Bảng con trỏ hàm lưu trong Flash, đọc bằng `pgm_read_word`.
- PD4 dùng chung cho PWM và còi: thoát mục PWM thì gọi `pwm_stop()` rồi `buzzer_init()` để trả chân lại cho còi.
- Nhịp thời gian dùng `millis()` (Timer0), không chặn vòng lặp.

## Build và nạp

```powershell
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\12_demo_menu
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\12_demo_menu
```

## Kết quả trên KIT

- Ngày thử: 29/12/2026
- Kết quả: ☑ chạy đúng như mô tả
- Nhận xét / lỗi gặp phải: Menu 7 mục hoạt động đúng, chuyển mục và thoát bằng nút đúng. Mục 4 (UART) và mục 6 (còi) chỉ thử vào/thoát vì chưa có module USB-UART và còi. Đã rút ngắn dòng hướng dẫn lúc khởi động từ 17 xuống 16 ký tự để không bị mất chữ cuối trên LCD.
- Minh chứng (ảnh / video): [ảnh](../../../docs/images/bai-12-demo-menu.jpg)
