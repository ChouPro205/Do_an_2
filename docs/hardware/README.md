# Phần cứng KIT ATmega16

PCB 2 lớp và sơ đồ nguyên lý tham khảo do GVHD cung cấp. Phần em làm: chuẩn bị linh kiện, hàn, kiểm tra từng khối, lắp thêm ngoại vi ngoài (LCD, bàn phím, còi, USB-UART).

Bảng chân trong [pinout.md](pinout.md) được đối chiếu từ sơ đồ này và kiểm tra lại trên bo thật.

## Sơ đồ nguyên lý (GVHD cung cấp)

![Sơ đồ nguyên lý](so-do-nguyen-ly.png)

## PCB (GVHD cung cấp)

| PCB 2 lớp | Mô hình 3D |
|---|---|
| ![PCB 2D](pcb-2d.png) | ![PCB 3D](pcb-3d.png) |

## Bo thực tế sau khi hàn

![KIT sau khi hàn](../images/kit-mat-tren.jpg)

## Sơ đồ khối

```mermaid
flowchart LR
    DC["Adapter 9–12 VDC"] --> D1["D1 1N4007<br/>chống ngược"] --> REG["LM7805<br/>+ C1, C2 1000 µF"] --> VCC(("VCC 5 V"))
    VCC --> LEDP["LED nguồn D2"]
    VCC --> MCU
    XT["Thạch anh 8 MHz<br/>C8, C9 22 pF"] --- MCU["ATmega16A"]
    RST["R2 10k + C7 10 µF<br/>nút RESET"] --- MCU
    ISP["J2 ISP 10 chân<br/>(USBasp)"] --- MCU
    MCU --- PA["Port A: VR1 (PA0)<br/>keypad (PA1–PA7)"]
    MCU --- PB["Port B: nút B1–B4<br/>ISP PB5–PB7, keypad C4 (PB0)"]
    MCU --- PC["Port C: LED 7 thanh / LCD D0–D7"]
    MCU --- PD["Port D: LED đơn, UART,<br/>LCD RS/RW/E, còi (PD4)"]
    PD --- UART["J8 → module USB-UART → PC"]
```

## Các khối chính

| Khối | Linh kiện | Ghi chú |
|---|---|---|
| Nguồn | JDC, D1 1N4007, IC1 LM7805, C1/C2 1000 µF/16 V, C3 100 nF, R1 1k + D2 | D1 chống cắm ngược cực. Sụt áp qua D1 khoảng 0,7 V và LM7805 cần đầu vào ≥ 7 V, nên dùng adapter 9–12 V |
| MCU | IC2 ATmega16A, C4 100 nF (VCC), C5 100 nF (AREF) | AVCC (chân 30) nối thẳng VCC. AREF chỉ có tụ xuống GND |
| Clock | XT1 8 MHz, C8/C9 22 pF | Chỉ dùng khi fuse chọn thạch anh. Fuse mặc định chạy RC nội 1 MHz |
| Reset | R2 10k kéo lên, C7 10 µF xuống GND, nút RESET | τ = R2·C7 = 0,1 s |
| ISP | J2 box header 10 chân | 1 MOSI, 2 VCC, 5 RESET, 7 SCK, 9 MISO, 4/6/8/10 GND |
| LED đơn | LED3–LED10, R4 dãy 1k, jumper JP1 | Tích cực mức 0 |
| LED 7 thanh | D11 anode chung, R6–R13, jumper JP2 | Tích cực mức 0, dùng chung Port C với LCD |
| Nút nhấn | B1–B4 nối thẳng PB1–PB4 xuống GND, R3 dãy 10k kéo lên | Nhấn = mức 0 |
| Biến trở | VR1 10k, con chạy nối thẳng PA0, C6 100 nF | Chỉ dùng làm đầu vào ADC |
| LCD | J7 16 chân, R5 1k cố định độ tương phản | Chân 15/16 (đèn nền) không nối |
| UART | J8 6 chân, R14/R15 100 Ω nối tiếp TX/RX | |
| Mở rộng | JP3 (Port A), JP4 (Port B), JP5 (Port C), JP6 (Port D) | Header 8 chân, không có chân VCC/GND |

## Tài liệu trong thư mục

- [pinout.md](pinout.md): bảng phân bổ chân I/O đầy đủ
- [bom.md](bom.md): danh sách linh kiện
- [lap-ngoai-vi.md](lap-ngoai-vi.md): cách nối LCD, bàn phím 4x4, còi, USB-UART
- [kiem-tra-sau-han.md](kiem-tra-sau-han.md): quy trình kiểm tra bo trước và sau khi cấp nguồn
