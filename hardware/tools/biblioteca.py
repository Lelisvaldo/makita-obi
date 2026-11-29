"""Carrega símbolos das bibliotecas do KiCad (resolve 'extends') e lista os pinos."""
import copy
import os
from sexp import parse, achar, um, Q

KICAD = os.environ.get("KICAD_DIR", r"C:\Users\lelis\AppData\Local\Programs\KiCad\10.0")
SYMDIR = os.path.join(KICAD, "share", "kicad", "symbols")
_cache = {}


def _lib(nome):
    if nome not in _cache:
        with open(os.path.join(SYMDIR, nome + ".kicad_sym"), encoding="utf-8") as f:
            raiz = parse(f.read())[0]
        _cache[nome] = {s[1]: s for s in achar(raiz, "symbol")}
    return _cache[nome]


def _renomear_unidades(sym, velho, novo):
    for x in sym:
        if isinstance(x, list) and x and x[0] == "symbol" and isinstance(x[1], str) and x[1].startswith(velho + "_"):
            x[1] = Q(novo + x[1][len(velho):])


def _plano(lib, nome):
    s = copy.deepcopy(_lib(lib)[nome])
    ext = um(s, "extends")
    if not ext:
        return s
    pai = _plano(lib, ext[1])
    props = achar(s, "property")
    novo = [Q("symbol") if False else "symbol", Q(nome)]
    for x in pai[2:]:
        if isinstance(x, list) and x and x[0] == "property":
            continue
        novo.append(x)
    # propriedades do filho primeiro (depois das flags simples do pai)
    i = 2
    while i < len(novo) and not (isinstance(novo[i], list) and novo[i][0] == "symbol"):
        i += 1
    novo[i:i] = props
    _renomear_unidades(novo, pai[1], nome)
    return novo


def _pinos(sym):
    out = []

    def anda(e):
        for x in e:
            if isinstance(x, list) and x:
                if x[0] == "pin":
                    at = um(x, "at")
                    out.append({
                        "tipo": x[1],
                        "x": float(at[1]), "y": float(at[2]), "ang": int(float(at[3])) if len(at) > 3 else 0,
                        "nome": str(um(x, "name")[1]),
                        "num": str(um(x, "number")[1]),
                    })
                elif x[0] == "symbol":
                    anda(x)
    anda(sym)
    return out


def carregar(lib_id):
    lib, nome = lib_id.split(":")
    s = _plano(lib, nome)
    return {"lib_id": lib_id, "sexp": s, "pinos": _pinos(s)}


def embutido(lib_id):
    """Cópia do símbolo pronta para o lib_symbols do esquema (nome com 'Lib:')."""
    s = copy.deepcopy(carregar(lib_id)["sexp"])
    s[1] = Q(lib_id)
    return s
