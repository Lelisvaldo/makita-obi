"""Peças da placa v1 (versão com MÓDULOS soldados por cima).

Módulos que você já tem e solda na placa (tipo "BGA": pasta/solda nos pontos, encaixa, solda pelos furos):
  M1 ESP32-C3 SuperMini · M3 carregador TP4056 com proteção · M4 step-down MP1584 · M5 medidor MAX17048 · M2 tela OLED
Tudo o mais é SMD, montado pela fábrica (JLCPCB).
"""

SIMBOLOS_MODULOS = {
    "MakitaOBI:Modulo_TP4056": (
        "Modulo_TP4056", [(1, "IN+"), (2, "IN-"), (3, "B+"), (4, "B-")], [(5, "OUT+"), (6, "OUT-")], 15.24, "M"),
    "MakitaOBI:Modulo_MP1584": (
        "Modulo_MP1584", [(1, "IN+"), (2, "IN-")], [(3, "OUT+"), (4, "OUT-")], 15.24, "M"),
    "MakitaOBI:Modulo_MAX17048": (
        "Modulo_MAX17048", [(1, "VIN"), (2, "GND")], [(3, "SCL"), (4, "SDA"), (5, "INT"), (6, "QSTART")],
        17.78, "M"),
    "MakitaOBI:Pontos_Bateria": (
        "Pontos_Bateria", [(1, "BAT+"), (2, "BAT-")], [], 10.16, "J"),
}


