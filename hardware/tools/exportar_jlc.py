"""Gera os arquivos para a JLCPCB: Gerber + furos (zip), BOM e CPL (posição das peças).

Uso: python exportar_jlc.py      (saída em hardware/fabricacao/)
Atenção: a rotação de algumas peças no CPL pode precisar de ajuste na tela de prévia da JLCPCB.
"""
import csv
import os
import shutil
import subprocess
import sys
import zipfile

AQUI = os.path.dirname(os.path.abspath(__file__))
HW = os.path.dirname(AQUI)
sys.path.insert(0, AQUI)
import gerar_esquema as E  # noqa: E402

CLI = os.path.join(os.environ.get("KICAD_DIR", r"C:\Users\lelis\AppData\Local\Programs\KiCad\10.0"), "bin", "kicad-cli.exe")
PCB = os.path.join(HW, "makita-obi.kicad_pcb")
OUT = os.path.join(HW, "fabricacao")
GER = os.path.join(OUT, "gerber")

# Peças que você solda (não vão para a montagem da fábrica)
FORA_DA_MONTAGEM = {"M1", "M2", "M3", "M4", "M5", "J1", "J2", "J3", "J4"}


def cli(*args):
    subprocess.run([CLI, *args], check=True, stdout=subprocess.DEVNULL)


def main():
    shutil.rmtree(OUT, ignore_errors=True)
    os.makedirs(GER)
    camadas = "F.Cu,B.Cu,F.SilkS,B.SilkS,F.Mask,B.Mask,F.Paste,B.Paste,Edge.Cuts"
    cli("pcb", "export", "gerbers", "--layers", camadas, "--subtract-soldermask", "-o", GER + os.sep, PCB)
    cli("pcb", "export", "drill", "--format", "excellon", "--excellon-separate-th", "-o", GER + os.sep, PCB)
    with zipfile.ZipFile(os.path.join(OUT, "makita-obi-gerber.zip"), "w", zipfile.ZIP_DEFLATED) as z:
        for f in sorted(os.listdir(GER)):
            z.write(os.path.join(GER, f), f)

    # BOM no formato da JLCPCB
    grupos = {}
    for p in E.PECAS:
        if p["dnp"] or p["ref"] in FORA_DA_MONTAGEM:
            continue
        chave = (p["valor"], p["fp"].split(":")[-1], p["lcsc"])
        grupos.setdefault(chave, []).append(p["ref"])
    with open(os.path.join(OUT, "makita-obi-bom.csv"), "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["Comment", "Designator", "Footprint", "LCSC Part #"])
        for (valor, fp, lcsc), refs in sorted(grupos.items(), key=lambda kv: kv[1][0]):
            w.writerow([valor, ",".join(refs), fp, lcsc])

    # CPL (posições) no formato da JLCPCB
    pos = os.path.join(OUT, "pos-kicad.csv")
    cli("pcb", "export", "pos", "--format", "csv", "--units", "mm", "--side", "both", "--exclude-dnp", "-o", pos, PCB)
    with open(pos, encoding="utf-8") as fi, open(os.path.join(OUT, "makita-obi-cpl.csv"), "w", newline="", encoding="utf-8") as fo:
        r = csv.DictReader(fi)
        w = csv.writer(fo)
        w.writerow(["Designator", "Mid X", "Mid Y", "Layer", "Rotation"])
        for row in r:
            if row["Ref"] in FORA_DA_MONTAGEM or row["Ref"].startswith("H"):
                continue
            w.writerow([row["Ref"], row["PosX"] + "mm", row["PosY"] + "mm",
                        "Top" if row["Side"] == "top" else "Bottom", row["Rot"]])
    os.remove(pos)
    sem_codigo = sorted(r for refs in grupos.values() for r in refs
                        if not next(p for p in E.PECAS if p["ref"] == r)["lcsc"])
    print("ok:", OUT)
    print("peças ainda sem código LCSC:", ", ".join(sem_codigo) or "nenhuma")


if __name__ == "__main__":
    main()
