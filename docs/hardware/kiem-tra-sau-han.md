# Quy trình kiểm tra bo sau khi hàn

Làm theo thứ tự. Bước nào chưa đạt thì dừng lại sửa, không làm tiếp. Kết quả đo ghi vào [biên bản kiểm thử](../do-kiem/README.md).

## Bước 1 – Kiểm tra bằng mắt (chưa cấp nguồn, chưa cắm chip)

- [ ] Không có cầu thiếc giữa các chân gần nhau, nhất là đế IC 40 chân, J2, LM7805
- [ ] Mối hàn bóng, không bị hàn nguội (mối xám, rỗ)
- [ ] Đúng chiều: D1 (vạch trắng), tụ hóa C1/C2/C7 (chân âm), LED (chân ngắn là K), LED 7 thanh, dãy điện trở R3/R4 (chấm = chân chung), đế IC (khuyết chữ U)
- [ ] LM7805 đúng thứ tự IN – GND – OUT

## Bước 2 – Đo thông mạch (chưa cấp nguồn, chưa cắm chip)

| Điểm đo | Kỳ vọng |
|---|---|
| VCC – GND | Không chập. Lúc đầu có thể kêu ngắn do tụ đang nạp, sau đó tăng lên |
| Đầu vào jack DC – GND | Không chập |
| Đế IC chân 10 (VCC) và chân 30 (AVCC) – VCC | Thông |
| Đế IC chân 11, 31 – GND | Thông |
| Đế IC chân 9 – J2 chân 5 | Thông (RESET) |
| J2 chân 1/7/9 – đế IC chân 6/8/7 | Thông (MOSI/SCK/MISO) |

## Bước 3 – Cấp nguồn lần đầu (chưa cắm chip)

- [ ] Cấp adapter 9–12 V. LED nguồn D2 sáng
- [ ] Đo VCC tại đế IC chân 10: 4,75–5,25 V
- [ ] Sờ LM7805: không nóng bất thường
- [ ] Đo chân 9 (RESET): khoảng 5 V. Nhấn nút RESET thì xuống 0 V

## Bước 4 – Cắm chip, nạp lần đầu

- [ ] Rút nguồn, cắm ATmega16 đúng chiều (khuyết chữ U trùng khuyết trên đế)
- [ ] Cấp nguồn, cắm USBasp (bỏ jumper cấp nguồn của USBasp vì đã có adapter)
- [ ] `tools\flash.ps1 -Read` đọc được signature `1E 94 03`, fuse `E1 / 99`
- [ ] Nạp `firmware/tests/test_kit`

## Bước 5 – Kiểm tra từng khối bằng test_kit

- [ ] LED 7 thanh đếm 0–9 (cắm JP2)
- [ ] LED5–LED10 chạy (cắm JP1)
- [ ] Giữ B1, B2, B3: 7 thanh hiện 1, 2, 3, LED đổi kiểu
- [ ] Giữ B4, xoay VR1: 7 thanh hiện 0–9, LED thành thanh mức
- [ ] UART (nếu đã có module): nhận được dòng "KIT ATmega16 OK n", gõ ký tự thì KIT gửi lại đúng ký tự đó

Nếu một đoạn LED 7 thanh không sáng: nạp `tests/test_7seg` để thử từng đoạn, rồi kiểm tra mối hàn của điện trở tương ứng.

## Bước 6 – Đo tín hiệu (oscilloscope)

- [ ] Nạp `tests/clock_check`, đo tần số ở PD4 (JP6 chân 5). Lý thuyết 1000 Hz
- [ ] Đo sườn lên chân RESET khi nhả nút (R2·C7 = 0,1 s)
- [ ] Đo gợn nguồn VCC khi chạy demo