def montar(P, R, C, T, bloco):
    # ===== 1. Entrada da Makita e step-down (módulo MP1584 ajustado em 5 V)
    bloco(25.4, 30.48)
    T("1. Bateria Makita: protecao e step-down MP1584 (modulo, ajustar 5 V antes)", 0, -10.16)
    P("J1", "MakitaOBI:Makita_LXT", "Makita LXT (fios do conector laranja)", "MakitaOBI:Makita_Pads", "",
      10.16, 10.16, {"1": "MAK_B+", "2": "MAK_DATA", "3": "MAK_EN", "4": "GND"})
    P("F1", "Device:Polyfuse_Small", "0,5 A 1206", "Fuse:Fuse_1206_3216Metric", "", 38.1, 5.08, {"1": "MAK_B+", "2": "MAK_F"})
    P("D1", "Diode:SS34", "SS34 (polaridade)", "SMA", "C8678", 55.88, 5.08, {"1": "VIN_BUCK", "2": "MAK_F"})
    P("D2", "Diode:SMAJ24A", "SMAJ24A", "SMA", "C113962", 76.2, 5.08, {"1": "VIN_BUCK", "2": "GND"})
    C("C1", "10uF 50V", "", 91.44, 5.08, "VIN_BUCK", "GND", "C1206")
    C("C2", "100nF 50V", "C14663", 101.6, 5.08, "VIN_BUCK", "GND")
    P("M4", "MakitaOBI:Modulo_MP1584", "MP1584 (modulo, 5 V)", "MakitaOBI:Modulo_MP1584", "", 55.88, 33.02,
      {"1": "VIN_BUCK", "2": "GND", "3": "V5_BUCK", "4": "GND"})
    P("D3", "Diode:SS14", "SS14 (Makita -> 5V)", "SMA", "C2480", 91.44, 33.02, {"1": "VSYS", "2": "V5_BUCK"})

    # ===== 2. Bateria interna: módulo carregador TP4056 com proteção, chave
    bloco(25.4, 96.52)
    T("2. Bateria interna: modulo TP4056 com protecao (carrega pela Makita ou pelo USB)", 0, -10.16)
    P("M3", "MakitaOBI:Modulo_TP4056", "TP4056 com protecao (modulo)", "MakitaOBI:Modulo_TP4056", "", 30.48, 15.24,
      {"1": "VSYS", "2": "GND", "3": "BAT+", "4": "BAT-", "5": "VBAT_OUT", "6": "GND"})
    P("J2", "MakitaOBI:Pontos_Bateria", "Bateria interna (fios soldados)", "MakitaOBI:Pontos_Fio_2", "",
      76.2, 12.7, {"1": "BAT+", "2": "BAT-"})
    P("SW1", "Switch:SW_SPDT", "Liga/desliga", "Button_Switch_SMD:SW_SPDT_Shouhan_MSK12C02", "C431540", 76.2, 33.02,
      {"2": "VBAT_OUT", "1": "VBAT_SW", "3": None})
    P("D6", "Diode:SS14", "SS14 (bateria -> 5V)", "SMA", "C2480", 96.52, 33.02, {"1": "VSYS", "2": "VBAT_SW"})

    # ===== 3. Medidor (módulo MAX17048)
    bloco(190.5, 96.52)
    T("3. Medidor de carga: modulo MAX17048 (I2C 0x36)", 0, -10.16)
    P("M5", "MakitaOBI:Modulo_MAX17048", "MAX17048 (modulo)", "MakitaOBI:Modulo_MAX17048", "", 30.48, 15.24,
      {"1": "+3V3", "2": "GND", "3": "SCL", "4": "SDA", "5": None, "6": None})
    P("J4", "Connector_Generic:Conn_01x01", "Fio + do cabo JST do medidor", "MakitaOBI:Ponto_Fio_1", "",
      55.88, 15.24, {"1": "BAT+"})

    # ===== 4. C3 e linhas da Makita
    bloco(190.5, 30.48)
    T("4. ESP32-C3 SuperMini (modulo) e linhas da Makita", 0, -10.16)
    P("M1", "MakitaOBI:ESP32-C3_SuperMini", "ESP32-C3 SuperMini", "MakitaOBI:ESP32-C3_SuperMini_SMD", "", 30.48, 15.24,
      {"1": "BUZ", "2": "NTC", "3": "BTN_BAK", "4": "MAK_DATA", "5": "MAK_EN", "6": "+3V3", "7": "GND", "8": "VSYS",
       "9": "ENC_B", "10": "ENC_A", "11": "LED_R", "12": "BTN_CON", "13": "BTN_PSH", "14": "LED_G", "15": "SCL", "16": "SDA"})
    R("R6", "4k7", "C23162", 66.04, 2.54, "+3V3", "MAK_DATA")
    R("R7", "4k7", "C23162", 76.2, 2.54, "+3V3", "MAK_EN")
    P("D7", "Device:D_TVS", "ESD 5V", "SOD323", "", 66.04, 22.86, {"1": "MAK_DATA", "2": "GND"})
    P("D8", "Device:D_TVS", "ESD 5V", "SOD323", "", 81.28, 22.86, {"1": "MAK_EN", "2": "GND"})
    C("C10", "10uF", "C15850", 96.52, 7.62, "VSYS", "GND", "C0805")
    C("C11", "100nF", "C14663", 106.68, 7.62, "+3V3", "GND")

    # ===== 5. Tela, LED e bipe
    bloco(190.5, 177.8)
    T("5. Tela OLED com giratorio (modulo, nos pinos), LED e bipe", 0, -10.16)
    P("M2", "MakitaOBI:OLED_SH1106_Encoder", "Modulo OLED 1,3\" SH1106 + EC11", "MakitaOBI:Modulo_OLED_Encoder", "",
      15.24, 12.7,
      {"1": "+3V3", "2": "GND", "3": "BTN_BAK", "4": "ENC_B", "5": "ENC_A", "6": "BTN_PSH", "7": "SCL", "8": "SDA", "9": "BTN_CON"})
    R("R8", "4k7", "C23162", 38.1, 2.54, "+3V3", "SDA", dnp=True)
    R("R9", "4k7", "C23162", 48.26, 2.54, "+3V3", "SCL", dnp=True)
    R("R10", "330R", "C23138", 63.5, 5.08, "LED_G", "LED_G_A")
    P("D9", "Device:LED", "Verde", "LED0603", "C72043", 73.66, 15.24, {"1": "GND", "2": "LED_G_A"})
    R("R11", "330R", "C23138", 88.9, 5.08, "LED_R", "LED_R_A")
    P("D10", "Device:LED", "Vermelho", "LED0603", "C2286", 99.06, 15.24, {"1": "GND", "2": "LED_R_A"})
    R("R12", "1k", "C21190", 40.64, 33.02, "BUZ", "BUZ_B")
    R("R13", "10k", "C25804", 50.8, 40.64, "BUZ_B", "GND")
    P("Q2", "Transistor_BJT:MMBT3904", "MMBT3904", "SOT23", "C20526", 63.5, 33.02, {"1": "BUZ_B", "2": "GND", "3": "BUZ_K"})
    P("BZ1", "Device:Buzzer", "MLT-8530 (passivo)", "Buzzer_Beeper:MagneticBuzzer_CUI_CMT-8504-100-SMT", "C94599",
      83.82, 25.4, {"1": "VSYS", "2": "BUZ_K"})
    P("D11", "Diode:1N4148WS", "1N4148WS", "SOD323", "C2128", 99.06, 33.02, {"1": "VSYS", "2": "BUZ_K"})

    # ===== 6. Opcional: NTC da bateria interna (fio amarelo)
    bloco(25.4, 177.8)
    T("6. Opcional: NTC da bateria interna (fio amarelo) no GPIO1", 0, -10.16)
    P("J3", "Connector_Generic:Conn_01x01", "NTC (fio amarelo)", "MakitaOBI:Ponto_Fio_1", "", 5.08, 7.62, {"1": "NTC"})
    R("R14", "10k", "C25804", 25.4, 5.08, "+3V3", "NTC", dnp=True)
    C("C12", "100nF", "C14663", 35.56, 12.7, "NTC", "GND")
