#!/usr/bin/env python3
"""Logger FeltSans-målinger fra USB (ESP32 tilsluttet Pi'en) til en CSV-fil.

Brug:  python3 tools/log_serial.py [--port /dev/serial/by-id/...] [--interval 10] [--ud fil.csv]

ESP32'en sender en linje i sekundet. Her tages gennemsnit over --interval sekunder
(standard 10), og der skrives én linje pr. interval med Pi'ens eget klokkeslæt.
Filen kan analyseres med tools/afdrift.py. Stop med Ctrl+C. Forbindelsen genoprettes
automatisk, hvis kablet er løst et øjeblik.
"""
import argparse, glob, os, sys, time, datetime as dt
import serial

def find_port():
    p = sorted(glob.glob("/dev/serial/by-id/*Espressif*"))
    return p[0] if p else None

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--port")
    ap.add_argument("--interval", type=int, default=10, help="sekunder pr. skrevet linje")
    ap.add_argument("--ud")
    a = ap.parse_args()
    ud = a.ud or os.path.expanduser(f"~/FeltSans/data/afdrift-{dt.datetime.now():%Y%m%d-%H%M}.csv")
    os.makedirs(os.path.dirname(ud), exist_ok=True)
    f = open(ud, "w", encoding="utf-8", buffering=1)
    start = time.time()
    f.write(f"Start;{dt.datetime.now().isoformat(timespec='seconds')}\n")
    f.write("Tid (s);Temperatur (C);Luftfugtighed (%);Lufttryk (hPa);Vaegt (g);Tidspunkt;Kalibreret\n")
    print("Skriver til", ud, flush=True)
    buf = []
    sidste = time.time()
    while True:
        port = a.port or find_port()
        try:
            if not port:
                raise serial.SerialException("ESP32 ikke fundet")
            with serial.Serial(port, 115200, timeout=2) as s:
                print("Forbundet til", port, flush=True)
                while True:
                    linje = s.readline().decode("utf-8", "ignore").strip()
                    if linje.startswith("D;"):
                        d = linje.split(";")
                        try:
                            v = [float(x) for x in d[2:6]]
                            kal = int(d[6])
                        except (ValueError, IndexError):
                            continue
                        if v[3] == v[3]:   # springer nan (HX711 svarer ikke) over
                            buf.append(v)
                    if time.time() - sidste >= a.interval:
                        sidste = time.time()
                        if buf:
                            g = [sum(c) / len(buf) for c in zip(*buf)]
                            f.write(f"{time.time()-start:.1f};{g[0]:.2f};{g[1]:.2f};{g[2]:.2f};{g[3]:.2f};"
                                    f"{dt.datetime.now().isoformat(timespec='seconds')};{kal}\n")
                            buf = []
        except (serial.SerialException, OSError) as e:
            print("Mistede forbindelsen:", e, "- prøver igen om 5 s", flush=True)
            time.sleep(5)

try:
    main()
except KeyboardInterrupt:
    print("\nStoppet.")
