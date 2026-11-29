// Página do site (visual do File Explorer / Files-Lab). PC: menu lateral. Celular: abas embaixo.
#pragma once
static const char PAGINA[] PROGMEM = R"PAG(<!doctype html>
<html lang="pt-BR"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Makita OBI</title>
<style>
:root{--bg:#0f0623;--side:#120a33;--card:#150a35;--line:#2f1a67;--sel:#26145c;--txt:#f6f3ff;--mut:#a99bd8;--cy:#01ced3;--ye:#ffd24d;--gr:#3ddc97;--rd:#ff6b7a;--or:#ff9630;--pk:#ff1bca}
*{box-sizing:border-box}html,body{margin:0;height:100%}body{background:var(--bg);color:var(--txt);font-family:"Open Sans",Segoe UI,system-ui,sans-serif;font-size:15px}
button{font:inherit;cursor:pointer}
.app{display:flex;min-height:100vh}
.side{width:250px;flex:none;background:var(--side);border-right:1px solid var(--line);padding:14px 10px;display:flex;flex-direction:column;gap:2px;position:sticky;top:0;height:100vh}
.logo{display:flex;align-items:center;gap:10px;padding:4px 8px 16px}.logo i{width:34px;height:34px;border-radius:9px;background:linear-gradient(135deg,var(--or),var(--pk));display:grid;place-items:center;font-style:normal;font-size:18px}
.logo b{font-size:17px}.logo b span{color:var(--cy)}.logo small{display:block;color:var(--mut);font-size:11px}
.gp{font-size:11px;letter-spacing:.08em;color:#8f86d9;padding:12px 10px 4px}
.si{display:flex;gap:12px;align-items:center;padding:10px;border-radius:9px;color:var(--txt);text-decoration:none;border:0;background:none;text-align:left;width:100%}
.si:hover{background:#1c0d46}.si.on{background:var(--sel);color:var(--ye)}.si .ic{width:22px;text-align:center}
.wifi{margin-top:auto;border-top:1px solid var(--line);padding:12px 8px 2px;font-size:13px;color:var(--mut)}
.dot{display:inline-block;width:9px;height:9px;border-radius:50%;background:var(--gr);margin-right:6px;box-shadow:0 0 8px var(--gr)}
.dot.off{background:var(--rd);box-shadow:0 0 8px var(--rd)}
.main{flex:1;min-width:0;display:flex;flex-direction:column}
.top{display:flex;align-items:center;gap:12px;padding:14px 24px;border-bottom:1px solid var(--line);position:sticky;top:0;background:var(--bg);z-index:2}
.top .sp{flex:1}.top h2{margin:0;font-size:16px;font-weight:600}
.pill{background:#1c0d46;border:1px solid var(--line);border-radius:20px;padding:6px 12px;font-size:13px;color:var(--mut);white-space:nowrap}
.btn{background:linear-gradient(135deg,var(--or),var(--pk));color:#fff;font-weight:700;border-radius:10px;padding:10px 16px;border:0}
.btn.sec{background:#1c0d46;border:1px solid var(--line);color:var(--cy)}.btn.red{background:var(--rd);color:#2a0710}.btn:disabled{opacity:.5;cursor:default}
.content{padding:22px 24px;display:flex;flex-direction:column;gap:16px;max-width:1300px}
.hd{display:flex;align-items:center;gap:14px}.hd .ic{width:48px;height:48px;border-radius:12px;background:#2a1a10;display:grid;place-items:center;font-size:24px;flex:none}
.hd h3{margin:0;font-size:26px;color:var(--ye);font-weight:600}.hd p{margin:2px 0 0;color:var(--mut)}
.card{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:18px}
.card h4{margin:0 0 12px;font-size:16px;display:flex;align-items:center;gap:8px;flex-wrap:wrap}
.row{display:flex;gap:16px;flex-wrap:wrap}.row>*{flex:1;min-width:200px}
.kpi .v{font-size:30px;font-weight:700}.kpi .l{color:var(--mut);font-size:13px}
.ok{color:var(--gr)}.ruim{color:var(--rd)}.badge{display:inline-block;padding:3px 10px;border-radius:20px;font-size:13px;font-weight:700;vertical-align:middle}
.badge.ok{background:#3ddc9722;color:var(--gr);border:1px solid #3ddc9766}.badge.ruim{background:#ff6b7a22;color:var(--rd);border:1px solid #ff6b7a66}
.cells{display:flex;gap:12px;align-items:flex-end;height:170px}
.cell{flex:1;height:100%;display:flex;flex-direction:column;align-items:center;gap:6px;font-size:13px}
.cell .tb{width:100%;flex:1;background:#1c0d46;border:1px solid var(--line);border-radius:10px;display:flex;align-items:flex-end;overflow:hidden}
.cell .tb i{display:block;width:100%;background:linear-gradient(0deg,var(--cy),#7af3f5);border-radius:8px;transition:height .8s}
.cell.min .tb i{background:linear-gradient(0deg,var(--or),var(--ye))}.cell b{font-size:15px}
.ring{width:120px;height:120px;border-radius:50%;display:grid;place-items:center;transition:background .8s}
.ring div{width:94px;height:94px;border-radius:50%;background:var(--card);display:grid;place-items:center;font-size:26px;font-weight:700}
dl{display:grid;grid-template-columns:auto 1fr;gap:9px 18px;margin:0}dt{color:var(--mut)}dd{margin:0;font-weight:600;word-break:break-all}
.log{background:#07021a;border:1px solid var(--line);border-radius:10px;padding:14px;font-family:Consolas,monospace;font-size:15px;line-height:1.6;height:340px;overflow:auto;white-space:pre-wrap}
.f{display:flex;flex-direction:column;gap:6px;font-size:14px;color:var(--mut)}
.f input,.f select{background:#0c0420;border:1px solid var(--line);border-radius:10px;padding:11px 12px;color:var(--txt);font-size:15px}
.grid2{display:grid;grid-template-columns:repeat(auto-fit,minmax(240px,1fr));gap:14px}
.tools{display:grid;grid-template-columns:repeat(auto-fit,minmax(220px,1fr));gap:12px}
.tool{background:#1c0d46;border:1px solid var(--line);border-radius:12px;padding:14px;font-size:14px;text-align:left;color:var(--txt)}
.tool b{display:block;font-size:15px;margin:6px 0 4px}.tool small{color:var(--mut)}.tool.w{border-color:#ff6b7a66}
table{width:100%;border-collapse:collapse}td,th{padding:10px 8px;border-bottom:1px solid #2f1a6788;text-align:left}th{color:var(--mut);font-weight:600;font-size:13px}
.vazio{border:1px dashed var(--line);border-radius:12px;padding:26px;text-align:center;color:var(--mut)}
.toast{position:fixed;left:50%;bottom:84px;transform:translateX(-50%);background:var(--sel);border:1px solid var(--line);padding:12px 18px;border-radius:12px;display:none;z-index:9}
.tabs{display:none}
.pg{display:none}.pg.on{display:flex}
@media(max-width:820px){
 .side{display:none}.top{padding:12px 16px}.content{padding:14px;gap:12px;padding-bottom:90px}
 .kpi .v{font-size:24px}.cells{height:130px}.row>*{min-width:140px}
 .tabs{display:flex;position:fixed;bottom:0;left:0;right:0;border-top:1px solid var(--line);background:var(--side);z-index:5}
 .tabs button{flex:1;text-align:center;padding:9px 0 12px;font-size:11px;color:var(--mut);background:none;border:0}.tabs span{display:block;font-size:19px}.tabs .on{color:var(--ye)}
 .hide-m{display:none}
}
</style></head><body>
<div class="app">
 <nav class="side">
  <div class="logo"><i>🔋</i><div><b>Makita <span>OBI</span></b><small id="ver">18V LXT</small></div></div>
  <div class="gp">BATERIA</div>
  <button class="si" data-p="painel"><span class="ic">📊</span>Painel</button>
  <button class="si" data-p="celulas"><span class="ic">🔋</span>Células</button>
  <button class="si" data-p="detalhes"><span class="ic">🧾</span>Detalhes</button>
  <button class="si" data-p="historico"><span class="ic">📜</span>Histórico</button>
  <div class="gp">FERRAMENTAS</div>
  <button class="si" data-p="ferramentas"><span class="ic">🛠️</span>Backup e testes</button>
  <div class="gp">SISTEMA</div>
  <button class="si" data-p="wifi"><span class="ic">📶</span>Wi-Fi</button>
  <button class="si" data-p="config"><span class="ic">⚙️</span>Configurações</button>
  <button class="si" data-p="debug"><span class="ic">🐞</span>Debug</button>
  <div class="wifi" id="wifiSide"></div>
 </nav>
 <div class="main">
  <div class="top"><h2 id="titulo">Painel</h2><span class="sp"></span><span class="pill hide-m" id="auto"></span><button class="btn" id="ler">Ler agora</button></div>

  <div class="content pg" id="p-painel">
   <div class="hd"><div class="ic">🔋</div><div><h3 id="modelo">—</h3><p id="sub">Procurando bateria…</p></div></div>
   <div id="semBat" class="vazio">Encaixe uma bateria Makita 18V LXT para ler.</div>
   <div id="comBat" style="display:contents">
    <div class="row">
     <div class="card kpi"><div class="l">Tensão</div><div class="v" id="kV">—</div><div class="l" id="kV2"></div></div>
     <div class="card kpi"><div class="l">Cargas</div><div class="v" id="kC">—</div><div class="l">ciclos registrados</div></div>
     <div class="card kpi"><div class="l">Carga estimada</div><div class="v" id="kP">—</div><div class="l">pela tensão das células</div></div>
     <div class="card kpi"><div class="l">Temperatura</div><div class="v" id="kT">—</div><div class="l" id="kT2"></div></div>
    </div>
    <div class="row">
     <div class="card" style="flex:2"><h4>🔋 Células <span class="badge ok" id="dif" style="margin-left:auto"></span></h4><div class="cells" id="cells1"></div></div>
     <div class="card" style="display:flex;flex-direction:column;align-items:center;gap:10px"><h4 style="align-self:flex-start">❤️ Saúde</h4><div class="ring" id="ring"><div id="ringV">—</div></div><span style="color:var(--mut);font-size:13px;text-align:center" id="ringT"></span></div>
    </div>
   </div>
  </div>

  <div class="content pg" id="p-celulas">
   <div class="card"><h4>🔋 Tensão de cada célula <span class="badge ok" id="dif2" style="margin-left:auto"></span></h4><div class="cells" id="cells2" style="height:240px"></div></div>
   <div class="card"><table id="tabCel"></table></div>
  </div>

  <div class="content pg" id="p-detalhes">
   <div class="card"><h4>🧾 Detalhes da bateria</h4><dl id="det"></dl></div>
   <div class="card"><h4>🔢 Memória lida (32 bytes)</h4><div class="log" style="height:auto" id="raw">—</div></div>
  </div>

  <div class="content pg" id="p-historico">
   <div class="card"><h4>📜 Últimas baterias lidas <button class="btn sec" style="margin-left:auto" id="apagaHist">Apagar histórico</button></h4><table id="tabHist"></table></div>
  </div>

  <div class="content pg" id="p-ferramentas">
   <div class="card"><h4>💾 Backup da memória <button class="btn" style="margin-left:auto" id="fazBkp">Salvar backup agora</button></h4>
    <p style="color:var(--mut);margin:0 0 10px">Guarda na C3 os 40 bytes lidos da bateria (ROM ID + memória). Só lê: não grava nada na bateria.</p><table id="tabBkp"></table></div>
   <div class="tools">
    <button class="tool" id="ledOn">💡<b>Acender LEDs da bateria</b><small>Modo de teste; não muda a memória</small></button>
    <button class="tool" id="ledOff">🌑<b>Apagar LEDs da bateria</b><small>Volta ao normal</small></button>
    <div class="tool w">🔓<b>Destravar · em breve</b><small>Grava na bateria. Só depois de testado, com backup antes.</small></div>
    <div class="tool w">🧹<b>Zerar contadores · em breve</b><small>Backup automático + confirmação dupla.</small></div>
   </div>
  </div>

  <div class="content pg" id="p-wifi">
   <div class="card"><h4>📶 Rede do aparelho</h4>
    <div class="grid2">
     <label class="f">Nome da rede<input id="wSsid" maxlength="32"></label>
     <label class="f">Senha nova (deixe vazio para manter)<input id="wSenha" type="password" minlength="8" maxlength="63" placeholder="••••••••"></label>
     <label class="f">Endereço IP<input id="wIp"></label>
     <label class="f">Wi-Fi<select id="wLig"><option value="1">ligado</option><option value="0">desligado</option></select></label>
    </div><br><button class="btn" id="salvaWifi">Salvar e reiniciar o Wi-Fi</button>
    <p style="color:var(--mut);font-size:13px">Depois de salvar, conecte de novo na rede com o nome e a senha novos. Se esquecer, use Configurações › Restaurar no aparelho.</p></div>
  </div>

  <div class="content pg" id="p-config">
   <div class="card"><h4>⚙️ Configurações do aparelho</h4><div class="grid2" id="cfgs"></div><br><button class="btn" id="salvaCfg">Salvar</button></div>
   <div class="card"><h4>ℹ️ Sobre</h4><dl id="sobre"></dl></div>
  </div>

  <div class="content pg" id="p-debug">
   <div class="card"><h4>📟 Tela do aparelho ao vivo</h4>
    <canvas id="espelho" width="128" height="64" style="width:100%;max-width:512px;image-rendering:pixelated;background:#000;border-radius:8px;display:block"></canvas>
    <div style="display:flex;gap:8px;flex-wrap:wrap;margin-top:12px">
     <button class="btn sec" data-k="menos">⟲ Girar</button><button class="btn sec" data-k="mais">Girar ⟳</button>
     <button class="btn sec" data-k="aperta">Apertar</button><button class="btn sec" data-k="volta">BACK</button><button class="btn sec" data-k="confirma">CONFIRM</button></div></div>
   <div class="card"><h4>🐞 Debug <span style="margin-left:auto;display:flex;gap:8px"><button class="btn sec" id="maior">A+</button><button class="btn sec" id="menor">A−</button><button class="btn sec" id="copiar">Copiar</button><button class="btn sec" id="limpar">Limpar</button></span></h4><div class="log" id="log"></div></div>
   <div class="card"><h4>🔌 Teste da linha</h4><button class="btn sec" id="diag">Medir DATA/ENABLE</button><div class="log" style="height:auto;margin-top:10px" id="diagR">—</div></div>
  </div>
 </div>
</div>
<div class="tabs"><button data-p="painel"><span>📊</span>Painel</button><button data-p="historico"><span>📜</span>Histórico</button><button data-p="ferramentas"><span>🛠️</span>Ferram.</button><button data-p="wifi"><span>📶</span>Wi-Fi</button><button data-p="config"><span>⚙️</span>Config.</button><button data-p="debug"><span>🐞</span>Debug</button></div>
<div class="toast" id="toast"></div>
<script>
const $=id=>document.getElementById(id),N=(v,d=2)=>Number(v).toFixed(d).replace('.',',');
const TIT={painel:'Painel',celulas:'Células',detalhes:'Detalhes',historico:'Histórico',ferramentas:'Backup e testes',wifi:'Wi-Fi',config:'Configurações',debug:'Debug'};
const OPC={brilho:['Brilho da tela',['25%','50%','75%','100%']],bipe:['Bipe',['ligado','só alertas','mudo']],led:['LED',['desligado','ligado']],leitura:['Leitura automática',['1 s','3 s','10 s','manual']],apagar:['Apagar a tela',['2 min','5 min','10 min','nunca']],estilo:['Estilo do menu',['lista','carrossel']]};
let E=null,seq=0,cfgFeito=false,wifiFeito=false;
function toast(m){const t=$('toast');t.textContent=m;t.style.display='block';clearTimeout(t._t);t._t=setTimeout(()=>t.style.display='none',2600)}
async function post(u,dados){const r=await fetch(u,{method:'POST',body:new URLSearchParams(dados||{})});let j={};try{j=await r.json()}catch(e){}if(j.msg&&j.msg!='ok')toast(j.msg);return j}
function ir(p){document.querySelectorAll('.pg').forEach(e=>e.classList.toggle('on',e.id=='p-'+p));document.querySelectorAll('[data-p]').forEach(b=>b.classList.toggle('on',b.dataset.p==p));$('titulo').textContent=TIT[p];location.hash=p;if(p=='historico')hist();if(p=='ferramentas')bkps()}
document.querySelectorAll('[data-p]').forEach(b=>b.onclick=()=>ir(b.dataset.p));
function celulas(el,b,alto){const c=b.celulas,mn=Math.min(...c);el.innerHTML=c.map((v,i)=>`<div class="cell ${v==mn?'min':''}"><div class="tb"><i style="height:${Math.max(3,Math.min(100,(v-3)/1.2*100))}%"></i></div><b>${N(v,3)}</b>C${i+1}</div>`).join('')}
function fab(s){return s?s.slice(8,10)+'/'+s.slice(5,7)+'/'+s.slice(0,4):'—'}
function desenhar(){
 const b=E.bateria,w=E.wifi;$('ver').textContent='18V LXT · v'+E.versao;
 $('wifiSide').innerHTML=`<span class="dot ${w.ligado?'':'off'}"></span>${w.ssid} · ${w.ip}<br>${w.clientes} aparelho(s) conectado(s)`;
 $('auto').textContent=E.lendo?'🔄 lendo…':'🔄 leitura automática · '+OPC.leitura[1][E.config.leitura];
 $('semBat').style.display=b.presente?'none':'';$('comBat').style.display=b.presente?'contents':'none';
 if(!b.presente){$('modelo').textContent='Sem bateria';$('sub').textContent='Procurando bateria…';return}
 const ruim=b.travada||b.erro;
 $('modelo').innerHTML=`${b.modelo} <span class="badge ${ruim?'ruim':'ok'}">${b.travada?'TRAVADA':b.erro?'ERRO '+b.erro:'OK · destravada'}</span>`;
 $('sub').textContent=`Lida há ${Math.round(b.lidaHaMs/1000)} s · fabricada em ${fab(b.fabricacao)}`;
 $('kV').textContent=N(b.tensao)+' V';$('kV2').textContent='5 células · '+N(b.tensao/5)+' V média';$('kC').textContent=b.cargas;$('kP').textContent=b.carga+'%';
 $('kT').textContent=N(b.tempCelulas,0)+' °C';$('kT2').textContent='MOSFET '+N(b.tempMosfet,1)+' °C';
 const dmv=Math.round(b.diferenca*1000),db=`diferença ${dmv} mV`;['dif','dif2'].forEach(i=>{$(i).textContent=db;$(i).className='badge '+(dmv>20?'ruim':'ok')});
 celulas($('cells1'),b);celulas($('cells2'),b);
 $('tabCel').innerHTML='<tr><th>Célula</th><th>Tensão</th><th>Diferença para a maior</th></tr>'+b.celulas.map((v,i)=>`<tr><td>C${i+1}</td><td>${N(v,3)} V</td><td>${Math.round((Math.max(...b.celulas)-v)*1000)} mV</td></tr>`).join('');
 const cor=b.saude>=70?'var(--gr)':b.saude>=40?'var(--ye)':'var(--rd)';$('ring').style.background=`conic-gradient(${cor} 0 ${b.saude}%,#1c0d46 0)`;$('ringV').textContent=b.saude+'%';
 $('ringT').textContent=(b.cargas<100?'poucas cargas':b.cargas<300?'uso médio':'muito usada')+' · '+(dmv<=20?'células equilibradas':'células desequilibradas');
 $('det').innerHTML=[['Modelo',b.modelo],['Fabricação',fab(b.fabricacao)],['Capacidade',N(b.capacidade,1)+' Ah'],['Cargas',b.cargas],['Código de erro',b.erro],['Travada',b.travada?'sim':'não'],['ROM ID',b.romId]].map(([a,v])=>`<dt>${a}</dt><dd>${v}</dd>`).join('');
 $('raw').textContent=b.raw;
}
function formularios(){
 if(!cfgFeito){cfgFeito=true;$('cfgs').innerHTML=Object.entries(OPC).map(([k,[n,o]])=>`<label class="f">${n}<select id="c_${k}">${o.map((t,i)=>`<option value="${i}">${t}</option>`).join('')}</select></label>`).join('');for(const k in OPC)$('c_'+k).value=k=='led'?(E.config.led?1:0):E.config[k]}
 if(!wifiFeito){wifiFeito=true;$('wSsid').value=E.wifi.ssid;$('wIp').value=E.wifi.ip;$('wLig').value=E.wifi.ligado?1:0}
 const s=Math.floor(E.ligadoMs/1000);$('sobre').innerHTML=[['Versão',E.versao],['Ligado há',`${Math.floor(s/3600)}h ${Math.floor(s/60)%60}min`],['Memória livre',Math.round(E.memoriaLivre/1024)+' KB'],['Leituras boas',E.leituras],['Falhas',E.falhas],['Código','github.com/Lelisvaldo/makita-obi']].map(([a,v])=>`<dt>${a}</dt><dd>${v}</dd>`).join('');
}
let falhasRede=0;async function estado(){try{E=await (await fetch('/api/estado')).json();falhasRede=0;desenhar();formularios();if(E.logSeq!=seq)log()}catch(e){if(++falhasRede>1)$('sub').textContent='Sem conexão com o aparelho…'}}
async function log(){const j=await (await fetch('/api/log?desde='+seq)).json();const el=$('log'),fim=el.scrollTop+el.clientHeight>=el.scrollHeight-5;
 j.linhas.forEach(l=>{const d=document.createElement('div');d.textContent=l;if(/TRAVADA|erro|falh/i.test(l))d.style.color='var(--rd)';else if(/encaixada|salvo|pronto/i.test(l))d.style.color='var(--gr)';el.appendChild(d)});seq=j.seq;if(fim)el.scrollTop=el.scrollHeight}
function quando(t){return t?new Date(t*1000).toLocaleString('pt-BR',{day:'2-digit',month:'2-digit',hour:'2-digit',minute:'2-digit'}):'—'}
async function hist(){const j=await (await fetch('/api/historico')).json();$('tabHist').innerHTML=j.itens.length?'<tr><th>Quando</th><th>Modelo</th><th>Cargas</th><th>Tensão</th><th>Saúde</th></tr>'+j.itens.map(i=>`<tr><td>${quando(i.quando)}</td><td>${i.modelo}</td><td>${i.cargas}</td><td>${N(i.tensao)} V</td><td>${i.saude}%</td></tr>`).join(''):'<tr><td class="vazio">Nenhuma bateria lida ainda.</td></tr>'}
async function bkps(){const j=await (await fetch('/api/backups')).json();$('tabBkp').innerHTML=j.itens.length?'<tr><th>Nº</th><th>Quando</th><th>Modelo</th><th>Cargas</th><th></th></tr>'+j.itens.map(i=>`<tr><td>#${i.numero}</td><td>${quando(i.quando)}</td><td>${i.modelo}</td><td>${i.cargas}</td><td><a class="btn sec" style="text-decoration:none;padding:6px 10px" href="/api/backup.bin?numero=${i.numero}">⬇️ .bin</a></td></tr>`).join(''):'<tr><td class="vazio">Nenhum backup ainda.</td></tr>'}
$('ler').onclick=()=>post('/api/ler');
$('apagaHist').onclick=async()=>{if(confirm('Apagar todo o histórico?')){await post('/api/historico/apagar');hist()}};
$('fazBkp').onclick=async()=>{const j=await post('/api/backup');if(j.ok){toast('Backup #'+j.numero+' salvo');bkps()}};
$('ledOn').onclick=()=>post('/api/leds',{ligar:1});$('ledOff').onclick=()=>post('/api/leds',{ligar:0});
$('salvaCfg').onclick=()=>{const d={};for(const k in OPC)d[k]=$('c_'+k).value;post('/api/config',d)};
$('salvaWifi').onclick=()=>{const s=$('wSenha').value;if(s&&s.length<8)return toast('A senha precisa de 8 caracteres ou mais');if(confirm('Salvar? O Wi-Fi vai reiniciar e você precisa conectar de novo.'))post('/api/wifi',{ssid:$('wSsid').value,senha:s,ip:$('wIp').value,ligado:$('wLig').value})};
let fonte=15;$('maior').onclick=()=>{fonte+=2;$('log').style.fontSize=fonte+'px'};$('menor').onclick=()=>{fonte=Math.max(11,fonte-2);$('log').style.fontSize=fonte+'px'};
$('copiar').onclick=()=>{navigator.clipboard&&navigator.clipboard.writeText($('log').innerText).then(()=>toast('Copiado'))};$('limpar').onclick=()=>{$('log').innerHTML=''};
$('diag').onclick=async()=>{$('diagR').textContent='Medindo…';const j=await (await fetch('/api/diag')).json();$('diagR').textContent=`DATA em repouso: ${j.dataMv} mV ${j.dataOk?'✓':'✗ (deveria ser ~3000)'}\nENABLE em repouso: ${j.enableMv} mV\nDATA com ENABLE ligado: ${j.dataMvComEnable} mV\nRespostas da bateria: ${j.presencas} de 5`};
document.querySelectorAll('[data-k]').forEach(b=>b.onclick=()=>fetch('/api/tecla',{method:'POST',body:new URLSearchParams({k:b.dataset.k})}).then(espelho));
async function espelho(){if(!$('p-debug').classList.contains('on'))return;try{const d=new Uint8Array(await (await fetch('/api/tela')).arrayBuffer()),c=$('espelho').getContext('2d'),im=c.createImageData(128,64);
 for(let p=0;p<8;p++)for(let x=0;x<128;x++){const b=d[p*128+x];for(let k=0;k<8;k++){const i=((p*8+k)*128+x)*4,on=b>>k&1;im.data[i]=on?215:0;im.data[i+1]=on?240:0;im.data[i+2]=on?255:0;im.data[i+3]=255}}c.putImageData(im,0,0)}catch(e){}}
setInterval(espelho,400);
post('/api/hora',{t:Math.floor(Date.now()/1000)});
ir((location.hash||'#painel').slice(1)in TIT?(location.hash||'#painel').slice(1):'painel');estado();setInterval(estado,2000);
</script></body></html>
)PAG";
