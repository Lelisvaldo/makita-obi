"""Mede um STL binário: caixa envolvente e cortes horizontais em SVG.

Uso: python medir_stl.py arquivo.stl saida.svg [z1 z2 ...]
"""
import struct
import sys


def ler(caminho):
    with open(caminho, "rb") as f:
        f.read(80)
        n = struct.unpack("<I", f.read(4))[0]
        tris = []
        for _ in range(n):
            d = struct.unpack("<12fH", f.read(50))
            tris.append((d[3:6], d[6:9], d[9:12]))
    return tris


def corte(tris, z):
    segs = []
    for t in tris:
        pts = []
        for a, b in ((t[0], t[1]), (t[1], t[2]), (t[2], t[0])):
            if (a[2] - z) * (b[2] - z) < 0:
                k = (z - a[2]) / (b[2] - a[2])
                pts.append((a[0] + k * (b[0] - a[0]), a[1] + k * (b[1] - a[1])))
        if len(pts) == 2:
            segs.append(pts)
    return segs


def main():
    tris = ler(sys.argv[1])
    xs = [v[0] for t in tris for v in t]
    ys = [v[1] for t in tris for v in t]
    zs = [v[2] for t in tris for v in t]
    bb = (min(xs), max(xs), min(ys), max(ys), min(zs), max(zs))
    print(f"triângulos: {len(tris)}")
    print(f"X {bb[0]:.2f} .. {bb[1]:.2f}  ({bb[1]-bb[0]:.2f} mm)")
    print(f"Y {bb[2]:.2f} .. {bb[3]:.2f}  ({bb[3]-bb[2]:.2f} mm)")
    print(f"Z {bb[4]:.2f} .. {bb[5]:.2f}  ({bb[5]-bb[4]:.2f} mm)")
    alturas = [float(z) for z in sys.argv[3:]] or [bb[4] + (bb[5] - bb[4]) * f for f in (0.05, 0.25, 0.5, 0.75, 0.95)]
    esc, m = 6, 10
    w, h = (bb[1] - bb[0]) * esc + 2 * m, (bb[3] - bb[2]) * esc + 2 * m
    partes = []
    for i, z in enumerate(alturas):
        oy = i * (h + 30)
        partes.append(f'<text x="{m}" y="{oy+14}" font-size="14">z = {z:.2f} mm</text>')
        # grade de 5 mm
        g = 0
        while bb[0] + g <= bb[1]:
            x = m + g * esc
            partes.append(f'<line x1="{x}" y1="{oy+20}" x2="{x}" y2="{oy+20+h-2*m+20}" stroke="#ddd"/>')
            if g % 10 == 0:
                partes.append(f'<text x="{x+1}" y="{oy+30}" font-size="9" fill="#999">{g}</text>')
            g += 5
        g = 0
        while bb[2] + g <= bb[3]:
            y = oy + 20 + m + (bb[3] - bb[2] - g) * esc
            partes.append(f'<line x1="{m}" y1="{y}" x2="{w-m}" y2="{y}" stroke="#ddd"/>')
            if g % 10 == 0:
                partes.append(f'<text x="1" y="{y}" font-size="9" fill="#999">{g}</text>')
            g += 5
        for (a, b) in corte(tris, z):
            x1, y1 = m + (a[0] - bb[0]) * esc, oy + 20 + m + (bb[3] - a[1]) * esc
            x2, y2 = m + (b[0] - bb[0]) * esc, oy + 20 + m + (bb[3] - b[1]) * esc
            partes.append(f'<line x1="{x1:.1f}" y1="{y1:.1f}" x2="{x2:.1f}" y2="{y2:.1f}" stroke="#c00" stroke-width="1.2"/>')
    total = len(alturas) * (h + 30)
    with open(sys.argv[2], "w", encoding="utf-8") as f:
        f.write(f'<svg xmlns="http://www.w3.org/2000/svg" width="{w:.0f}" height="{total+20:.0f}" style="background:#fff">'
                + "".join(partes) + "</svg>")


if __name__ == "__main__":
    main()
