# Bài 02 – GPIO input – nút nhấn, chống dội

**Mục tiêu:** Đọc `PINx`, xử lý dội phím bằng lấy mẫu định kỳ.

**Phần cứng:** B1–B4 (chân PB0–PB3), LED5–LED7, LED 7 thanh (cắm JP2).

## Hoạt động

B1/B2/B3 bật tắt LED5/LED6/LED7, B4 tắt hết. LED 7 thanh hiện số lần nhấn.

## Ghi chú kỹ thuật

- Nút nối thẳng GND, có R3 10k kéo lên, nên nhấn = 0. **Chân PB0–PB3 không bao giờ được đặt output.**
- `btn_poll()` gọi mỗi 10 ms. Chỉ nhận trạng thái mới khi hai lần lấy mẫu liên tiếp giống nhau, rồi trả về các nút vừa nhấn (cạnh xuống).

## Build và nạp

```powershell
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\02_button
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\02_button
```

## Kết quả trên KIT

- Ngày thử: 29/12/2026
- Kết quả: ☑ chạy đúng như mô tả
- Nhận xét / lỗi gặp phải: nút bật tắt đúng LED tương ứng, LED 7 thanh đếm số lần nhấn, dấu chấm sáng khi đếm từ 10 trở lên.
- Minh chứng (ảnh / video): [ảnh](../../../docs/images/bai-02-button.jpg)
