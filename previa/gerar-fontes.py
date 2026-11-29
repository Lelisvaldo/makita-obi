import re, sys, base64, json, codecs
src = open(sys.argv[1], encoding='latin-1').read()
nomes = ['u8g2_font_5x8_tf', 'u8g2_font_6x10_tf', 'u8g2_font_helvB08_tf', 'u8g2_font_helvB10_tf',
         'u8g2_font_helvB12_tf', 'u8g2_font_helvB14_tf', 'u8g2_font_logisoso16_tf', 'u8g2_font_logisoso22_tf',
         'u8g2_font_logisoso24_tf', 'u8g2_font_t0_11b_tf', 'u8g2_font_profont10_tf']
out = {}
for n in nomes:
    m = re.search(r'const uint8_t ' + n + r'\[\d+\] U8G2_FONT_SECTION\("' + n + r'"\) =\s*(.*?);\n', src, re.S)
    parts = re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(1))
    data = codecs.escape_decode(''.join(parts).encode('latin-1'))[0]
    out[n.replace('u8g2_font_', '')] = base64.b64encode(data).decode()
    print(n, len(data))
open(sys.argv[2], 'w').write('// Fontes U8g2 (as mesmas do firmware), extraidas de u8g2_fonts.c\nconst FONTES_U8G2=' + json.dumps(out) + ';\n')
