# Phần cứng KIT ATmega16

Dựa trên thiết kế tham khảo KIT phát triển AVR ATmega16 (`SET HUST`) do GVHD cung cấp, toàn bộ sơ đồ nguyên lý và mạch in 2 lớp đã được vẽ hoàn chỉnh trên **KiCad 10** ([hardware/](../../hardware/)) khớp sát bo mạch thực tế đã hàn (**0 lỗi ERC, 0 lỗi DRC, 0 sai lệch schematic**), xuất đầy đủ PDF, Gerber, BOM và mô hình 3D STEP. Phần thực hành trên bo thật bao gồm: chuẩn bị linh kiện, hàn, kiểm tra từng khối và lắp thêm ngoại vi ngoài (LCD 1602 I2C, cảm biến DHT22, bàn phím 4×4, còi, USB-UART).

Bảng chân trong [pinout.md](pinout.md) được đối chiếu trực tiếp từ sơ đồ KiCad và xác minh trên bo mạch thực tế.

## Sơ đồ nguyên lý (KiCad 10)

![Sơ đồ nguyên lý KIT ATmega16 trên KiCad 10](../../hardware/renders/schematic.svg)

Xem bản PDF chất lượng cao: [kit_atmega16_schematic.pdf](../../hardware/kit_atmega16_schematic.pdf).

## Mạch in 2 lớp và mô hình 3D (KiCad 10)

| Mạch in 2 lớp (F.Cu / B.Cu phủ GND) | Mô hình 3D mặt trên |
|---|---|
| ![PCB 2D KiCad 10](../../hardware/renders/pcb_2d.svg) | ![PCB 3D mặt trên](../../hardware/renders/pcb_3d_top.png) |

| Mô hình 3D góc phối cảnh | Mô hình 3D mặt dưới |
|---|---|
| ![PCB 3D phối cảnh](../../hardware/renders/pcb_3d_iso.png) | ![PCB 3D mặt dưới](../../hardware/renders/pcb_3d_bottom.png) |

Hồ sơ chế tạo: [PDF mạch in 2D](../../hardware/kit_atmega16_pcb_2d.pdf) · [Gerber ZIP](../../hardware/kit_atmega16_gerbers.zip) · [BOM CSV](../../hardware/kit_atmega16_bom.csv) · [STEP 3D](../../hardware/kit_atmega16_3d.step) · [chi tiết KiCad](../../hardware/README.md).

## Bo thực tế sau khi hàn

![KIT sau khi hàn](../images/kit-mat-tren.jpg)

## Sơ đồ khối

```mermaid
flowchart LR
    DC["Adapter 9–12 VDC"] --> D1["D1 1N4007 chống ngược"] --> REG["LM7805 + C1, C2 1000 uF"] --> VCC(("VCC 5 V"))
    VCC --> LEDP["LED nguồn D2"]
    VCC --> MCU
    XT["Thạch anh 8 MHz + C8, C9 22 pF"] --- MCU["ATmega16A"]
    RST["R2 10k + C7 10 uF + nút PB5 RESET"] --- MCU
    ISP["J2 ISP 10 chân (USBasp)"] --- MCU
    MCU --- PA["Port A: VR1 (PA0), keypad (PA1–PA7)"]
    MCU --- PB["Port B: nút PB1–PB4 (PB0–PB3), keypad C4 (PB4), ISP (PB5–PB7)"]
    MCU --- PC["Port C: LED 7 thanh (JP2) / LCD I2C (PC0–PC1), DHT22 (PC7)"]
    MCU --- PD["Port D: LED đơn D3–D10 (JP1), UART (PD0–PD1), còi (PD4)"]
    PD --- UART["J8 đến module USB-UART đến PC"]
```

## Các khối chính

| Khối | Linh kiện | Ghi chú |
|---|---|---|
| Nguồn | `J1` (DC jack), `D1` 1N4007, `IC1` LM7805, `C1` 1000 µF/25 V, `C2` 1000 µF/16 V, `C3` 100 nF, `R1` 1k + `D2` | `D1` chống cắm ngược cực. Sụt áp qua `D1` khoảng 0,7 V và LM7805 cần đầu vào ≥ 7 V, nên dùng adapter 9–12 V |
| MCU | `IC2` ATmega16A, `C4` 100 nF (`VCC`), `C5` 100 nF (`AREF`) | `AVCC` (chân 30) nối thẳng `VCC`. `AREF` chỉ có tụ xuống `GND` |
| Clock | `XT1` 8 MHz, `C8/C9` 22 pF | Chỉ dùng khi fuse chọn thạch anh ngoài. Fuse hiện tại giữ mặc định RC nội 1 MHz (`0xE1 / 0x99`) |
| Reset | `R2` 10k kéo lên, `C7` 10 µF xuống GND, nút `PB5` (`RESET`) | `τ = R2·C7 = 0,1 s` |
| ISP | `J2` box header 10 chân | 1 MOSI, 2 VCC, 5 RESET, 7 SCK, 9 MISO, 4/6/8/10 GND |
| LED đơn | `D3–D10`, `R4` dãy 1k (`A09-102`), jumper `JP1` | Tích cực mức 0 (nối `PD0–PD7`) |
| LED 7 thanh | `D11` (`5161BS` anode chung), `R6–R13` (1k), jumper `JP2` | Tích cực mức 0, dùng chung Port C → **rút `JP2`** khi dùng LCD I2C / DHT22 |
| Nút nhấn | `PB1–PB4` nối thẳng **`PB0–PB3`** xuống GND, `R3` dãy 10k (`A09-103`) kéo lên | Nhấn = mức 0 (đã xác minh trên bo thật). Không đặt làm output |
| Biến trở | `VR1` 10k, con chạy nối thẳng `PA0`, `C6` 100 nF | Chỉ dùng làm đầu vào ADC |
| LCD 1602 | Header `J7` 16 chân (`R5` 1k tương phản) và ngoại vi **LCD 1602 I2C PCF8574** | Thực tế dùng LCD I2C nối `PC0 (SCL)`, `PC1 (SDA)` trên `J5` và `5V/0V` trên `J8` (`LCD_USE_I2C=1`); `J7` dùng khi cắm LCD 8-bit (`LCD_USE_I2C=0`) |
| Cảm biến DHT22 | Module DHT22 3 chân (`+`, `-`, `OUT`) gắn ngoài | `OUT` → `J5` chân 8 trên cùng (`PC7`), `+`/`-` → `5V/GND` |
| UART | `J8` 6 chân, `R14/R15` 100 Ω nối tiếp `TX/RX` | Chân 2 `TX`, chân 3 `RX`, chân 4 `5V`, chân 6 `0V` |
| Mở rộng | `J3` (Port-A), `J4` (Port-B), `J5` (Port-C), `J6` (Port-D) | Header 8 chân không có VCC/GND; riêng `J5` có chân 1 (`PC0`) ở dưới cùng |

## Tài liệu liên quan

- [hardware/README.md](../../hardware/README.md): thuyết minh thiết kế KiCad 10, kiểm tra ERC/DRC và danh mục file xuất
- [pinout.md](pinout.md): bảng phân bổ chân I/O đầy đủ
- [bom.md](bom.md): danh sách linh kiện
- [lap-ngoai-vi.md](lap-ngoai-vi.md): cách nối LCD I2C, cảm biến DHT22, bàn phím 4×4, còi, USB-UART
- [kiem-tra-sau-han.md](kiem-tra-sau-han.md): quy trình kiểm tra bo trước và sau khi cấp nguồn
