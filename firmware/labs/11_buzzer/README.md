# Bài 11 – Còi – tạo tần số bằng Timer1

**Mục tiêu:** Dùng CTC + đảo chân OC1B để tạo sóng vuông có tần số tùy ý.

**Phần cứng:** Còi qua transistor NPN ở PD4 (sơ đồ trong `docs/hardware/lap-ngoai-vi.md`), LED 7 thanh.

## Hoạt động

Giữ B1/B2/B3 thì kêu Do/Re/Mi. B4 phát thang âm Do → Do cao.

## Ghi chú kỹ thuật

- f = F_CPU / (2 · N · (1 + OCR1A)). Với Do 262 Hz thì OCR1A = 1907.
- Còi thụ động phát đúng nốt. Còi tích cực chỉ kêu một tần số cố định.

## Build và nạp

```powershell
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\11_buzzer
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\11_buzzer
```

## Kết quả trên KIT

- Chưa thử trên KIT vì không có còi và transistor.
- Mô phỏng Proteus 29/12/2026: ☑ giữ B1, B2, B3 thì tần số ở PD4 là 262, 294, 330 Hz; LED 7 thanh hiện 1, 2, 3.
- Minh chứng: [ảnh](../../../simulation/anh/bai11-coi-do-262hz.png), mạch trong [simulation/](../../../simulation/README.md).
