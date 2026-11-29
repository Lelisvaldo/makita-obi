"""Gera o esquema do Makita OBI (placa v1) no formato do KiCad.

Cada pino recebe um rótulo com o nome da sua rede, então o esquema é a lista
de ligações abaixo. Rode:  python gerar_esquema.py ../makita-obi.kicad_sch
"""
import sys
import uuid as _uuid
from sexp import Q, dump
from biblioteca import carregar, embutido

PROJETO = "makita-obi"
_ns = _uuid.UUID("5a1e0b1e-0000-4000-8000-00000000cafe")


def uid(*partes):
    return Q(str(_uuid.uuid5(_ns, "/".join(map(str, partes)))))


RAIZ = uid("raiz")

# ---------------------------------------------------------------- símbolos próprios
def simbolo_caixa(nome, esquerda, direita, largura=15.24, ref="U", tipo_por_nome=None):
    """Símbolo retangular: listas de (numero, nome) à esquerda e à direita."""
    tipo_por_nome = tipo_por_nome or {}
    n = max(len(esquerda), len(direita))
    alto = (n + 1) * 2.54
    topo = alto / 2
    corpo = ["rectangle", ["start", -largura / 2, topo], ["end", largura / 2, -topo],
             ["stroke", ["width", 0.254], ["type", "default"]], ["fill", ["type", "background"]]]
    pinos = []

    def pin(num, nm, x, y, ang):
        t = tipo_por_nome.get(nm, "passive")
        pinos.append(["pin", t, "line", ["at", x, y, ang], ["length", 2.54],
                      ["name", Q(nm), ["effects", ["font", ["size", 1.27, 1.27]]]],
                      ["number", Q(str(num)), ["effects", ["font", ["size", 1.27, 1.27]]]]])

    for i, (num, nm) in enumerate(esquerda):
        pin(num, nm, -largura / 2 - 2.54, topo - 2.54 * (i + 1), 0)
    for i, (num, nm) in enumerate(direita):
        pin(num, nm, largura / 2 + 2.54, topo - 2.54 * (i + 1), 180)

    def prop(k, v, y, hide=False):
        e = ["effects", ["font", ["size", 1.27, 1.27]]]
        if hide:
            e.append(["hide", "yes"])
        return ["property", Q(k), Q(v), ["at", 0, y, 0], e]

    return ["symbol", Q("MakitaOBI:" + nome),
            ["pin_names", ["offset", 1.016]], ["exclude_from_sim", "no"], ["in_bom", "yes"], ["on_board", "yes"],
            prop("Reference", ref, topo + 1.27), prop("Value", nome, -topo - 1.27),
            prop("Footprint", "", -topo - 3.81, True), prop("Datasheet", "", -topo - 6.35, True),
            ["symbol", Q(nome + "_0_1"), corpo],
            ["symbol", Q(nome + "_1_1")] + pinos]


PROPRIOS = {
    "MakitaOBI:ESP32-C3_SuperMini": simbolo_caixa(
        "ESP32-C3_SuperMini",
        [(1, "GPIO0"), (2, "GPIO1"), (3, "GPIO2"), (4, "GPIO3"), (5, "GPIO4"), (6, "3V3"), (7, "GND"), (8, "5V")],
        [(9, "GPIO21"), (10, "GPIO20"), (11, "GPIO10"), (12, "GPIO9"), (13, "GPIO8"), (14, "GPIO7"), (15, "GPIO6"), (16, "GPIO5")],
        largura=17.78, ref="M", tipo_por_nome={"3V3": "power_out", "GND": "power_in"}),
    "MakitaOBI:OLED_SH1106_Encoder": simbolo_caixa(
        "OLED_SH1106_Encoder",
        [(1, "VCC"), (2, "GND"), (3, "BAK"), (4, "TRB"), (5, "TRA"), (6, "PSH"), (7, "SCL"), (8, "SDA"), (9, "CON")],
        [], largura=17.78, ref="M"),
    "MakitaOBI:Makita_LXT": simbolo_caixa(
        "Makita_LXT", [(1, "B+"), (2, "DATA"), (3, "ENABLE"), (4, "B-")], [], largura=12.7, ref="J"),
    "MakitaOBI:MAX17048": simbolo_caixa(
        "MAX17048",
        [(3, "VDD"), (2, "CELL"), (1, "CTG"), (6, "QSTRT"), (4, "GND"), (9, "EP")],
        [(8, "SDA"), (7, "SCL"), (5, "~{ALRT}")],
        largura=12.7, ref="U", tipo_por_nome={"VDD": "power_in", "GND": "power_in"}),
    "MakitaOBI:FS8205A": simbolo_caixa(
        "FS8205A", [(2, "S1"), (3, "G1"), (1, "D")], [(5, "S2"), (4, "G2"), (6, "D")], largura=10.16, ref="Q"),
}


