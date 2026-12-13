import csv
import glob
from pathlib import Path
import time
import serial

BAUD = 115200
CSV_FILE = Path.home() / "Downloads" / "data" / "dataset_drainase.csv"

def cari_port():
    ports = sorted(glob.glob("/dev/ttyUSB*") + glob.glob("/dev/ttyACM*"))
    return ports[0] if ports else None

CSV_FILE.parent.mkdir(parents=True, exist_ok=True)
need_header = not CSV_FILE.exists() or CSV_FILE.stat().st_size == 0

port = cari_port()
if not port:
    print("ERROR: Tidak ada /dev/ttyUSB* atau /dev/ttyACM* terdeteksi. Cek kabel USB / port ESP32.")
    raise SystemExit(1)

print(f"Terhubung ke {port} @ {BAUD} -> menulis real-time ke {CSV_FILE}")
print("Tekan Ctrl+C untuk berhenti merekam.")

with serial.Serial(port, BAUD, timeout=2) as ser, CSV_FILE.open("a", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    if need_header:
        w.writerow(["jarak_cm", "debit_lpm", "sampah", "label"])
        f.flush()

    while True:
        try:
            line = ser.readline().decode("utf-8", errors="ignore").strip()
            if line.startswith("CSV,"):
                p = line.split(",")[1:]
                if len(p) == 4:
                    row = [float(p[0]), float(p[1]), int(p[2]), int(p[3])]
                    w.writerow(row)
                    f.flush()
                    print("LIVE +", row, flush=True)
        except ValueError:
            pass
        except KeyboardInterrupt:
            print("\nPerekaman dihentikan.")
            break
        time.sleep(0.01)
