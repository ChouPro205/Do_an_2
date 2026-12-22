# Phần cứng KiCad – KIT phát triển ATmega16 (SET-HUST / DA26111)

Thư mục này chứa toàn bộ thiết kế phần cứng hoàn chỉnh trên **KiCad 10.0** cho đề tài **DA26111 – Thiết kế phát triển KIT ATmega16** (Lê Hải Châu – 20233283), được dựng đối chiếu chặt chẽ từ tài liệu thiết kế chuẩn *KIT phát triển AVR (SET-HUST)* trong `Báo cáo mẫu/` và bố trí PCB giống sát với bo mạch thực tế (`docs/images/kit-mat-tren.jpg`).

## Cấu trúc thư mục

| Tệp / Thư mục | Mô tả |
|---|---|
| `kit_atmega16.kicad_pro` | Tệp dự án KiCad 10 (kèm Design Rules 2 lớp & Netclass Power/Default) |
| `kit_atmega16.kicad_sch` | Sơ đồ nguyên lý (A3, chia 9 khối chức năng rõ ràng) |
| `kit_atmega16.kicad_pcb` | Layout PCB 2 lớp (`100 × 84 mm`), phủ đồng GND mặt dưới (`B.Cu`) |
| `kit_atmega16_schematic.pdf` | Bản vẽ sơ đồ nguyên lý xuất PDF (đưa thẳng vào báo cáo) |
| `kit_atmega16_pcb_2d.pdf` | Bản vẽ mạch in 2 lớp (`F.Cu`, `B.Cu`, `F.SilkS`, `Edge.Cuts`) |
| `kit_atmega16_bom.csv` | Danh mục linh kiện (BOM) xuất trực tiếp từ schematic |
| `kit_atmega16_3d.step` | Mô hình 3D STEP (ISO-10303-21) đầy đủ linh kiện |
| `kit_atmega16_gerbers.zip` | Gói Gerber + Excellon drill sẵn sàng đặt mạch (JLCPCB / PCBWay) |
| `gerbers/` | Các lớp Gerber rời (`F_Cu`, `B_Cu`, `F_Mask`, `B_Mask`, `F_Silkscreen`, `B_Silkscreen`, `Edge_Cuts`, `.drl`) |
| `renders/` | Ảnh dựng 3D mặt trên (`pcb_3d_top.png`), mặt dưới (`pcb_3d_bottom.png`), góc phối cảnh (`pcb_3d_iso.png`) |
| `reports/` | Báo cáo kiểm tra `erc_report.json` (0 lỗi, 0 cảnh báo) và `drc_report.json` (0 lỗi, 0 cảnh báo, 0 dây chưa nối, 0 sai lệch schematic) |

## Thông số kỹ thuật PCB

- **Kích thước bo:** `100.0 × 84.0 mm`, dày `1.6 mm`, FR-4, 2 lớp (`F.Cu` + `B.Cu`).
- **Số linh kiện:** 54 linh kiện điện tử (toàn bộ chân cắm THT) + 5 lỗ cơ khí (`H1–H4` M3 nối GND 4 góc, `H5` lỗ bắt tản nhiệt `IC1 LM7805`) = **59 footprint**.
- **Quy tắc đi dây:** Đường nguồn `VIN`/`VCC` rộng `0.80 mm` (via `1.0/0.5 mm`), đường tín hiệu rộng `0.35 mm` (via `0.8/0.4 mm`), khe hở tối thiểu `0.25 mm` (nguồn `0.30 mm`), phủ đồng `GND` mặt `B.Cu` với 19 via tổng cộng.
- **Kết quả kiểm tra KiCad 10 (`kicad-cli`):**
  - **ERC:** `0` error, `0` warning (`erc_clean = true`).
  - **DRC (`--refill-zones --schematic-parity`):** `0` violation, `0` unconnected, `0` schematic parity mismatch (`drc_clean = true`).

## Lưu ý quan trọng khi đối chiếu nút nhấn PB1–PB4 với firmware

Trong quá trình đối chiếu kỹ các tài liệu trong `Báo cáo mẫu/` và bo thực tế `SET-HUST`:
- Theo **tài liệu gốc `DOAN2 Tài liệu tham khảo thiết kế mạch Kit phát triển AVR 2024-2025.pdf`** (chính là bản mạch in `SET HUST` mà bo thật của bạn sử dụng, với đúng mã linh kiện `J1..J8`, `D3..D10`, `PB1..PB5`, `H1..H4`) và báo cáo mẫu Tạ Đức Anh (mục 3.3), 4 nút nhấn `PB1, PB2, PB3, PB4` (Push Button 1–4) nối vào các chân **`PB0, PB1, PB2, PB3`** của ATmega16A. Thiết kế KiCad này bám sát sơ đồ và mạch thật đó.
- Trong khi đó, bản vẽ lại trong `BaoCaoDoAn2 - Copy.docx` (và `docs/hardware/pinout.md` / `firmware/common/board.h` hiện tại) lại ánh xạ `B1..B4` vào `PB1..PB4` và dùng `PB0` cho cột C4 của bàn phím ma trận.
- **Khuyến nghị:** Dùng đồng hồ vạn năng đo thông mạch giữa nút `PB1` trên bo thật với chân 1 (`PB0`) và chân 2 (`PB1`) của đế IC `ATmega16A` để xác nhận. Nếu bo thật nối `PB0–PB3` đúng như bản `SET HUST`, cần cập nhật lại `BTN1..BTN4` sang `PB0..PB3` trong `firmware/common/board.h` và chuyển cột C4 bàn phím sang `PB4` (`J4` chân 5).
