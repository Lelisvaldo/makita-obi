"""Gera src/icones.h a partir dos ícones 12x12 desenhados em previa/oled.js.

Uso (na pasta firmware-obi-esp32):  python tools/gerar_icones.py
"""
import re, pathlib

raiz = pathlib.Path(__file__).resolve().parents[2]
js = (raiz / "previa" / "oled.js").read_text(encoding="utf-8")
bloco = js[js.index("const IC = {"):js.index("};", js.index("const IC = {"))]
saida = ["// Gerado por tools/gerar_icones.py a partir de previa/oled.js. Não edite à mão.",
         "#pragma once", "#include <stdint.h>", "",
         "// Cada ícone tem 12 linhas; o bit 11 é o pixel da esquerda."]
nomes = []
for nome, linhas in re.findall(r"(\w+):\s*\[(.*?)\]", bloco, re.S):
    rows = re.findall(r'"([.#]+)"', linhas)
    vals = []
    for r in rows:
        r = (r + "." * 12)[:12]
        v = 0
        for i, c in enumerate(r):
            if c == "#":
                v |= 1 << (11 - i)
        vals.append(f"0x{v:03X}")
    saida.append(f"static const uint16_t IC_{nome.upper()}[12] = {{{', '.join(vals)}}};")
    nomes.append(nome)
(raiz / "firmware-obi-esp32" / "src" / "icones.h").write_text("\n".join(saida) + "\n", encoding="utf-8")
print("ícones:", ", ".join(nomes))
