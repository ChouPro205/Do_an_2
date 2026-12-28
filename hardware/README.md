# Phần cứng KiCad – KIT phát triển ATmega16 (SET-HUST / DA26111)

Thư mục này chứa toàn bộ thiết kế phần cứng hoàn chỉnh trên **KiCad 10.0** cho đề tài **DA26111 – Thiết kế phát triển KIT ATmega16** (Lê Hải Châu – 20233283), được dựng đối chiếu chặt chẽ từ tài liệu thiết kế chuẩn *KIT phát triển AVR (SET-HUST)* do GVHD cung cấp và bố trí PCB giống sát với bo mạch thực tế (`docs/images/kit-mat-tren.jpg`).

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

## Lưu ý về nút nhấn PB1–PB4

Bốn nút in nhãn `PB1–PB4` trên bo nối vào chân **`PB0–PB3`** của ATmega16A, chân `PB4` để trống và dùng cho cột C4 của bàn phím 4×4. Đã bấm thử trên bo thật ngày 22/12/2026 và firmware (`firmware/common/board.h`) đã sửa theo. Chi tiết: [lỗi 05](../docs/nhat-ky/loi-va-khac-phuc.md).
