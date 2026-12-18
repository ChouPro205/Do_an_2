"""Kiem tra do on dinh UART (tieu chi TC4): gui/nhan lien tuc, dem loi.

KIT phai dang chay bai 07_uart. Script gui lenh "echo" de KIT vao che do
phan hoi thuan, sau do gui tung goi du lieu ngau nhien va so sanh voi
du lieu KIT tra ve. Het thoi gian thi gui ESC de thoat che do echo.

    pip install pyserial
    python tools/uart_test.py COM5                 # mac dinh 600 s = 10 phut
    python tools/uart_test.py COM5 --seconds 60

Ket qua in ra man hinh va luu vao docs/do-kiem/logs/uart_test_<thoi gian>.txt
"""
import argparse
import datetime as dt
import pathlib
import random
import string
import sys
import time

import serial

ALPHABET = (string.ascii_letters + string.digits + " .,:;-_=+*/()[]").encode()


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("port")
    ap.add_argument("--baud", type=int, default=9600)
    ap.add_argument("--seconds", type=int, default=600)
    ap.add_argument("--chunk", type=int, default=32, help="so byte moi goi")
    args = ap.parse_args()

    root = pathlib.Path(__file__).resolve().parent.parent
    stamp = dt.datetime.now().strftime("%Y%m%d_%H%M%S")
    out = root / "docs" / "do-kiem" / "logs" / f"uart_test_{stamp}.txt"
    out.parent.mkdir(parents=True, exist_ok=True)

    sent = bad_bytes = bad_packets = timeouts = packets = 0
    with serial.Serial(args.port, args.baud, timeout=2) as ser:
        ser.reset_input_buffer()
        ser.write(b"\recho\r")
        time.sleep(0.5)
        banner = ser.read(ser.in_waiting or 1)
        if b"ECHO MODE" not in banner:
            print("Canh bao: khong thay 'ECHO MODE' tu KIT. KIT co dang chay bai 07_uart khong?")
        ser.reset_input_buffer()

        t0 = time.monotonic()
        last_print = t0
        while time.monotonic() - t0 < args.seconds:
            data = bytes(random.choice(ALPHABET) for _ in range(args.chunk))
            ser.write(data)
            back = ser.read(len(data))
            packets += 1
            sent += len(data)
            if len(back) < len(data):
                timeouts += 1
                bad_packets += 1
                bad_bytes += len(data) - len(back)
                ser.reset_input_buffer()
            elif back != data:
                bad_packets += 1
                bad_bytes += sum(1 for a, b in zip(data, back) if a != b)

            now = time.monotonic()
            if now - last_print >= 10:
                last_print = now
                print(f"{now - t0:6.0f} s  goi={packets}  byte={sent}  goi_loi={bad_packets}")

        ser.write(b"\x1b")
        elapsed = time.monotonic() - t0

    report = (
        f"UART test {args.port} {args.baud} 8N1\n"
        f"Bat dau      : {stamp}\n"
        f"Thoi gian    : {elapsed:.0f} s\n"
        f"So goi       : {packets} (moi goi {args.chunk} byte)\n"
        f"Tong byte    : {sent}\n"
        f"Goi loi      : {bad_packets}\n"
        f"Byte sai/mat : {bad_bytes}\n"
        f"Goi het gio  : {timeouts}\n"
        f"Ket qua      : {'DAT' if bad_packets == 0 else 'KHONG DAT'}\n"
    )
    print("\n" + report)
    out.write_text(report, encoding="utf-8")
    print(f"Da luu {out}")
    return 0 if bad_packets == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
