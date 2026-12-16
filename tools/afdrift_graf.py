#!/usr/bin/env python3
"""Tegner en graf (SVG) over afdriftstesten ud fra en CSV fra tools/log_serial.py.

Brug:  python3 tools/afdrift_graf.py data/afdrift-XXXX.csv [--skip 120] [--ud graf.svg]

Ingen ekstra biblioteker. SVG-filen åbnes i en browser. De første --skip minutter
(opvarmning) vises grå og tæller ikke med i tendenslinjen.
"""
import argparse, statistics as st, datetime as dt

def laes(sti):
    rk = []
    for l in open(sti, encoding="utf-8-sig"):
        d = l.strip().split(";")
        if len(d) >= 6 and d[0][:1].isdigit():
            rk.append((float(d[0].replace(",", ".")) / 3600, float(d[1].replace(",", ".")),
                       float(d[4].replace(",", ".")), d[5]))
        elif len(d) >= 5 and d[0][:1].isdigit():
            rk.append((float(d[0].replace(",", ".")) / 3600, float(d[1].replace(",", ".")),
                       float(d[4].replace(",", ".")), ""))
    return rk

def gns(rk, bredde):  # gennemsnit pr. bredde (timer)
    ud, b = [], {}
    for r in rk:
        b.setdefault(int(r[0] / bredde), []).append(r)
    for k in sorted(b):
        g = b[k]
        ud.append((st.mean(x[0] for x in g), st.mean(x[1] for x in g), st.mean(x[2] for x in g)))
    return ud

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("csv"); ap.add_argument("--skip", type=float, default=120)
    ap.add_argument("--ud"); a = ap.parse_args()
    rk = laes(a.csv)
    start = next((r[3] for r in rk if r[3]), "")
    t0 = dt.datetime.fromisoformat(start) - dt.timedelta(hours=rk[0][0]) if start else None
    sk = a.skip / 60
    brugt = [r for r in rk if r[0] >= sk]
    sl, ic = st.linear_regression([r[0] for r in brugt], [r[2] for r in brugt])
    res = [r[2] - (sl * r[0] + ic) for r in brugt]
    stoj = st.pstdev(res)
    G = gns(rk, 5 / 60)                      # 5-minutters gennemsnit
    W, H = 1000, 640
    x0, x1 = 80, W - 30
    tmax = max(g[0] for g in G)
    X = lambda t: x0 + t / tmax * (x1 - x0)
    def panel(y0, y1, vals, farve, enhed, titel, fmt):
        lo, hi = min(vals), max(vals)
        p = (hi - lo) * 0.15 or 0.5
        lo, hi = lo - p, hi + p
        Y = lambda v: y1 - (v - lo) / (hi - lo) * (y1 - y0)
        s = f'<text x="{x0}" y="{y0-10}" class="t">{titel}</text>'
        for i in range(5):
            v = lo + (hi - lo) * i / 4
            s += f'<line x1="{x0}" x2="{x1}" y1="{Y(v):.1f}" y2="{Y(v):.1f}" class="g"/><text x="{x0-8}" y="{Y(v)+4:.1f}" class="a" text-anchor="end">{fmt(v)}</text>'
        return s, Y
    out = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" font-family="system-ui,sans-serif">',
           '<style>.t{font-size:15px;font-weight:600;fill:#222}.a{font-size:12px;fill:#666}.g{stroke:#e3e3e3}.s{font-size:13px;fill:#222}</style>',
           f'<rect width="{W}" height="{H}" fill="#fff"/>',
           f'<text x="{x0}" y="26" font-size="19" font-weight="700" fill="#222">FeltSans afdriftstest{" – start " + start.replace("T"," ")[:16] if start else ""}</text>']
    # Panel 1: vægt
    s, Yw = panel(80, 330, [g[2] for g in G], "#7048e8", "g", "Vægt (g), 5-minutters gennemsnit", lambda v: f"{v:.1f}")
    out.append(s)
    out.append(f'<rect x="{x0}" y="80" width="{X(sk)-x0:.1f}" height="250" fill="#000" opacity=".06"/>')
    out.append(f'<text x="{x0+4}" y="95" class="a">opvarmning</text>')
    out.append('<polyline fill="none" stroke="#7048e8" stroke-width="2" points="' + " ".join(f"{X(g[0]):.1f},{Yw(g[2]):.1f}" for g in G) + '"/>')
    out.append(f'<line x1="{X(sk):.1f}" x2="{x1}" y1="{Yw(sl*sk+ic):.1f}" y2="{Yw(sl*tmax+ic):.1f}" stroke="#d9480f" stroke-width="2" stroke-dasharray="6 4"/>')
    # Panel 2: temperatur
    s, Yt = panel(395, 560, [g[1] for g in G], "#d9480f", "°C", "Temperatur (°C)", lambda v: f"{v:.1f}")
    out.append(s)
    out.append('<polyline fill="none" stroke="#d9480f" stroke-width="2" points="' + " ".join(f"{X(g[0]):.1f},{Yt(g[1]):.1f}" for g in G) + '"/>')
    # x-akse (timer + klokkeslæt)
    for h in range(0, int(tmax) + 1, 2 if tmax > 12 else 1):
        lab = f"{h} t"
        if t0:
            lab = (t0 + dt.timedelta(hours=h)).strftime("%H:%M")
        out.append(f'<text x="{X(h):.1f}" y="580" class="a" text-anchor="middle">{lab}</text>')
    d = abs(sl * 24)
    dom = "Fin" if d < 5 and stoj < 1 else ("Brugbar" if d < 15 and stoj < 3 else "For urolig")
    out.append(f'<text x="{x0}" y="610" class="s">Afdrift (efter opvarmning): <tspan font-weight="700">{sl:+.3f} g/time ≈ {sl*24:+.1f} g/døgn</tspan>   ·   støj (std): <tspan font-weight="700">{stoj:.2f} g</tspan>   ·   vurdering: <tspan font-weight="700">{dom}</tspan></text>')
    out.append(f'<text x="{x0}" y="630" class="a">Stiplet linje: tendens. En stueplante taber ca. 20–100 g/døgn (0,8–4 g/time).</text>')
    out.append('</svg>')
    ud = a.ud or a.csv.rsplit(".", 1)[0] + "-graf.svg"
    open(ud, "w", encoding="utf-8").write("\n".join(out))
    print("Skrev", ud)

main()
