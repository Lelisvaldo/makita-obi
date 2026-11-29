"""Footprints e modelos 3D (VRML) dos módulos soldados na placa do Makita OBI.

Medidas ESTIMADAS (fotos e referências): conferir com paquímetro quando os módulos estiverem na mão.
Uso: python gerar_footprints.py
"""
import os

AQUI = os.path.dirname(os.path.abspath(__file__))
HW = os.path.dirname(AQUI)
PRETTY = os.path.join(HW, "MakitaOBI.pretty")
SHAPES = os.path.join(HW, "MakitaOBI.3dshapes")
ALTURA_TELA = 11.0   # mm entre a placa principal e a placa da tela (barra de pinos + soquete)


# ------------------------------------------------------------------ footprint
def fp_inicio(nome, descr, attr="smd"):
    return [f'(footprint "{nome}" (version 20240108) (generator "makita_obi") (layer "F.Cu")',
            f'  (descr "{descr}")', f'  (attr {attr})',
            '  (fp_text reference "REF**" (at 0 0) (layer "F.SilkS") hide (effects (font (size 1 1) (thickness 0.15))))',
            f'  (fp_text value "{nome}" (at 0 0) (layer "F.Fab") (effects (font (size 1 1) (thickness 0.15))))']


def pad_smd(num, x, y, d=1.8):
    return (f'  (pad "{num}" smd roundrect (at {x:.3f} {y:.3f}) (size {d} {d}) (roundrect_rratio 0.25) '
            f'(layers "F.Cu" "F.Paste" "F.Mask"))')


def pad_tht(num, x, y, d=1.8, furo=1.0, quadrado=False):
    forma = "rect" if quadrado else "circle"
    return f'  (pad "{num}" thru_hole {forma} (at {x:.3f} {y:.3f}) (size {d} {d}) (drill {furo}) (layers "*.Cu" "*.Mask"))'


def retangulo(x1, y1, x2, y2, camada, w=0.12):
    s = []
    for a, b in (((x1, y1), (x2, y1)), ((x2, y1), (x2, y2)), ((x2, y2), (x1, y2)), ((x1, y2), (x1, y1))):
        s.append(f'  (fp_line (start {a[0]:.3f} {a[1]:.3f}) (end {b[0]:.3f} {b[1]:.3f}) (stroke (width {w}) (type solid)) (layer "{camada}"))')
    return s


def texto(t, x, y, tam=0.8, camada="F.SilkS"):
    return f'  (fp_text user "{t}" (at {x:.3f} {y:.3f}) (layer "{camada}") (effects (font (size {tam} {tam}) (thickness {tam*0.15:.3f}))))'


def modelo(arquivo):
    return [f'  (model "${{KIPRJMOD}}/MakitaOBI.3dshapes/{arquivo}"',
            '    (offset (xyz 0 0 0)) (scale (xyz 1 1 1)) (rotate (xyz 0 0 0)))']


def salvar_fp(nome, linhas):
    with open(os.path.join(PRETTY, nome + ".kicad_mod"), "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(linhas + [")"]) + "\n")


