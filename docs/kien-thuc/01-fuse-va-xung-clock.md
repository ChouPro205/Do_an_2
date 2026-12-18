# Fuse và nguồn xung clock của ATmega16

## Fuse là gì

Fuse là các bit cấu hình nằm ngoài Flash. Chúng quyết định chip chạy bằng nguồn xung nào, có bật JTAG không, có cho nạp ISP không… Chip Erase **không** xóa fuse.

Với AVR, bit fuse **= 0 nghĩa là "programmed" (bật)**, = 1 là "unprogrammed". Trong ProGISP, tích ô nghĩa là đặt bit đó về 0. Vì dễ nhầm như vậy nên luôn gõ thẳng giá trị hex, không tích từng ô.

## Giải mã giá trị fuse

### Low fuse

| Bit | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
|---|---|---|---|---|---|---|---|---|
| Tên | BODLEVEL | BODEN | SUT1 | SUT0 | CKSEL3 | CKSEL2 | CKSEL1 | CKSEL0 |
| `0xE1` (mặc định) | 1 | 1 | 1 | 0 | 0 | 0 | 0 | 1 |
| `0xFF` (thạch anh) | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |

- `0xE1`: CKSEL = 0001 → **RC nội 1 MHz**. BOD tắt.
- `0xFF`: CKSEL = 1111, SUT = 11 → **thạch anh ngoài tần số cao**, thời gian khởi động dài nhất (an toàn khi nguồn lên chậm). CKOPT = 1 nên dải tần là 3–8 MHz, khớp với thạch anh 8 MHz trên KIT.

### High fuse

| Bit | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
|---|---|---|---|---|---|---|---|---|
| Tên | OCDEN | JTAGEN | **SPIEN** | CKOPT | EESAVE | BOOTSZ1 | BOOTSZ0 | BOOTRST |
| `0x99` (mặc định) | 1 | **0** | 0 | 1 | 1 | 0 | 0 | 1 |
| `0xD9` | 1 | **1** | 0 | 1 | 1 | 0 | 0 | 1 |

- `0x99`: JTAGEN = 0 → **JTAG bật**, chiếm PC2–PC5.
- `0xD9`: chỉ khác bit JTAGEN = 1 → **tắt JTAG**.
- SPIEN (bit 5) phải **luôn = 0**. Mất SPIEN là mất luôn chế độ nạp ISP, chỉ cứu được bằng mạch nạp cao áp.

## Trạng thái hiện tại của KIT

Đọc ngày 03/12/2026: `LFUSE = 0xE1`, `HFUSE = 0x99`, tức chưa đổi fuse.

- Chip đang chạy **RC nội 1 MHz**. Thạch anh 8 MHz trên bo chưa được dùng.
- JTAG đang bật, nên mọi chương trình phải tắt JTAG bằng phần mềm ngay đầu `main()` (xem `board_init()`):

```c
uint8_t m = MCUCSR | (1 << JTD);
MCUCSR = m;     /* phải ghi JTD hai lần liên tiếp trong vòng 4 chu kỳ máy */
MCUCSR = m;
```

Nếu chưa tắt JTAG thì các đoạn a, b, c, dp của LED 7 thanh (PC5, PC4, PC2, PC3) và D2–D5 của LCD sẽ không điều khiển được.

- Code build với `F_CPU = 1000000UL`. Nếu `F_CPU` không khớp với clock thật thì `_delay_ms()` chạy sai thời gian và UART ra ký tự rác.

## Những giá trị tuyệt đối không ghi

| Sai lầm | Hậu quả |
|---|---|
| CKSEL = 0000 (External Clock) | KIT không có nguồn xung ngoài nên chip đứng, ISP không nhận nữa |
| Thạch anh tần số thấp 32 kHz / RC ngoài | Chip chạy quá chậm, ISP lỗi, phải dùng SCK rất chậm mới nạp lại được |
| SPIEN = 1 | Mất chế độ nạp ISP |
| Tích "Program Fuse" khi chỉ muốn nạp code | Ghi đè fuse bằng giá trị mặc định của phần mềm |

## Nếu muốn chuyển sang thạch anh 8 MHz

1. Nạp code thành công bằng clock nội trước.
2. Đọc lại fuse hiện tại và ghi lại giá trị.
3. Ghi `LFUSE = 0xFF`, `HFUSE = 0xD9`. Không rút cáp trong lúc ghi.
4. Đọc lại chip ID (`1E 94 03`).
5. Build lại với `-FCpu 8000000UL`.

## Cứu chip bị khóa clock

Đưa xung khoảng 1 MHz từ bên ngoài (máy phát xung, 555, hoặc chân xuất xung của một AVR khác) vào **XTAL1 (chân 13)**. Sau đó nạp với SCK chậm và ghi lại fuse đúng. Nếu vẫn không được thì phải dùng mạch nạp cao áp (HVPP).
