# Lỗi đã gặp và cách khắc phục

Mỗi lỗi ghi theo mẫu: hiện tượng → nguyên nhân → cách sửa → bài học. Lỗi mới thêm vào cuối file.

---

## Lỗi 01 – avrdude không nhận chip

- **Ngày:** trước 03/12/2026
- **Hiện tượng:** avrdude báo `target doesn't answer` / không đọc được signature.
- **Nguyên nhân:** *(bổ sung: lỗi nằm ở đâu: mối hàn, đế IC, cáp ISP, nguồn…)*
- **Cách sửa:** kiểm tra lại phần cứng *(ghi cụ thể đã kiểm tra / sửa gì)*. Sau đó đọc được signature `1E 94 03`.
- **Bài học:** trước khi nạp phải đọc chip ID. Đọc không được thì dừng lại kiểm tra phần cứng theo thứ tự: nguồn 5 V → chân RESET → cáp ISP đúng chiều → mối hàn các chân MOSI/MISO/SCK.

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
