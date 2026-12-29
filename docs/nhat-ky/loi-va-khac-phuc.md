# Lỗi đã gặp và cách khắc phục

Mỗi lỗi ghi theo mẫu: hiện tượng → nguyên nhân → cách sửa → bài học. Lỗi mới thêm vào cuối file.

---

## Lỗi 01 – avrdude báo `target doesn't answer` khi thử chip của bạn khác

- **Ngày:** khoảng 03/12/2026
- **Hiện tượng:** cắm chip ATmega16 của một bạn khác vào KIT của em để thử nạp hộ thì avrdude báo `target doesn't answer`, không đọc được signature.
- **Kiểm tra:** cắm lại chip của em vào cùng KIT, cùng USBasp, cùng cáp thì đọc được `1E 94 03` và nạp bình thường. Như vậy KIT, mạch nạp và cáp đều tốt, lỗi nằm ở chip kia (có thể fuse clock đã bị đặt sai hoặc chip hỏng).
- **Kết luận:** KIT và chip của em không có lỗi. Chip của bạn được trả lại để bạn tự kiểm tra (thử SCK chậm hơn, hoặc cấp xung ngoài vào XTAL1 nếu bị khóa clock).
- **Bài học:** khi ISP không nhận, cách khoanh vùng nhanh nhất là thay lần lượt từng phần bằng phần đã biết là tốt (chip, cáp, mạch nạp, bo). Trước khi nạp luôn đọc chip ID, đọc không được thì dừng lại, không cố ghi.

## Lỗi 02 – Windows không nhận USBasp

- **Hiện tượng:** Windows không có sẵn driver cho USBasp nên avrdude không tìm thấy mạch nạp. *(bổ sung thông báo lỗi thực tế nếu còn nhớ)*
- **Nguyên nhân:** Windows không có sẵn driver cho USBasp.
- **Cách sửa:** dùng Zadig cài driver libusbK cho thiết bị "USBasp".
- **Bài học:** avrdude bản mới làm việc với USBasp qua libusb, nên chọn driver libusbK hoặc WinUSB.

## Lỗi 03 – Phải dùng SCK chậm khi nạp

- **Hiện tượng:** *(nếu có gặp, ghi lại)*
- **Nguyên nhân:** chip chạy RC nội 1 MHz, mà SCK của ISP phải nhỏ hơn F_CPU/4 = 250 kHz. Thêm vào đó, tụ C7 10 µF ở chân RESET làm sườn reset chậm.
- **Cách sửa:** luôn nạp với `-B 32` (SCK khoảng 16–30 kHz). Đã đưa vào `tools/flash.ps1`.

## Lỗi 04 – LCD 1602 I2C sáng đèn nền nhưng không hiển thị chữ

- **Ngày:** 22/12/2026
- **Hiện tượng:** sau khi lắp LCD 1602 gắn module I2C PCF8574 (`PC0=SCL`, `PC1=SDA`, rút `JP2`) và nạp `08_lcd` / `test_lcd_i2c`, đèn nền LCD sáng và nháy đúng 3 lần (xác nhận giao tiếp I2C thành công), nhưng xoay biến trở nhiều vòng màn hình vẫn trống, không hiện chữ hay hàng ô vuông.
- **Nguyên nhân:** gồm hai nguyên nhân:
  1. Trong `lcd_write_nibble()` ban đầu xuất tín hiệu `RS` và `EN=1` trong cùng một byte I2C (`t_AS = 0 ns`, không đảm bảo thời gian thiết lập địa chỉ theo datasheet HD44780).
  2. Xoay nhầm biến trở xanh đa vòng `VR1` trên bo mạch chính (dùng cho đầu vào ADC `PA0`) thay vì biến trở xanh ở mặt sau module I2C PCF8574.
