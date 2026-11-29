"""Imagens 3D da placa montada (módulos, tela e bateria). Rodar com o Python do KiCad."""
import os
import subprocess

import pcbnew

AQUI = os.path.dirname(os.path.abspath(__file__))
HW = os.path.dirname(AQUI)
CLI = os.path.join(os.environ.get("KICAD_DIR", r"C:\Users\lelis\AppData\Local\Programs\KiCad\10.0"), "bin", "kicad-cli.exe")
COPIA = os.path.join(HW, "montagem-3d.kicad_pcb")
IMG = os.path.join(HW, "imagens")

VISTAS = {
    "montagem-iso.png": ["--rotate", "-50,0,-35", "--perspective", "--zoom", "0.9"],
    "montagem-frente.png": ["--rotate", "-75,0,0", "--perspective"],
    "montagem-cima.png": ["--side", "top"],
    "sem-tela-iso.png": ["--rotate", "-50,0,-35", "--perspective", "--zoom", "0.9"],
    "sem-tela-cima.png": ["--side", "top"],
    "baixo.png": ["--side", "bottom"],
}


def main():
    os.makedirs(IMG, exist_ok=True)
    b = pcbnew.LoadBoard(os.path.join(HW, "makita-obi.kicad_pcb"))
    bat = pcbnew.FootprintLoad(os.path.join(HW, "MakitaOBI.pretty"), "Bateria_BAK_900mAh_3D")
    bat.SetReference("BAT3D")
    bat.Reference().SetVisible(False)
    bat.Value().SetVisible(False)
    b.Add(bat)
    bat.SetPosition(pcbnew.VECTOR2I(pcbnew.FromMM(136.0), pcbnew.FromMM(123.0)))
    b.Save(COPIA)
    sem_tela = COPIA.replace(".kicad_pcb", "-sem-tela.kicad_pcb")
    b.Remove(b.FindFootprintByReference("M2"))
    b.Save(sem_tela)
    for nome, args in VISTAS.items():
        alvo = sem_tela if nome.startswith("sem-tela") else COPIA
        subprocess.run([CLI, "pcb", "render", "--quality", "high", "--background", "opaque", "-w", "1800", "-h", "1100",
                        *args, "-o", os.path.join(IMG, nome), alvo], check=True, stdout=subprocess.DEVNULL)
        print("ok:", nome, flush=True)
    for f in os.listdir(HW):
        if f.startswith("montagem-3d"):
            os.remove(os.path.join(HW, f))


if __name__ == "__main__":
    main()
