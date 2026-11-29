"""Layout da placa v1 com MÓDULOS (todas as peças na face de cima; a tela fica por cima de tudo, nos pinos).

Vista de cima, mm a partir do canto superior esquerdo. (x, y, ângulo em graus)
Medidas dos módulos ESTIMADAS: ajustar quando estiverem na mão (impressão em papel 1:1).
"""

LARG, ALT, RAIO = 72.0, 46.0, 2.0
FUROS = [(2.5, 2.5), (69.5, 43.5)]          # fixação na caixa (M2.5)

POS = {
    # módulos (você solda)
    "M1": (10.7, 15.0, 270),     # ESP32-C3 SuperMini, USB-C para a borda esquerda
    "M3": (13.0, 34.6, 90),      # TP4056, micro USB para a borda esquerda
    "M4": (60.0, 13.6, 0),       # MP1584: entrada à direita, saída à esquerda
    "M5": (43.6, 35.2, 0),       # MAX17048: 6 pinos embaixo
    "M2": (36.0, 17.0, 0),       # tela (pino VCC em x 34,75 y 2): fica 11 mm acima
    # pontos de fio
    "J1": (69.5, 25.5, 0),       # Makita B+, DATA, EN, B- (passo 4 mm, para baixo)
    "J2": (28.6, 31.0, 90),      # bateria interna + e -
    "J4": (28.6, 38.6, 0),       # fio + do cabo JST do medidor
    "J3": (28.6, 42.6, 0),       # NTC (fio amarelo), opcional
    # entrada Makita (SMD)
    "D1": (62.0, 25.6, 0), "D2": (61.6, 29.2, 0), "F1": (66.3, 31.2, 90),
    "C1": (61.6, 32.6, 0), "C2": (61.6, 35.0, 0), "D3": (46.6, 19.6, 90),
    # bateria
    "SW1": (61.8, 43.2, 0), "D6": (61.6, 38.3, 0),
    # C3 e Makita
    "R6": (24.5, 7.5, 90), "R7": (26.5, 7.5, 90), "D7": (29.0, 7.5, 90), "D8": (31.5, 7.5, 90),
    "C10": (24.5, 13.0, 90), "C11": (26.5, 13.0, 90), "R8": (29.0, 13.0, 90), "R9": (31.0, 13.0, 90),
    # LED, bipe, NTC
    "D9": (34.5, 19.5, 0), "R10": (34.5, 21.8, 0), "D10": (38.5, 19.5, 0), "R11": (38.5, 21.8, 0),
    "BZ1": (39.0, 11.0, 0), "Q2": (46.0, 8.5, 0), "R12": (46.0, 12.0, 0), "R13": (46.0, 14.5, 0),
    "D11": (42.5, 22.5, 0), "R14": (24.5, 19.0, 90), "C12": (26.5, 19.0, 90),
}

CLASSE_ENERGIA = ["MAK_B+", "MAK_F", "VIN_BUCK", "V5_BUCK", "VSYS", "BAT+", "BAT-", "VBAT_OUT", "VBAT_SW", "GND"]

# serigrafia: (texto, x, y, tamanho, negrito)
SERIGRAFIA_CIMA = [
    ("B+", 66.8, 25.5, 0.9, True), ("DATA 2", 65.8, 29.5, 0.8, False), ("EN 6", 66.3, 33.5, 0.8, False),
    ("B-", 66.8, 37.5, 0.9, True),
    ("BAT", 28.6, 28.0, 0.8, True), ("MED+", 28.6, 40.3, 0.8, False), ("NTC", 28.6, 44.7, 0.8, False),
    ("LIGA DESL", 61.8, 40.9, 0.8, False), ("STATUS", 36.5, 23.8, 0.8, False),
    ("MAKITA OBI v1", 47.0, 2.4, 1.2, True),
]
SERIGRAFIA_BAIXO = [
    ("MAKITA OBI", 36.0, 16.0, 3.0, True),
    ("Leitor de baterias Makita 18V LXT", 36.0, 21.0, 1.1, False),
    ("modulos soldados por cima · tela nos pinos", 36.0, 24.5, 1.0, False),
    ("github.com/Lelisvaldo/makita-obi · MIT", 36.0, 29.5, 1.0, False),
    ("18V: B+ nunca na C3", 36.0, 33.0, 1.0, True),
]
