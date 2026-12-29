# Bài 07 – UART – dòng lệnh với máy tính

**Mục tiêu:** Cấu hình USART, nhận bằng ngắt và bộ đệm vòng, xử lý chuỗi lệnh.

**Phần cứng:** Module USB-UART 5 V ở J8 (TXD → chân 3, RXD → chân 2, GND → chân 6).

## Hoạt động

Terminal 9600 8N1. Lệnh: `help`, `led <0-7>`, `adc`, `btn`, `err`, `echo` (ESC để thoát).

## Ghi chú kỹ thuật

- Ở 1 MHz phải bật U2X: UBRR = 12 cho sai số 0,16 %. Nếu không bật U2X thì sai số tới −7 %.
- ISR `USART_RXC` đọc `UCSRA` trước `UDR` để bắt lỗi khung/tràn, rồi đưa byte vào bộ đệm vòng 64 byte.
- Kiểm thử 10 phút (TC4): `python tools/uart_test.py COMx`.

## Build và nạp

```powershell
powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\07_uart
powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\07_uart
```

## Kết quả trên KIT

- Chưa thử trên KIT vì không có module USB-UART.
- Mô phỏng Proteus 29/12/2026: ☑ trả lời đúng `help`, `adc`, `btn`, `led 5`, `err`; chế độ `echo` chạy 600 s với 529.472 byte, 0 byte sai.
- Minh chứng: [terminal](../../../simulation/anh/bai07-terminal.png), [phép thử 10 phút](../../../simulation/anh/tc4-uart-10-phut.png), mạch trong [simulation/](../../../simulation/README.md).
