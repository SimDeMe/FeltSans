#!/usr/bin/env python3
"""Analyserer en CSV-fil fra FeltSans (Eksportér CSV) til afdriftstesten.

Brug:  python3 tools/afdrift.py ~/Downloads/feltsans.csv [--skip 30]

--skip = antal minutter i starten, der springes over (cellen og HX711
skal varme op; standard 30).
"""
import argparse, statistics as st, sys

def laes(sti):
    rk = []
    with open(sti, encoding="utf-8-sig") as f:
        for linje in f:
            d = linje.strip().split(";")
            if len(d) < 5:
                continue
            try:
                rk.append([float(x.replace(",", ".")) for x in d[:5]])
            except ValueError:
                continue   # overskrifter
    return rk   # [tid_s, temp, fugt, tryk, vaegt]

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("csv")
    ap.add_argument("--skip", type=float, default=30, help="minutter, der springes over i starten")
    a = ap.parse_args()
    rk = laes(a.csv)
    if len(rk) < 20:
        sys.exit("For få målinger (færre end 20). Lad testen køre længere.")
    t_all = rk[-1][0] - rk[0][0]
    rk = [r for r in rk if r[0] >= a.skip * 60]
    if len(rk) < 20:
        sys.exit(f"For få målinger efter de første {a.skip:g} min. Brug --skip 0 eller lad testen køre længere.")
    t = [r[0] / 3600 for r in rk]            # timer
    w = [r[4] for r in rk]
    T = [r[1] for r in rk]
    sl, ic = st.linear_regression(t, w)       # gram pr. time
    res = [wi - (sl * ti + ic) for ti, wi in zip(t, w)]
    stoj = st.pstdev(res)
    pp = max(res) - min(res)
    varig = t[-1] - t[0]
    print(f"Målinger brugt:      {len(rk)} (springer de første {a.skip:g} min over)")
    print(f"Varighed:            {varig:.1f} timer (hele filen: {t_all/3600:.1f} timer)")
    print(f"Vægt start → slut:   {w[0]:.2f} g → {w[-1]:.2f} g")
    print(f"Afdrift (tendens):   {sl:+.3f} g/time  ≈ {sl*24:+.1f} g/døgn")
    print(f"Støj (std):          {stoj:.2f} g   (top til top: {pp:.2f} g)")
    if st.pstdev(T) > 0.05:
        c = st.correlation(T, w)
        ts, _ = st.linear_regression(T, w)
        print(f"Temperatur:          {min(T):.1f}–{max(T):.1f} °C, korrelation med vægt {c:+.2f}, {ts:+.2f} g/°C")
    print()
    # Til sammenligning: en stueplante taber ca. 20–100 g/døgn (0,8–4 g/time)
    d = abs(sl * 24)
    if d < 5 and stoj < 1:
        print("Vurdering: Fin. Afdriften er langt under en plantes vandtab, og støjen er lav. HX711 er nok.")
    elif d < 15 and stoj < 3:
        print("Vurdering: Brugbar. Afdriften er et par gram pr. døgn; den kan trækkes fra eller ses ud fra et kontrolforsøg.")
    else:
        print("Vurdering: For urolig til små vandtab. Tjek montering, træk og temperatur, og overvej NAU7802 (se docs/plan.md).")

main()
