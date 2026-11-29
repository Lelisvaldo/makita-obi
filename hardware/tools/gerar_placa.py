"""Gera a placa do Makita OBI (v1) a partir das peças de gerar_esquema.py.

Rodar com o Python do KiCad:
  "%LOCALAPPDATA%\\Programs\\KiCad\\10.0\\bin\\python.exe" gerar_placa.py
Etapas: posiciona -> exporta DSN -> (freerouting) -> importa SES -> planos de GND -> salva.
"""
import os
import subprocess
import sys

import pcbnew

AQUI = os.path.dirname(os.path.abspath(__file__))
HW = os.path.dirname(AQUI)
sys.path.insert(0, AQUI)
import gerar_esquema as E  # noqa: E402

KICAD = os.environ.get("KICAD_DIR", r"C:\Users\lelis\AppData\Local\Programs\KiCad\10.0")
FPDIR = os.path.join(KICAD, "share", "kicad", "footprints")
SAIDA = os.path.join(HW, "makita-obi.kicad_pcb")

from layout_v1 import LARG, ALT, RAIO, FUROS, POS, CLASSE_ENERGIA, SERIGRAFIA_CIMA, SERIGRAFIA_BAIXO  # noqa: E402

OX, OY = 100.0, 100.0                                           # origem da placa na folha


def mm(v):
    return pcbnew.FromMM(v)


def ponto(x, y):
    return pcbnew.VECTOR2I(mm(OX + x), mm(OY + y))


def carregar_fp(nome):
    lib, fp = nome.split(":")
    pasta = os.path.join(HW, "MakitaOBI.pretty") if lib == "MakitaOBI" else os.path.join(FPDIR, lib + ".pretty")
    f = pcbnew.FootprintLoad(pasta, fp)
    if f is None:
        raise SystemExit(f"footprint não encontrado: {nome}")
    return f


def contorno(board):
    def seg(a, b):
        s = pcbnew.PCB_SHAPE(board)
        s.SetShape(pcbnew.SHAPE_T_SEGMENT)
        s.SetStart(ponto(*a)); s.SetEnd(ponto(*b))
        s.SetLayer(pcbnew.Edge_Cuts); s.SetWidth(mm(0.1))
        board.Add(s)

    def arco(c, ini, ang):
        s = pcbnew.PCB_SHAPE(board)
        s.SetShape(pcbnew.SHAPE_T_ARC)
        s.SetCenter(ponto(*c)); s.SetStart(ponto(*ini))
        s.SetArcAngleAndEnd(pcbnew.EDA_ANGLE(ang, pcbnew.DEGREES_T), True)
        s.SetLayer(pcbnew.Edge_Cuts); s.SetWidth(mm(0.1))
        board.Add(s)

    r, w, h = RAIO, LARG, ALT
    seg((r, 0), (w - r, 0)); seg((w, r), (w, h - r)); seg((w - r, h), (r, h)); seg((0, h - r), (0, r))
    arco((w - r, r), (w - r, 0), 90); arco((w - r, h - r), (w, h - r), 90)
    arco((r, h - r), (r, h), 90); arco((r, r), (0, r), 90)


def texto(board, t, x, y, tam=1.0, camada=pcbnew.B_SilkS, negrito=False, ang=0):
    tx = pcbnew.PCB_TEXT(board)
    tx.SetText(t)
    tx.SetPosition(ponto(x, y))
    tx.SetLayer(camada)
    tx.SetTextSize(pcbnew.VECTOR2I(mm(tam), mm(tam)))
    tx.SetTextThickness(mm(tam * (0.2 if negrito else 0.15)))
    tx.SetBold(negrito)
    if ang:
        tx.SetTextAngleDegrees(ang)
    if camada in (pcbnew.B_SilkS, pcbnew.B_Cu, pcbnew.B_Mask):
        tx.SetMirrored(True)
    board.Add(tx)


def serigrafia(board):
    for t, x, y, tam, neg in SERIGRAFIA_CIMA:
        texto(board, t, x, y, tam, pcbnew.F_SilkS, neg)
    for t, x, y, tam, neg in SERIGRAFIA_BAIXO:
        texto(board, t, x, y, tam, pcbnew.B_SilkS, neg)


