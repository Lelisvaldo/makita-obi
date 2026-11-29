"""Mostra os pinos de símbolos da biblioteca do KiCad (uso: pinos.py Lib:Nome ...)."""
import sys
from biblioteca import carregar

for nome in sys.argv[1:]:
    s = carregar(nome)
    print("==", nome)
    for p in s["pinos"]:
        print(f"   {p['num']:>4} {p['nome']:<12} {p['tipo']:<12} ({p['x']}, {p['y']}) ang {p['ang']}")
