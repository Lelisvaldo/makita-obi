// Simulador de tela OLED 128x64 monocromática (SH1106), para as prévias.
// Cada tela é desenhada em 128x64 pixels reais, binarizada e ampliada.
const W = 128, H = 64, ESC = 3, COR = [215, 240, 255];

// ---------- decodificador das fontes U8g2 ----------
class FonteU8 {
  constructor(b64) { this.d = Uint8Array.from(atob(b64), c => c.charCodeAt(0)); this.cache = {}; }
  glifo(code) {
    if (code in this.cache) return this.cache[code];
    const d = this.d; let p = 23;
    if (code >= 97) p += (d[19] << 8) | d[20]; else if (code >= 65) p += (d[17] << 8) | d[18];
    let g = null;
    for (;;) { const enc = d[p], len = d[p + 1]; if (len === 0) break; if (enc === code) { g = this.decod(p + 2); break; } p += len; }
    return (this.cache[code] = g);
  }
  decod(pos) {
    const d = this.d; let bit = 0;
    const get = (n) => { let v = d[pos] >> bit, t = bit + n; if (t >= 8) { const s = 8 - bit; pos++; v |= d[pos] << s; t -= 8; } bit = t; return v & ((1 << n) - 1); };
    const sget = (n) => get(n) - (1 << (n - 1));
    const w = get(d[4]), h = get(d[5]), x = sget(d[6]), y = sget(d[7]), dx = sget(d[8]);
    const px = new Uint8Array(w * h); let k = 0;
    if (w > 0 && h > 0) for (;;) {
      const a = get(d[2]), b = get(d[3]);
      do { k += a; for (let i = 0; i < b; i++) px[k++] = 1; } while (get(1));
      if (k >= w * h) break;
    }
    return { w, h, x, y, dx, px };
  }
  largura(s) { let w = 0; for (const ch of s) { const g = this.glifo(ch.charCodeAt(0)); if (g) w += g.dx; } return w; }
}
const _fontes = {};
const fonte = (n) => _fontes[n] || (_fontes[n] = new FonteU8(FONTES_U8G2[n] || FONTES_U8G2[n + "_tf"]));

// ---------- ícones 12x12 ('#' = aceso) ----------
const IC = {
 bateria: ["............","............","..........#.",".##########.","#..........#","#.##.##.##.#","#.##.##.##.#","#.##.##.##.#","#..........#",".##########.","............","............"],
 celulas: ["............","..##....##..",".####..####.",".#..#..#..#.",".#..#..#..#.",".####..####.",".####..####.",".####..####.",".####..####.",".####..####.","............","............"],
 termo:   ["....##......","...#..#.....","...#..#.###.","...#..#.....","...#..#.##..","...#..#.....","...####.###.","..######....",".########...",".########...","..######....","...####....."],
 coracao: ["............",".###...###..","#####.#####.","###########.","###########.","###########.",".#########..","..#######...","...#####....","....###.....",".....#......","............"],
 lista:   ["............","##.########.","............","##.########.","............","##.########.","............","##.########.","............","##.########.","............","............"],
 relogio: ["....####....","..##....##..",".#...#....#.",".#...#....#.","#....#.....#","#....####..#","#..........#",".#........#.",".#........#.","..##....##..","....####....","............"],
 chave:   ["........###.",".......#...#",".......#.#.#","......##...#",".....##.###.","....##......","...##.......","..##........",".##.........","##.#........","#..#........",".##........."],
 disco:   ["##########..","#.#....#.##.","#.#....#..##","#.######...#","#..........#","#.########.#","#.#......#.#","#.#......#.#","#.#......#.#","#.########.#","############","............"],
 cadeado: ["...####.....","..#....#....","..#....#....","..#.........","..#.........","##########..","#........#..","#...##...#..","#...##...#..","#....#...#..","#........#..","##########.."],
 vassoura:["..........##",".........##.","........##..",".......##...","......##.....",".....###....","...######...","..#######...",".########...","##.#.#.#....","#.#.#.#.....","............"],
 lampada: ["....####....","...#....#...","..#......#..","..#......#..","..#......#..","...#....#...","....#..#....","....####....","....####....",".....##.....","............","............"],
 wifi:    ["............","...######...",".##......##.","#...####...#","..##....##..",".#...##...#.","....#..#....","............",".....##.....",".....##.....","............","............"],
 engren:  [".....##.....","..#.####.#..",".##########.","..###..###..","####....####","###......###","###......###","####....####","..###..###..",".##########.","..#.####.#..",".....##....."],
 info:    ["....####....","..##....##..",".#...##...#.","#..........#","#....##....#","#....##....#","#....##....#",".#...##...#.",".#........#.","..##....##..","....####....","............"],
 check:   ["............","...........#","..........##",".........##.","#.......##..","##.....##...",".##...##....","..##.##.....","...###......","....#.......","............","............"],
 alerta:  [".....##.....","....####....","....#..#....","...##..##...","...#.##.#...","..##.##.##..","..#..##..#..",".##..##..##.",".#........#.","##...##...##","#..........#","############"],
 celular: ["..######....","..#....#....","..#....#....","..#....#....","..#....#....","..#....#....","..#....#....","..#....#....","..#....#....","..#.##.#....","..#....#....","..######...."],
};
// ícones pequenos 7x7 da barra de status
const IS = {
 wifi: [".#####.","#.....#","..###..",".#...#.","...#...","...#...","......."],
 fone: [".###...",".#.#...",".#.#...",".#.#...",".###...",".......","......."],
};