def classes(board):
    board.GetDesignSettings().m_CopperEdgeClearance = mm(0.3)
    ns = board.GetDesignSettings().m_NetSettings
    padrao = ns.GetDefaultNetclass()
    padrao.SetTrackWidth(mm(0.2)); padrao.SetClearance(mm(0.15))
    padrao.SetViaDiameter(mm(0.6)); padrao.SetViaDrill(mm(0.3))
    nc = pcbnew.NETCLASS("Energia")
    nc.SetTrackWidth(mm(0.4)); nc.SetClearance(mm(0.15)); nc.SetViaDiameter(mm(0.7)); nc.SetViaDrill(mm(0.35))
    ns.SetNetclass("Energia", nc)
    for n in CLASSE_ENERGIA:
        ns.SetNetclassPatternAssignment(n, "Energia")


def montar():
    board = pcbnew.NewBoard(SAIDA)
    board.SetCopperLayerCount(2)
    classes(board)
    contorno(board)
    redes = {}

    def rede(nome):
        if nome not in redes:
            ni = pcbnew.NETINFO_ITEM(board, nome)
            board.Add(ni)
            redes[nome] = ni
        return redes[nome]

    for i, (x, y) in enumerate(FUROS):
        f = carregar_fp("MountingHole:MountingHole_2.7mm_M2.5")
        f.SetReference(f"H{i+1}")
        f.Reference().SetVisible(False)
        f.SetPosition(ponto(x, y))
        board.Add(f)

    for p in E.PECAS:
        if p["ref"] not in POS:
            raise SystemExit(f"sem posição: {p['ref']}")
        x, y, ang = POS[p["ref"]]
        f = carregar_fp(p["fp"])
        f.SetReference(p["ref"])
        f.SetValue(p["valor"])
        f.SetField("LCSC", p["lcsc"])
        f.GetField("LCSC").SetVisible(False)
        f.Reference().SetVisible(False)   # serigrafia limpa: só os nomes de função
        if p["dnp"]:
            f.SetDNP(True)
        board.Add(f)
        f.SetPosition(ponto(x, y))
        f.SetOrientationDegrees(ang)
        for pad in f.Pads():
            n = pad.GetNumber()
            if n in p["redes"] and p["redes"][n]:
                pad.SetNet(rede(p["redes"][n]))
    serigrafia(board)
    board.BuildConnectivity()
    return board


def planos_gnd(board):
    gnd = board.FindNet("GND")
    for camada in (pcbnew.F_Cu, pcbnew.B_Cu):
        z = pcbnew.ZONE(board)
        z.SetLayer(camada)
        z.SetNet(gnd)
        z.SetLocalClearance(mm(0.2))
        z.SetMinThickness(mm(0.2))
        z.SetPadConnection(pcbnew.ZONE_CONNECTION_THERMAL)
        z.SetThermalReliefGap(mm(0.25))
        z.SetThermalReliefSpokeWidth(mm(0.3))
        ol = z.Outline()
        ol.NewOutline()
        for x, y in ((0.3, 0.3), (LARG - 0.3, 0.3), (LARG - 0.3, ALT - 0.3), (0.3, ALT - 0.3)):
            ol.Append(mm(OX + x), mm(OY + y))
        board.Add(z)
    pcbnew.ZONE_FILLER(board).Fill(board.Zones())


def acabamento(board):
    for f in board.GetFootprints():
        if f.GetReference().startswith("H"):
            f.Reference().SetVisible(False)
    pcbnew.ZONE_FILLER(board).Fill(board.Zones())


def main():
    etapa = sys.argv[1] if len(sys.argv) > 1 else "tudo"
    dsn = os.path.join(HW, "makita-obi.dsn")
    ses = os.path.join(HW, "makita-obi.ses")
    if etapa in ("tudo", "posicionar"):
        board = montar()
        board.Save(SAIDA)
        print("posicionado:", SAIDA)
        if etapa == "posicionar":
            return
        pcbnew.ExportSpecctraDSN(board, dsn)
        jar = os.path.join(AQUI, "freerouting", "freerouting-2.1.0.jar")
        java = os.environ.get("JAVA", "java")
        print("roteando (freerouting)...", flush=True)
        subprocess.run([java, "-jar", jar, "-de", dsn, "-do", ses, "-mp", "30", "--gui.enabled=false"], check=True)
        board = pcbnew.LoadBoard(SAIDA)
        pcbnew.ImportSpecctraSES(board, ses)
        planos_gnd(board)
        acabamento(board)
        board.Save(SAIDA)
        print("roteado:", SAIDA)
    if etapa == "acabamento":
        board = pcbnew.LoadBoard(SAIDA)
        acabamento(board)
        board.Save(SAIDA)
        print("acabamento:", SAIDA)


if __name__ == "__main__":
    main()
