# Bài 10 – Bàn phím ma trận 4x4

**Mục tiêu:** Quét ma trận phím, chống dội, đếm số lần nhấn để nghiệm thu.

**Phần cứng:** Keypad: R1–R4 → PA4–PA7, C1–C3 → PA1–PA3, C4 → PB0. LCD (rút JP2).

## Hoạt động

Dòng 1 hiện phím vừa nhấn và số lần. Dòng 2 có 16 ô, ô nào hiện ký tự là phím đó đã nhận đủ 20 lần. B4 xóa bộ đếm. Mỗi lần nhấn gửi `KEY x #n` ra UART.

## Ghi chú kỹ thuật

- Mỗi lần chỉ kéo một hàng xuống 0, các hàng khác để input, nên nhấn nhiều phím cùng lúc không bị chập.
- PA0 (biến trở) không được đụng tới.
- Nếu phím ra sai vị trí thì có thể keypad đang cắm ngược. Sửa dây hoặc sửa `keymap` trong `common/keypad.c`.

## Build và nạp

```powershell
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\10_keypad
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\10_keypad
```

## Kết quả trên KIT

- Ngày thử:
- Kết quả: ☐ chạy đúng như mô tả
- Nhận xét / lỗi gặp phải:
- Minh chứng (ảnh / video):