# ------------------------------------------------------------------ VRML (unidades do KiCad: 1 = 2,54 mm)
class Modelo3D:
    def __init__(self):
        self.formas = []

    def caixa(self, x, y, z, sx, sy, sz, cor, brilho=0.2):
        """x, y = centro (mm, y para baixo como no KiCad); z = base; sx, sy, sz = tamanho."""
        self.formas.append(("Box", (x, -y, z + sz / 2), f"size {sx/2.54:.4f} {sy/2.54:.4f} {sz/2.54:.4f}", cor, brilho, None))

    def cilindro(self, x, y, z, r, h, cor, brilho=0.3, lados=28):
        """Cilindro em pé (eixo Z) feito de faces, porque o KiCad não lê o Cylinder do VRML."""
        import math
        pts, faces = [], []
        for k in range(lados):
            a = 2 * math.pi * k / lados
            px, py = r * math.cos(a) / 2.54, r * math.sin(a) / 2.54
            pts.append(f"{px:.4f} {py:.4f} 0")
            pts.append(f"{px:.4f} {py:.4f} {h/2.54:.4f}")
        for k in range(lados):
            a0, a1, b0, b1 = 2 * k, 2 * k + 1, 2 * ((k + 1) % lados), 2 * ((k + 1) % lados) + 1
            faces.append(f"{a0} {b0} {b1} {a1} -1")
        faces.append(" ".join(str(2 * k + 1) for k in range(lados)) + " -1")
        faces.append(" ".join(str(2 * k) for k in reversed(range(lados))) + " -1")
        geo = f"coord Coordinate {{ point [ {', '.join(pts)} ] }} coordIndex [ {' '.join(faces)} ] solid FALSE"
        self.formas.append(("IndexedFaceSet", (x, -y, z), geo, cor, brilho, None))

    def salvar(self, nome):
        out = ["#VRML V2.0 utf8"]
        for tipo, (x, y, z), geo, cor, brilho, rot in self.formas:
            r = f" rotation {rot}" if rot else ""
            out.append(f"Transform {{ translation {x/2.54:.4f} {y/2.54:.4f} {z/2.54:.4f}{r} children [ Shape {{ "
                       f"appearance Appearance {{ material Material {{ diffuseColor {cor} specularColor {brilho} {brilho} {brilho} "
                       f"shininess 0.4 }} }} geometry {tipo} {{ {geo} }} }} ] }}")
        with open(os.path.join(SHAPES, nome), "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(out) + "\n")


PRETO, AZUL, VERDE, PRATA = "0.08 0.08 0.09", "0.05 0.25 0.65", "0.05 0.45 0.2", "0.75 0.75 0.78"
OURO, BRANCO, CINZA, CHIP = "0.85 0.7 0.25", "0.92 0.92 0.88", "0.35 0.35 0.38", "0.12 0.12 0.13"
VIDRO = "0.02 0.02 0.04"


def supermini():
    w, h = 18.0, 22.52
    L = fp_inicio("ESP32-C3_SuperMini_SMD", "ESP32-C3 SuperMini soldada por cima (pontos sob os furos). USB-C em +Y. CONFERIR MEDIDAS")
    for i in range(8):
        L.append(pad_smd(i + 1, -7.62, -9.99 + i * 2.54))
        L.append(pad_smd(9 + i, 7.62, -9.99 + i * 2.54))
    L += retangulo(-w / 2, -h / 2, w / 2, h / 2, "F.SilkS") + retangulo(-w / 2 - 0.3, -h / 2 - 0.3, w / 2 + 0.3, h / 2 + 1.3, "F.CrtYd", 0.05)
    L += [texto("C3", 0, -6, 1.2), texto("USB", 0, 9.5, 0.8)] + modelo("ESP32-C3_SuperMini.wrl")
    salvar_fp("ESP32-C3_SuperMini_SMD", L)
    m = Modelo3D()
    m.caixa(0, 0, 0.2, w, h, 1.0, PRETO)
    m.caixa(0, -3.5, 1.2, 5, 5, 0.9, CHIP)
    m.caixa(0, -9.5, 1.2, 6, 2.0, 0.6, CINZA)                # antena cerâmica
    m.caixa(0, 10.2, 1.2, 8.9, 7.3, 3.2, PRATA, 0.8)          # USB-C
    for x in (-5.5, 5.5):
        m.caixa(x, 5.5, 1.2, 3, 2.5, 1.2, PRATA)              # botões BOOT/RESET
    for i in range(8):
        for x in (-7.62, 7.62):
            m.cilindro(x, -9.99 + i * 2.54, 1.15, 0.55, 0.12, OURO)
    m.salvar("ESP32-C3_SuperMini.wrl")


def tp4056():
    w, h = 17.5, 26.0
    pads = {"2": (-6.95, -11.2), "1": (6.95, -11.2), "6": (-6.95, 11.2), "4": (-2.55, 11.2), "3": (2.55, 11.2), "5": (6.95, 11.2)}
    nomes = {"1": "IN+", "2": "IN-", "3": "B+", "4": "B-", "5": "OUT+", "6": "OUT-"}
    L = fp_inicio("Modulo_TP4056", "Modulo carregador TP4056 com protecao (micro USB em -Y), soldado por cima. CONFERIR MEDIDAS")
    for n, (x, y) in pads.items():
        L.append(pad_smd(n, x, y, 2.2))
    L += retangulo(-w / 2, -h / 2, w / 2, h / 2, "F.SilkS") + retangulo(-w / 2 - 0.3, -h / 2 - 1.3, w / 2 + 0.3, h / 2 + 0.3, "F.CrtYd", 0.05)
    L += [texto("TP4056", 0, 0, 1.2)] + modelo("Modulo_TP4056.wrl")
    salvar_fp("Modulo_TP4056", L)
    m = Modelo3D()
    m.caixa(0, 0, 0.2, w, h, 1.0, AZUL)
    m.caixa(0, -11.6, 1.2, 7.5, 5.6, 2.6, PRATA, 0.8)         # micro USB
    m.caixa(0, -3.5, 1.2, 4.0, 5.0, 1.5, CHIP)                 # TP4056
    m.caixa(-3.5, 6.5, 1.2, 3.0, 3.0, 1.1, CHIP)               # DW01
    m.caixa(2.5, 6.5, 1.2, 3.0, 3.0, 1.1, CHIP)                # 8205
    for y in (-6, -3):
        m.caixa(6.0, y, 1.2, 1.6, 0.8, 0.5, "0.9 0.1 0.1" if y < -4 else "0.1 0.3 0.9")
    for x, y in pads.values():
        m.cilindro(x, y, 1.15, 0.6, 0.12, OURO)
    m.salvar("Modulo_TP4056.wrl")


def mp1584():
    w, h = 22.0, 17.0
    pads = [("3", -9.4, -6.2), ("3", -9.4, -3.8), ("4", -9.4, 3.8), ("4", -9.4, 6.2),
            ("1", 9.4, -6.2), ("1", 9.4, -3.8), ("2", 9.4, 3.8), ("2", 9.4, 6.2)]
    L = fp_inicio("Modulo_MP1584", "Modulo step-down MP1584 (IN em +X, OUT em -X), soldado por cima. CONFERIR MEDIDAS E LADOS")
    for n, x, y in pads:
        L.append(pad_smd(n, x, y, 1.9))
    L += retangulo(-w / 2, -h / 2, w / 2, h / 2, "F.SilkS") + retangulo(-w / 2 - 0.3, -h / 2 - 0.3, w / 2 + 0.3, h / 2 + 0.3, "F.CrtYd", 0.05)
    L += [texto("OUT", -6.8, 0, 0.8), texto("IN", 7.2, 0, 0.8), texto("MP1584", 0, 0, 1.0)] + modelo("Modulo_MP1584.wrl")
    salvar_fp("Modulo_MP1584", L)
    m = Modelo3D()
    m.caixa(0, 0, 0.2, w, h, 1.0, VERDE)
    m.caixa(-3.0, 2.5, 1.2, 6.0, 6.0, 3.0, CINZA)              # indutor
    m.caixa(3.5, 0, 1.2, 4.0, 5.0, 1.5, CHIP)                  # MP1584
    m.caixa(-4.0, -5.0, 1.2, 3.2, 3.2, 1.8, "0.25 0.45 0.85")  # trimpot
    m.caixa(4.0, 5.8, 1.2, 4.3, 2.6, 2.1, CHIP)                # SS34
    for _, x, y in pads:
        m.cilindro(x, y, 1.15, 0.55, 0.12, OURO)
    m.salvar("Modulo_MP1584.wrl")


def max17048():
    w, h = 25.4, 17.8
    xs = [-6.35 + 2.54 * i for i in range(6)]
    nomes = ["VIN", "GND", "SCL", "SDA", "INT", "QST"]
    L = fp_inicio("Modulo_MAX17048", "Modulo medidor MAX17048 (6 pinos em +Y), soldado por cima. CONFERIR MEDIDAS")
    for i, x in enumerate(xs):
        L.append(pad_smd(i + 1, x, 6.6, 1.7))
    L += retangulo(-w / 2, -h / 2, w / 2, h / 2, "F.SilkS") + retangulo(-w / 2 - 0.3, -h / 2 - 0.3, w / 2 + 0.3, h / 2 + 0.3, "F.CrtYd", 0.05)
    L += [texto("MAX17048", 0, 1.5, 1.0)] + modelo("Modulo_MAX17048.wrl")
    salvar_fp("Modulo_MAX17048", L)
    m = Modelo3D()
    m.caixa(0, 0, 0.2, w, h, 1.0, PRETO)
    for x in (-4.5, 4.5):
        m.caixa(x, -6.0, 1.2, 6.0, 4.5, 4.5, BRANCO)            # JST PH da bateria
    for x in (-11.0, 11.0):
        m.caixa(x, 0.5, 1.2, 3.0, 6.0, 2.9, BRANCO)             # Qwiic
    m.caixa(0, 1.0, 1.2, 2.0, 2.0, 0.8, CHIP)
    for x in xs:
        m.cilindro(x, 6.6, 1.15, 0.5, 0.12, OURO)
    m.salvar("Modulo_MAX17048.wrl")


def oled():
    w, h, H = 66.0, 34.0, ALTURA_TELA
    pinos = [(-1.25 - 2.54 * i, -15.0) for i in range(9)]
    L = fp_inicio("Modulo_OLED_Encoder", f"Modulo OLED 1,3 SH1106 + EC11 nos pinos, {H} mm acima da placa. Origem no centro do modulo. CONFERIR MEDIDAS",
                  "through_hole")
    for i, (x, y) in enumerate(pinos):
        L.append(pad_tht(i + 1, x, y, 1.7, 1.0, i == 0))
    L += retangulo(-w / 2, -h / 2, w / 2, h / 2, "F.Fab", 0.1)
    L.append(texto("VCC", pinos[0][0], -12.9, 0.8))
    L.append(texto("TELA", pinos[8][0] - 3.2, -15.0, 0.8))
    L += modelo("Modulo_OLED_Encoder.wrl")
    salvar_fp("Modulo_OLED_Encoder", L)
    m = Modelo3D()
    for x, y in pinos:
        m.caixa(x, y, -3.0, 0.64, 0.64, H + 4.5, OURO, 0.8)      # pino
        m.caixa(x, y, H - 2.5, 2.54, 2.54, 2.5, PRETO)          # plástico da barra
        m.caixa(x, y, 0.2, 2.54, 2.54, H - 2.7, PRETO)           # soquete
    m.caixa(0, 0, H, w, h, 1.6, "0.05 0.3 0.7")                  # placa azul
    m.caixa(-8.0, 1.0, H + 1.6, 35.0, 24.0, 1.5, VIDRO, 0.9)      # vidro do OLED
    m.caixa(-8.0, 1.0, H + 3.1, 29.4, 14.7, 0.05, "0.1 0.25 0.5", 0.9)  # área ativa
    m.caixa(21.0, 3.0, H + 1.6, 12.0, 12.4, 6.5, CINZA)          # corpo do EC11
    m.cilindro(21.0, 3.0, H + 8.1, 3.0, 7.0, PRATA, 0.8)         # eixo
    m.cilindro(21.0, 3.0, H + 9.5, 7.5, 13.0, "0.06 0.06 0.06", 0.6)  # botão giratório
    m.caixa(21.0, -12.5, H + 1.6, 6.0, 3.5, 3.5, PRATA)          # BACK
    m.caixa(21.0, 13.0, H + 1.6, 6.0, 3.5, 3.5, PRATA)           # CONFIRM
    m.salvar("Modulo_OLED_Encoder.wrl")


def pontos():
    L = fp_inicio("Pontos_Fio_2", "2 pontos para soldar os fios da bateria interna", "through_hole")
    L += [pad_tht(1, 0, 0, 2.2, 1.1, True), pad_tht(2, 3.5, 0, 2.2, 1.1), texto("+", 0, -2.0, 0.9), texto("-", 3.5, -2.0, 0.9)]
    L += retangulo(-1.5, -1.5, 5.0, 1.5, "F.CrtYd", 0.05)
    salvar_fp("Pontos_Fio_2", L)
    L = fp_inicio("Ponto_Fio_1", "1 ponto para soldar um fio", "through_hole")
    L += [pad_tht(1, 0, 0, 2.0, 1.0)] + retangulo(-1.3, -1.3, 1.3, 1.3, "F.CrtYd", 0.05)
    salvar_fp("Ponto_Fio_1", L)


def bateria():
    """Só para a visualização 3D: bateria BAK 900 mAh (~34 x 50 x 5 mm) presa embaixo da placa."""
    L = fp_inicio("Bateria_BAK_900mAh_3D", "Somente 3D: bateria interna embaixo da placa", "board_only exclude_from_pos_files exclude_from_bom")
    L += modelo("Bateria_BAK_900mAh.wrl")
    salvar_fp("Bateria_BAK_900mAh_3D", L)
    m = Modelo3D()
    m.caixa(0, 0, -1.6 - 5.4, 50.0, 34.0, 5.0, "0.55 0.6 0.68", 0.6)
    m.caixa(-22.0, 0, -1.6 - 5.0, 5.0, 33.0, 4.2, "0.15 0.35 0.75")
    m.salvar("Bateria_BAK_900mAh.wrl")


if __name__ == "__main__":
    os.makedirs(SHAPES, exist_ok=True)
    supermini(); tp4056(); mp1584(); max17048(); oled(); pontos(); bateria()
    print("ok:", PRETTY, SHAPES)
