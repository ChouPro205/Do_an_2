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
- **Cách sửa:** luôn nạp với `-B 32` (SCK khoảng 30 kHz). Đã đưa vào `tools/flash.ps1`.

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
