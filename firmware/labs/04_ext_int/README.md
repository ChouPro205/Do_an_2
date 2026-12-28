# Bài 04 – Ngắt ngoài INT2

**Mục tiêu:** Cấu hình ngắt ngoài, viết ISR, quan sát hiện tượng dội phím.

**Phần cứng:** B3 (chân PB2 = INT2), B1, LED 7 thanh, LED5–LED7.

## Hoạt động

Mỗi lần nhấn B3 thì bộ đếm tăng 1. B1 bật/tắt chống dội (dấu chấm sáng khi đang tắt chống dội). Khi tắt chống dội, một lần nhấn có thể làm bộ đếm tăng 2–3.

## Ghi chú kỹ thuật

- INT0/INT1 (PD2/PD3) trên bo chỉ nối LED, nên chọn INT2 vì trùng đúng nút B3.
- INT2 chỉ ngắt theo cạnh. `ISC2 = 0` là cạnh xuống. Muốn đổi ISC2 phải tắt INT2, đổi xong xóa cờ `INTF2` rồi mới bật lại.
- Chống dội: trong ISR tạm khóa INT2, vòng lặp chính chờ 20 ms rồi kiểm tra lại, chờ nhả nút xong mới bật lại ngắt.

## Build và nạp

```powershell
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\04_ext_int
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\04_ext_int
```

## Kết quả trên KIT

- Ngày thử:
- Kết quả: ☐ chạy đúng như mô tả
- Nhận xét / lỗi gặp phải:
- Minh chứng (ảnh / video):
