# Bài 03 – LED 7 thanh anode chung

**Mục tiêu:** Tạo bảng mã cho LED 7 thanh, hiển thị số hex.

**Phần cứng:** D11 trên Port C (cắm JP2), B1–B4.

## Hoạt động

Đếm 0–F mỗi 0,5 s. B1 tạm dừng, B2 đổi chiều, B3 về 0. Giữ B4 để sáng lần lượt từng đoạn (dùng để kiểm tra mối hàn).

## Ghi chú kỹ thuật

- Thứ tự chân không theo a–g liền nhau: a=PC5, b=PC4, c=PC2, d=PC1, e=PC0, f=PC6, g=PC7, dp=PC3.
- Bảng mã lưu trong Flash (`PROGMEM`) để tiết kiệm RAM.
- Phải tắt JTAG, nếu không thì đoạn a, b, c, dp (PC2–PC5) không điều khiển được.

## Build và nạp

```powershell
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\03_seg7
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\03_seg7
```

## Kết quả trên KIT

- Ngày thử: 29/12/2026
- Kết quả: ☑ chạy đúng như mô tả
- Nhận xét / lỗi gặp phải: đếm 0–F, dừng, đổi chiều, về 0 và chế độ thử từng đoạn đều chạy đúng.
- Minh chứng (ảnh / video): [ảnh](../../../docs/images/bai-03-seg7.jpg)
