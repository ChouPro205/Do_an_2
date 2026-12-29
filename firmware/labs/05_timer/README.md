# Bài 05 – Timer1 CTC – ngắt mỗi giây

**Mục tiêu:** Tính hệ số chia và giá trị so sánh để có ngắt đúng 1 Hz.

**Phần cứng:** Timer1, LED 7 thanh, LED5–LED7.

## Hoạt động

LED 7 thanh hiện hàng đơn vị giây, LED5–LED7 hiện hàng chục (nhị phân). B1 chạy/dừng, B3 về 0.

## Ghi chú kỹ thuật

- 1 MHz / 64 = 15 625 Hz → `OCR1A = 15624`.
- Dừng timer bằng cách xóa bit CS (clock source), không cần tắt ngắt.
- So thời gian với đồng hồ điện thoại sau vài phút để thấy sai số của RC nội.

## Build và nạp

```powershell
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\05_timer
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\05_timer
```

## Kết quả trên KIT

- Ngày thử: 29/12/2026
- Kết quả: ☑ chạy đúng như mô tả
- Nhận xét / lỗi gặp phải: Đếm giây, hàng chục trên LED5–LED7, nút PB1 dừng/chạy và PB3 về 0 đều đúng. Chưa đo sai số so với đồng hồ bấm giờ.
- Minh chứng (ảnh / video): 