- **Cách sửa:** tách `lcd_write_nibble()` thành 3 bước ghi PCF8574 (`RS/D4–D7` trước → bật `EN=1` → hạ `EN=0`), dùng `test_lcd_i2c` nháy đèn nền 3 lần để khoanh vùng bus I2C, sau đó xoay đúng biến trở trên module I2C đến khi chữ hiển thị sắc nét.
- **Bài học:** khi LCD I2C không hiện chữ, cần kiểm tra tách biệt bus I2C (nháy backlight) với độ tương phản phần cứng; biến trở tương phản nằm trên chính module I2C chứ không phải `VR1` trên KIT.

## Lỗi 05 – Lệch chân 4 nút nhấn `PB1–PB4` giữa ghi chép ban đầu và bo mạch thật

- **Ngày:** 22/12/2026
- **Hiện tượng:** khi kiểm thử `08_lcd` (mã cũ gán nút 1 là `PB1`), bấm nút in `PB1` trên bo không có tác dụng, còn bấm nút `PB2` thì mới đổi màn hình.
- **Nguyên nhân:** trên bo mạch thực tế (`SET HUST`), 4 nút nhấn in nhãn `PB1–PB4` được nối vào chân **`PB0–PB3`** (chân 1–4 của ATmega16A), không phải `PB1–PB4` như ghi chép ban đầu; chân `PB4` (chân 5) mới là chân trống.
- **Cách sửa:** sửa `BTN1..BTN4` sang `PB0..PB3` (`BTN_MASK = 0x0F`) trong `firmware/common/board.h`, dời cột C4 của bàn phím ma trận 4×4 từ `PB0` sang chân trống `PB4` (`J4` chân 5), cập nhật ngắt `INT2` (`PB2`) tương ứng nút `PB3` trong `04_ext_int`, đồng bộ `test_kit` và tài liệu `pinout.md`, `lap-ngoai-vi.md`, `README.md`. Build sạch 16/16 chương trình.
- **Bài học:** luôn kiểm chứng trực tiếp từng nút/chân trên bo thật và tập trung định nghĩa chân vào một file duy nhất (`board.h`) để sửa một chỗ đồng bộ toàn dự án.

## Lỗi 06 – Cảm biến DHT22 báo `Sai checksum!` chập chờn ở xung nhịp 1 MHz

- **Ngày:** 22/12/2026
- **Hiện tượng:** nối cảm biến DHT22 vào `PC7` (`J5` chân 8) và nạp `13_dht_lcd`, màn hình thường báo `Sai checksum!`; khi bấm `PB1` đổi màn hình thì đôi lúc đọc đúng một lần rồi lại quay về `Sai checksum!`.
- **Nguyên nhân:** MCU đang chạy RC nội `F_CPU = 1 MHz` (1 chu kỳ = 1 µs). Phiên bản driver đầu tiên dùng hàm phụ `wait_level()` kết hợp đọc bộ đếm 16 bit `TCNT1`, làm phát sinh độ trễ gọi hàm khoảng 20–25 µs cho mỗi bit. Xung mức cao ~70 µs (bit `1` của DHT22) bị hụt thời gian đo xuống sát ngưỡng phân biệt 45 µs, gây sai bit và sai checksum ngẫu nhiên.
- **Cách sửa:** viết lại vòng đọc 40 bit nội tuyến trực tiếp trong `dht_read()` (không gọi hàm con), dùng bộ đếm 8 bit `Timer2` (`TCNT2`, prescaler = 1 ở 1 MHz → 1 tick = 1 µs, đọc bằng một lệnh duy nhất) với ngưỡng `48 µs` và chu kỳ đọc `2,5 s` (lớn hơn tối thiểu `2 s` của DHT22). Nạp lại kiểm thử hiển thị nhiệt độ và độ ẩm ổn định liên tục.
- **Bài học:** với giao thức 1-Wire nhạy thời gian cỡ vài chục µs trên AVR chạy 1 MHz, tránh gọi hàm phụ và đọc thanh ghi 16 bit trong vòng lặp đọc bit; ưu tiên bộ đếm 8 bit và tuân thủ chu kỳ lấy mẫu tối thiểu của cảm biến.

