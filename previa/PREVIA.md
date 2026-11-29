# Makita OBI: prévia do menu e do site

**Ainda não foi gravado nada.** Isto é só para você aprovar ou pedir mudanças. Atualizado em 29/11/2026.

## 📟 Telas do aparelho

Desde 29/11/2026, todas as telas são desenhadas em **128×64 pixels reais** com **as fontes do firmware** (U8g2). O que aparece aqui é o que vai aparecer no módulo.

### Tela inicial: 7 versões para escolher

<img src="tela-inicial.png" width="100%">

### Menu e demais telas (18)

<img src="tela-oled.png" width="100%">

**Com animação:** abra [tela-inicial.html](tela-inicial.html) e [tela-oled.html](tela-oled.html) no navegador.

## 🌐 Site (PC e celular)

Usa o mesmo visual do File Explorer (Files-Lab).

<img src="site.png" width="100%">

Para ver interativo, abra o arquivo [site.html](site.html).

## 📝 Observações

| Assunto | Como fica |
|---|---|
| **Ícones na tela OLED** | Na prévia aparecem como emoji. No aparelho viram ícones de pixel (8×8 ou 12×12) desenhados no mesmo estilo |
| **Animações** | Barra de carga na partida, ícone do Wi-Fi piscando enquanto liga, barra de seleção deslizando no menu, barra de "segure" e anel da saúde |
| **Saúde (%)** | Estimativa nossa, calculada pelas cargas, pela diferença entre células e pelos erros. Não é um número da Makita |
| **Site e aparelho** | Fazem as mesmas coisas. Uma mudança feita pelo site (ex.: senha do Wi-Fi) também aparece no menu do aparelho |
| **Configurações salvas** | Ficam na memória da C3 e sobrevivem ao desligar |
| **Restaurar padrão** | Segurando BACK com o aparelho **já ligado**. Segurar botão na hora de ligar faz a C3 entrar em modo de gravação |
| **Espaço na C3** | O firmware atual já usa 85% da área de programa. Para caber o site novo, a memória vai ser redistribuída (tira o espaço reservado para atualização pelo Wi-Fi, que não usamos) e o site vai compactado |

## 🚦 Ordem de execução

| Fase | O que entra | Grava na bateria? |
|---|---|---|
| **1** | Partida animada, tela inicial, menu completo, telas de leitura, Wi-Fi configurável (nome, senha, IP e QR), configurações, site novo, debug com letra grande | ❌ Não |
| **2** | Backup da memória da bateria e histórico das leituras | ❌ Não |
| **3** | Destravar | ⚠️ Sim |
| **4** | Zerar contadores | ⚠️ Sim. Primeiro teste numa bateria que você aceite perder |

As fases 3 e 4 aparecem no menu desde a fase 1, mas com o aviso "em breve" até serem feitas e testadas.