class Oled {
  constructor(canvas) {
    this.cv = canvas; canvas.width = W * ESC; canvas.height = H * ESC;
    this.out = canvas.getContext("2d");
    this.buf = document.createElement("canvas"); this.buf.width = W; this.buf.height = H;
    this.c = this.buf.getContext("2d", { willReadFrequently: true });
  }
  limpar() { this.c.fillStyle = "#000"; this.c.fillRect(0, 0, W, H); this.c.fillStyle = "#fff"; this.c.strokeStyle = "#fff"; }
  cor(acesa) { this.c.fillStyle = this.c.strokeStyle = acesa ? "#fff" : "#000"; }
  ret(x, y, w, h) { this.c.fillRect(x, y, w, h); }
  moldura(x, y, w, h) { this.c.fillRect(x, y, w, 1); this.c.fillRect(x, y + h - 1, w, 1); this.c.fillRect(x, y, 1, h); this.c.fillRect(x + w - 1, y, 1, h); }
  arred(x, y, w, h, r, cheio) { const c = this.c; c.beginPath(); c.roundRect(x + .5, y + .5, w - 1, h - 1, r); cheio ? c.fill() : (c.lineWidth = 1, c.stroke()); }
  linha(x1, y1, x2, y2) { this.c.lineWidth = 1; this.c.beginPath(); this.c.moveTo(x1 + .5, y1 + .5); this.c.lineTo(x2 + .5, y2 + .5); this.c.stroke(); }
  arco(cx, cy, r, esp, a0, a1) { const c = this.c; c.lineWidth = esp; c.beginPath(); c.arc(cx, cy, r, a0, a1); c.stroke(); }
  // texto com as fontes U8g2 do firmware; y = linha de base; al 'l' 'c' 'r'
  txt(s, x, y, f = "6x10", al = "l") {
    const fo = fonte(f), w = fo.largura(s);
    let cx = Math.round(al === "c" ? x - w / 2 : al === "r" ? x - w : x);
    for (const ch of s) { const g = fo.glifo(ch.charCodeAt(0)); if (!g) continue;
      const top = y - (g.h + g.y);
      for (let j = 0; j < g.h; j++) for (let i = 0; i < g.w; i++) if (g.px[j * g.w + i]) this.c.fillRect(cx + g.x + i, top + j, 1, 1);
      cx += g.dx; }
    return w;
  }
  larg(s, f = "6x10") { return fonte(f).largura(s); }
  icone(nome, x, y, tab = IC) { const m = tab[nome]; m.forEach((l, j) => [...l].forEach((p, i) => { if (p === "#") this.c.fillRect(x + i, y + j, 1, 1); })); }
  barraStatus(t, clientes = 1) {
    const pisca = Math.floor(t / 500) % 2;
    this.icone("wifi", 1, 1, IS); this.icone("fone", 10, 1, IS); this.txt(String(clientes), 16, 8, "5x8");
    this.txt("Makita OBI", 64, 8, "5x8", "c");
    this.moldura(110, 1, 15, 7); this.ret(125, 3, 2, 3); this.ret(112, 3, 8, 3);
    this.ret(0, 10, W, 1);
  }
  // mostra: binariza (sem tons de cinza, como o OLED) e amplia
  mostrar() {
    const d = this.c.getImageData(0, 0, W, H).data, o = this.out;
    o.fillStyle = "#000"; o.fillRect(0, 0, W * ESC, H * ESC);
    o.fillStyle = `rgb(${COR})`;
    for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) { const i = (y * W + x) * 4; if (d[i] > 110) o.fillRect(x * ESC, y * ESC, ESC - .4, ESC - .4); }
  }
}