## Lỗi 07 – Không biên dịch được ở chế độ LCD song song

- **Ngày:** 29/12/2026
- **Hiện tượng:** build với `LCD_USE_I2C = 0` báo `'lcd_i2c_found' undeclared`, `'lcd_bl_mask' undeclared` trong `lcd.c`.
- **Nguyên nhân:** khi thêm chế độ I2C (22/12), hai hàm `lcd_i2c_detected_addr()` và `lcd_backlight()` bị chép nhầm vào cả nhánh song song của `#if LCD_USE_I2C`. Các biến chúng dùng chỉ có ở nhánh I2C. Lúc đó chỉ build chế độ I2C nên không phát hiện ra.
- **Cách sửa:** bỏ hai hàm này khỏi nhánh song song. Chương trình `test_lcd_i2c` có file `cflags.txt` riêng để luôn build ở chế độ I2C.
- **Bài học:** code có nhiều cấu hình `#if` thì phải build thử đủ các cấu hình, không chỉ cấu hình đang dùng.

## Lỗi 08 – DHT22 báo `Khong phan hoi!` sau khi chuyển sang `J3`

- **Ngày:** 29/12/2026
- **Hiện tượng:** nối `OUT` của DHT22 vào `J3` rồi chạy `13_dht_lcd`, LCD báo `Loi doc DHT PA1` / `Khong phan hoi!`.
- **Nguyên nhân:** dây `OUT` cắm vào chân 7 (`PA6`) thay vì chân 2 (`PA1`) do đếm chân từ nhầm đầu. `J3` đếm từ phía LED nguồn `D2`, còn `J5` ngay bên dưới lại đếm từ phía `J8`.
- **Cách tìm:** viết chương trình ngắn gửi xung Start lần lượt ra `PA1`–`PA7`, `PB4`, `PC0`–`PC7` rồi đếm số lần đổi mức. Chỉ `PA6` có phản hồi với 84 lần đổi mức, đúng bằng một khung dữ liệu DHT22 đầy đủ, nên cảm biến vẫn tốt và chỉ sai chân.
- **Cách sửa:** chuyển dây `OUT` sang chân 2 của `J3`. Bài 13 chạy đúng, đọc 22,7 °C và 52,6 %.
- **Bài học:** trước khi cắm phải xác định chân 1 của từng header, không suy ra từ header bên cạnh.
- **Minh chứng:** [ảnh](../images/bai-13-dht-lcd.jpg)

## Lỗi 09 – Nhiệt độ âm làm mất chữ `C` trên LCD (bài 13)

- **Ngày:** 29/12/2026
- **Hiện tượng:** chạy mô phỏng `13_dht_lcd` trên Proteus, đặt DHT22 ở −10,0 °C thì dòng nhiệt độ dài quá 16 ký tự, chữ `C` bị đẩy ra ngoài màn hình.
- **Nguyên nhân:** hàm in số chỉ tính cho giá trị dương có 2 chữ số phần nguyên. Thêm dấu trừ hoặc độ ẩm 100,0 % thì chuỗi dài thêm 1 ký tự.
- **Cách sửa:** cho `lcd_put_x10()` luôn in đủ 5 ô, căn phải (`" 22.7"`, `"-10.5"`, `"100.0"`) và rút ngắn nhãn. Mô phỏng lại ở −20,0 đến 40,0 °C và 20,5 đến 100,0 % đều hiện đủ. Bản sửa này chưa nạp lại lên KIT.
- **Bài học:** khi in số lên LCD phải thử cả giá trị dài nhất, không chỉ giá trị gặp trong phòng.
- **Minh chứng:** [ảnh mô phỏng](../../simulation/anh/bai13-dht22.png)

---

<!--
## Lỗi NN – Tiêu đề ngắn

- **Ngày:**
- **Hiện tượng:**
- **Nguyên nhân:**
- **Cách sửa:**
- **Bài học:**
- **Minh chứng:** ảnh / log
-->
