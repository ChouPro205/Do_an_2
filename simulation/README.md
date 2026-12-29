# Mô phỏng trên Proteus

Một số phần không thử được trên KIT vì không có module USB-UART, còi, transistor và thiết bị đo. Các phần này được mô phỏng trên Proteus 8.

Vi điều khiển trong mô phỏng dùng đúng file `.hex` đã build cho KIT, xung nhịp đặt theo fuse của chip thật (`CKSEL = 1`, `SUT = 2`, RC nội 1 MHz). Chân nối theo [bảng chân](../docs/hardware/pinout.md).

> Kết quả ở đây là **mô phỏng**, không phải số đo trên KIT. Proteus dùng linh kiện lý tưởng nên không thể hiện nhiễu, sai số của bộ dao động RC và chất lượng mối hàn.

## Các mạch

| Thư mục | Nội dung | Kết quả (29/12/2026) | Ảnh |
|---|---|---|---|
| [khoi_nguon](khoi_nguon/) | D1 + LM7805 + 2 tụ 1000 µF, tải 100 Ω, nguồn vào 9 V / 12 V / −12 V | Ra 5,00 V / 5,00 V / 0 V | [ảnh](anh/khoi-nguon.png) |
| [bai07_uart](bai07_uart/) | Bài 07 với terminal ảo | Trả lời đúng `help`, `adc`, `btn`, `led 5`, `err` | [ảnh](anh/bai07-terminal.png) |
| [tc4_uart_10phut](tc4_uart_10phut/) | U1 chạy bài 07 ở chế độ echo, U2 gửi và so sánh dữ liệu | 600 s, 529.472 byte, 0 byte sai | [ảnh](anh/tc4-uart-10-phut.png) |
| [bai09_adc_lcd](bai09_adc_lcd/) | Bài 09, vôn kế đặt ở PA0 | ADC 0 / 256 / 512 / 768 / 1023 ở 0 / 25 / 50 / 75 / 100 %, khớp vôn kế | [ảnh](anh/bai09-adc-50.png) |
| [bai11_coi](bai11_coi/) | Còi qua transistor 2N3904, máy đếm tần số ở PD4 | PB1, PB2, PB3: 262 / 294 / 330 Hz | [ảnh](anh/bai11-coi-do-262hz.png) |
| [bai13_dht22](bai13_dht22/) | Bài 13 với mô hình DHT22 | Đọc đúng 5 mức nhiệt độ, độ ẩm, kể cả nhiệt độ âm | [ảnh](anh/bai13-dht22.png) |
| [clock_check](clock_check/) | Tần số ở PD4, điện áp chân RESET | 1000 Hz; 5,00 V khi thả, 0 V khi nhấn RESET | [ảnh](anh/clock-check.png) |

## Cách chạy

1. Mở file `.pdsprj` bằng Proteus 8, bấm nút **Play** ở góc dưới bên trái.
2. File `.hex` nằm cùng thư mục với file `.pdsprj`, không cần sửa đường dẫn. Khi đổi firmware thì build lại rồi chép file `.hex` mới vào đây.
3. Nút nhấn: bấm vào nút để nhấn, bấm vào chấm đỏ để giữ. Biến trở và DHT22: bấm mũi tên trên linh kiện để đổi giá trị.
4. Bài 07: bấm vào cửa sổ *Virtual Terminal* rồi gõ lệnh, Enter để gửi.

## Phép thử UART 10 phút

[uart_tester/main.c](tc4_uart_10phut/uart_tester/main.c) là chương trình của ATmega16 thứ hai (U2), làm việc giống [tools/uart_test.py](../tools/uart_test.py): gửi lệnh `echo`, gửi từng gói 32 byte giả ngẫu nhiên, nhận lại và so sánh. LCD hiện thời gian, số gói, số byte và số byte sai. Hết 600 s thì hiện `XONG: DAT` hoặc `KHONG DAT`.

Muốn xem độ lệch xung nhịp ảnh hưởng thế nào, đổi `CKSEL` của U1 sang thạch anh ngoài rồi đặt `CLOCK` khác 1 MHz. Khi để RC nội, Proteus bỏ qua ô `CLOCK` và luôn chạy đúng 1 MHz. Đây chỉ là cài đặt trong mô phỏng, **không** ghi fuse này vào chip thật. Kết quả chạy 60 s:

| Độ lệch xung nhịp | Tổng byte | Byte sai |
|:-:|:-:|:-:|
| −6 % | 50.016 | 2.193 |
| −4 % | 51.104 | 0 |
| −2 % | 52.096 | 0 |
| +2 % | 53.088 | 0 |
| +4 % | 53.152 | 0 |
| +6 % | 53.120 | 686 |

## Khác với bo thật

- LED 7 thanh trong mô phỏng dùng điện trở 1 kΩ theo sơ đồ. R6–R13 trên bo là 470 Ω (xem [BOM](../docs/hardware/bom.md)).
- Tải 100 Ω của khối nguồn (dòng 50 mA) là giá trị chọn để thử, không phải dòng tiêu thụ đo được của KIT.
- Ở −5,3 °C chương trình đọc −5,4 °C, có thể do mô hình DHT22 làm tròn; các mức −0,5, −10,0 và −20,0 °C đều khớp.