def carregar_sym(lib_id):
    if lib_id in PROPRIOS:
        s = PROPRIOS[lib_id]
        from biblioteca import _pinos
        return {"lib_id": lib_id, "sexp": s, "pinos": _pinos(s)}
    return carregar(lib_id)


# ---------------------------------------------------------------- peças
FP = {
    "R0603": "Resistor_SMD:R_0603_1608Metric",
    "C0603": "Capacitor_SMD:C_0603_1608Metric",
    "C0805": "Capacitor_SMD:C_0805_2012Metric",
    "C1206": "Capacitor_SMD:C_1206_3216Metric",
    "LED0603": "LED_SMD:LED_0603_1608Metric",
    "SMA": "Diode_SMD:D_SMA",
    "SOD323": "Diode_SMD:D_SOD-323",
    "SOT23": "Package_TO_SOT_SMD:SOT-23",
    "SOT236": "Package_TO_SOT_SMD:SOT-23-6",
    "TSOT236": "Package_TO_SOT_SMD:TSOT-23-6",
}

PECAS = []
X0, Y0 = 0, 0


def bloco(x, y):
    global X0, Y0
    X0, Y0 = x, y


def P(ref, lib, valor, fp, lcsc, dx, dy, redes, dnp=False, obs=""):
    """redes: {numero_do_pino: rede ou None (sem ligação)}"""
    PECAS.append(dict(ref=ref, lib=lib, valor=valor, fp=FP.get(fp, fp), lcsc=lcsc,
                      x=X0 + dx, y=Y0 + dy, redes=redes, dnp=dnp, obs=obs))


def R(ref, valor, lcsc, dx, dy, a, b, dnp=False):
    P(ref, "Device:R", valor, "R0603", lcsc, dx, dy, {"1": a, "2": b}, dnp)


def C(ref, valor, lcsc, dx, dy, a, b, fp="C0603"):
    P(ref, "Device:C", valor, fp, lcsc, dx, dy, {"1": a, "2": b})


TEXTOS = []


def T(txt, dx, dy, tam=2.0):
    TEXTOS.append((txt, X0 + dx, Y0 + dy, tam))


import pecas_v1  # noqa: E402
for _k, (_n, _e, _d, _w, _r) in pecas_v1.SIMBOLOS_MODULOS.items():
    PROPRIOS[_k] = simbolo_caixa(_n, _e, _d, largura=_w, ref=_r)
pecas_v1.montar(P, R, C, T, bloco)


# ---------------------------------------------------------------- montagem do arquivo
def rot_label(ang_pino):
    # direção do texto do rótulo: para fora do símbolo
    return {0: 180, 180: 0, 90: 270, 270: 90}[ang_pino]


