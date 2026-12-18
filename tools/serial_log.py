"""Ghi lai moi dong KIT gui qua UART vao file log, kem moc thoi gian.

Dung de luu minh chung cho bai 09 (ADC), bai 10 (keypad), demo...

    pip install pyserial
    python tools/serial_log.py COM5
    python tools/serial_log.py COM5 --out docs/do-kiem/logs/adc_xoay_bien_tro.txt

Nhan Ctrl+C de dung.
"""
import argparse
import datetime as dt
import pathlib
import sys

import serial


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("port", help="cong COM cua module USB-UART, vd COM5 hoac /dev/ttyUSB0")
    ap.add_argument("--baud", type=int, default=9600)
    ap.add_argument("--out", help="file log (mac dinh docs/do-kiem/logs/serial_<thoi gian>.txt)")
    args = ap.parse_args()

    root = pathlib.Path(__file__).resolve().parent.parent
    stamp = dt.datetime.now().strftime("%Y%m%d_%H%M%S")
    out = pathlib.Path(args.out) if args.out else root / "docs" / "do-kiem" / "logs" / f"serial_{stamp}.txt"
    out.parent.mkdir(parents=True, exist_ok=True)

    with serial.Serial(args.port, args.baud, timeout=1) as ser, out.open("w", encoding="utf-8") as f:
        f.write(f"# {args.port} {args.baud} 8N1, bat dau {dt.datetime.now().isoformat(timespec='seconds')}\n")
        print(f"Dang ghi vao {out} (Ctrl+C de dung)")
        try:
            while True:
                raw = ser.readline()
                if not raw:
                    continue
                text = raw.decode("ascii", errors="replace").rstrip("\r\n")
                line = f"{dt.datetime.now().strftime('%H:%M:%S.%f')[:-3]}  {text}"
                print(line)
                f.write(line + "\n")
                f.flush()
        except KeyboardInterrupt:
            print("\nDung ghi.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