// Monta uma grade de telas animadas: lista de {t, d, f(o, t)}
function montar(lista, alvo) {
  if (!document.querySelector("script[src=\"fontes-u8g2.js\"]")) console.warn("faltou fontes-u8g2.js");
  const el = document.getElementById(alvo);
  el.innerHTML = lista.map((s, i) => `<div class="card"><b>${s.t}</b><small>${s.d}</small><div class="tela"><canvas id="${alvo}${i}"></canvas></div></div>`).join("");
  const telas = lista.map((s, i) => ({ s, o: new Oled(document.getElementById(alvo + i)) }));
  const quadro = (t) => { telas.forEach(({ s, o }) => { o.limpar(); s.f(o, t); o.mostrar(); }); };
  // Quadro fixo para a imagem estática (?t=ms), senão anima
  const fixo = new URLSearchParams(location.search).get("t");
  if (fixo !== null) quadro(+fixo); else { const loop = (t) => { quadro(t); requestAnimationFrame(loop); }; requestAnimationFrame(loop); }
}

// Dados de exemplo (sua BL1830B)
const B = { modelo: "BL1830B", v: 19.27, cel: [3.852, 3.853, 3.855, 3.854, 3.855], cargas: 36, cap: 3.0, saude: 94, carga: 62, tc: 30.0, tm: 30.4, erro: 0, trava: false, fab: "04/12/2020" };

// ---------- ajudas comuns das telas ----------
const ease = (t) => 1 - Math.pow(1 - Math.min(1, Math.max(0, t)), 3);
const ciclo = (t, ms = 4000) => (t % ms) / ms;            // 0..1 repetindo
const entrada = (t, ms = 1200) => ease((t % 6000) / ms);  // anima ao abrir (repete a cada 6 s)
Oled.prototype.iconeEsc = function (nome, x, y, e = 2, tab = IC) { tab[nome].forEach((l, j) => [...l].forEach((p, i) => { if (p === "#") this.c.fillRect(x + i * e, y + j * e, e, e); })); };
Oled.prototype.badge = function (s, cx, y) { const w = this.larg(s, "helvB08") + 8; this.arred(cx - w / 2, y, w, 12, 3, true); this.cor(false); this.txt(s, cx, y + 10, "helvB08", "c"); this.cor(true); };
// cabeçalho das telas internas: ícone + título + info à direita
Oled.prototype.cabecalho = function (ic, s, dir = "") { this.icone(ic, 1, 0); this.txt(s, 16, 10, "helvB08"); if (dir) this.txt(dir, 127, 9, "5x8", "r"); this.ret(0, 13, 128, 1); };
// lista com ícones; sel pode ser fracionário (barra deslizando)
Oled.prototype.lista = function (itens, sel, y0 = 15, alt = 16) {
  const vis = Math.floor((64 - y0) / alt), topo = Math.max(0, Math.min(itens.length - vis, Math.round(sel) - 1));
  const ys = y0 + (sel - topo) * alt; this.arred(0, ys, 124, alt, 3, true);
  itens.slice(topo, topo + vis).forEach((it, k) => { const y = y0 + k * alt, idx = topo + k, on = Math.abs(idx - sel) < .5;
    this.cor(!on); if (it[0]) this.icone(it[0], 3, y + 2); this.txt(it[1], it[0] ? 19 : 5, y + 12, "helvB08"); if (it[2]) this.txt(it[2], 120, y + 12, "6x10", "r"); this.cor(true); });
  const bh = Math.max(6, (64 - y0) * vis / itens.length); this.ret(126, y0 + (64 - y0 - bh) * (topo / Math.max(1, itens.length - vis)), 2, bh);
};
// percorre a lista para a animação: devolve posição fracionária
const passeio = (t, n, ms = 1300) => { const k = Math.floor(t / ms) % n, f = ease(((t % ms) / ms - .55) / .35); return Math.min(n - 1, k + (k < n - 1 ? f : 0)); };