def gerar(destino):
    libs, usados = [], []
    simbolos, rotulos, ncs = [], [], []
    redes_pinos = {}
    cache = {}
    for p in PECAS:
        if p["lib"] not in cache:
            cache[p["lib"]] = carregar_sym(p["lib"])
            libs.append(PROPRIOS[p["lib"]] if p["lib"] in PROPRIOS else embutido(p["lib"]))
        s = cache[p["lib"]]
        nums = {pi["num"] for pi in s["pinos"]}
        faltam = nums - set(p["redes"])
        if faltam:
            raise SystemExit(f"{p['ref']}: pinos sem definição {sorted(faltam)}")
        props = [("Reference", p["ref"], 0, -2.54, False), ("Value", p["valor"], 0, 2.54, False),
                 ("Footprint", p["fp"], 0, 5.08, True), ("Datasheet", "", 0, 7.62, True),
                 ("LCSC", p["lcsc"], 0, 10.16, True)]
        corpo = ["symbol", ["lib_id", Q(p["lib"])], ["at", p["x"], p["y"], 0], ["unit", 1],
                 ["exclude_from_sim", "no"], ["in_bom", "yes"], ["on_board", "yes"],
                 ["dnp", "yes" if p["dnp"] else "no"], ["uuid", uid(p["ref"])]]
        alturas = [pi["y"] for pi in s["pinos"]] or [0]
        topo, base = max(alturas), min(alturas)
        vertical = len(s["pinos"]) == 2 and all(abs(pi["x"]) < 0.01 for pi in s["pinos"])
        for k, v, dx, dy, hide in props:
            e = ["effects", ["font", ["size", 1.27, 1.27]]]
            if vertical:
                xx, yy = p["x"] + 2.54, p["y"] + {"Reference": -1.27, "Value": 1.27}.get(k, 0)
                e.append(["justify", "left"])
            else:
                xx = p["x"] + 6.35 if k == "Reference" else p["x"]
                yy = p["y"] - topo - 3.81 if k == "Reference" else p["y"] - base + 3.81 + (dy - 2.54)
            if hide:
                e.append(["hide", "yes"])
            corpo.append(["property", Q(k), Q(v), ["at", xx, yy, 0], e])
        for pi in s["pinos"]:
            corpo.append(["pin", Q(pi["num"]), ["uuid", uid(p["ref"], "pin", pi["num"])]])
        corpo.append(["instances", ["project", Q(PROJETO),
                                    ["path", Q("/" + RAIZ), ["reference", Q(p["ref"])], ["unit", 1]]]])
        simbolos.append(corpo)
        for pi in s["pinos"]:
            x, y = round(p["x"] + pi["x"], 4), round(p["y"] - pi["y"], 4)
            rede = p["redes"][pi["num"]]
            if rede is None:
                ncs.append(["no_connect", ["at", x, y], ["uuid", uid(p["ref"], "nc", pi["num"])]])
                continue
            redes_pinos.setdefault(rede, []).append((p["ref"], pi["num"], pi["tipo"]))
            a = rot_label(pi["ang"])
            just = "left" if a in (0, 90) else "right"
            rotulos.append(["label", Q(rede), ["at", x, y, a],
                            ["effects", ["font", ["size", 1.0, 1.0]], ["justify", just, "bottom"]],
                            ["uuid", uid(p["ref"], "lbl", pi["num"])]])
    # PWR_FLAG nas redes com entrada de energia e sem fonte declarada
    flag = carregar("power:PWR_FLAG")
    libs.append(embutido("power:PWR_FLAG"))
    fx, fy, n = 25.4, 248.92, 0
    for rede, pinos in sorted(redes_pinos.items()):
        tipos = {t for _, _, t in pinos}
        if "power_in" in tipos and "power_out" not in tipos:
            n += 1
            ref = f"#FLG{n:02d}"
            x, y = fx + (n - 1) * 20.32, fy
            simbolos.append(["symbol", ["lib_id", Q("power:PWR_FLAG")], ["at", x, y, 0], ["unit", 1],
                             ["exclude_from_sim", "no"], ["in_bom", "yes"], ["on_board", "yes"], ["dnp", "no"],
                             ["uuid", uid(ref)],
                             ["property", Q("Reference"), Q(ref), ["at", x, y - 6, 0],
                              ["effects", ["font", ["size", 1.27, 1.27]], ["hide", "yes"]]],
                             ["property", Q("Value"), Q("PWR_FLAG"), ["at", x, y - 3.81, 0],
                              ["effects", ["font", ["size", 1.0, 1.0]]]],
                             ["property", Q("Footprint"), Q(""), ["at", x, y, 0], ["effects", ["font", ["size", 1.27, 1.27]], ["hide", "yes"]]],
                             ["property", Q("Datasheet"), Q(""), ["at", x, y, 0], ["effects", ["font", ["size", 1.27, 1.27]], ["hide", "yes"]]],
                             ["pin", Q("1"), ["uuid", uid(ref, "pin")]],
                             ["instances", ["project", Q(PROJETO), ["path", Q("/" + RAIZ), ["reference", Q(ref)], ["unit", 1]]]]])
            rotulos.append(["label", Q(rede), ["at", x, y, 270],
                            ["effects", ["font", ["size", 1.0, 1.0]], ["justify", "right", "bottom"]],
                            ["uuid", uid(ref, "lbl")]])
    TEXTOS.append(("Marcadores de alimentacao (so para a verificacao eletrica)", fx, fy - 12.7, 1.5))
    sozinhas = [r for r, ps in redes_pinos.items() if len(ps) < 2]
    if sozinhas:
        raise SystemExit(f"Redes com um pino só: {sozinhas}")
    textos = [["text", Q(t), ["exclude_from_sim", "no"], ["at", x, y, 0],
               ["effects", ["font", ["size", tam, tam], ["bold", "yes"]], ["justify", "left", "bottom"]],
               ["uuid", uid("txt", t)]] for t, x, y, tam in TEXTOS]
    folha = ["kicad_sch", ["version", 20250114], ["generator", Q("eeschema")], ["generator_version", Q("9.0")],
             ["uuid", RAIZ], ["paper", Q("A3")],
             ["title_block", ["title", Q("Makita OBI - placa v1")], ["date", Q("2026-11-29")], ["rev", Q("0.1")],
              ["company", Q("github.com/Lelisvaldo/makita-obi")],
              ["comment", 1, Q("Gerado por hardware/tools/gerar_esquema.py - nao edite a mao")],
              ["comment", 2, Q("Licenca MIT")]],
             ["lib_symbols"] + libs] + textos + ncs + rotulos + simbolos + [
        ["sheet_instances", ["path", Q("/"), ["page", Q("1")]]]]
    with open(destino, "w", encoding="utf-8", newline="\n") as f:
        f.write(dump(folha) + "\n")
    # biblioteca própria do projeto (símbolos) e tabela que aponta para ela
    import copy, os
    pasta = os.path.dirname(os.path.abspath(destino))
    lib = ["kicad_symbol_lib", ["version", 20241209], ["generator", Q("makita_obi")], ["generator_version", Q("1")]]
    for s in PROPRIOS.values():
        s2 = copy.deepcopy(s)
        s2[1] = Q(s2[1].split(":", 1)[1])
        lib.append(s2)
    with open(os.path.join(pasta, "MakitaOBI.kicad_sym"), "w", encoding="utf-8", newline="\n") as f:
        f.write(dump(lib) + "\n")
    with open(os.path.join(pasta, "sym-lib-table"), "w", encoding="utf-8", newline="\n") as f:
        f.write('(sym_lib_table\n  (version 7)\n  (lib (name "MakitaOBI") (type "KiCad") '
                '(uri "${KIPRJMOD}/MakitaOBI.kicad_sym") (options "") (descr "Simbolos do Makita OBI"))\n)\n')
    print(f"ok: {len(PECAS)} peças, {len(redes_pinos)} redes, {n} PWR_FLAG -> {destino}")


if __name__ == "__main__":
    gerar(sys.argv[1] if len(sys.argv) > 1 else "../makita-obi.kicad_sch")
