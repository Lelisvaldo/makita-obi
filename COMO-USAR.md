# Makita OBI: como usar (versão 0.2.0)

Esta versão **só lê** a bateria. Destravar e zerar aparecem no menu como "em breve".

<img src="previa/telas-reais-0.2.0.png" width="100%">

*As telas acima foram capturadas do aparelho de verdade, pelo espelho do site.*

## 🎛️ Controles

| Controle | Na tela inicial | Nos menus |
|---|---|---|
| **Girar** | Abre os atalhos: Células, Temperaturas, Saúde e Detalhes | Anda pela lista |
| **Apertar o giratório** | Abre o **Menu** | Entra no item ou troca o valor |
| **BACK** | — | Volta |
| **CONFIRM** | Lê a bateria na hora | Nas telas de "segure", segure para confirmar |

**LED:** verde = bateria OK · vermelho + 2 bipes graves = travada ou com erro · apagado = sem bateria.

## 🌳 Menu

| Menu | O que tem |
|---|---|
| 📊 **Bateria** | Células, Temperaturas, Saúde, Detalhes |
| 📜 **Histórico** | Últimas 20 baterias lidas · Apagar tudo (segure CONFIRM 2 s) |
| 🛠️ **Ferramentas** | Backup (salvar e ver) · Destravar (em breve) · Zerar (em breve) · LEDs da bateria (teste) |
| 📶 **Wi-Fi** | Status + QR code · Ligar/desligar · Nome · Senha · Endereço IP |
| ⚙️ **Configurações** | Brilho · Bipe · LED · Leitura automática · Apagar tela · Estilo do menu (lista ou carrossel) · Restaurar padrão |
| ℹ️ **Sobre** | Versão, memória, tempo ligado, leituras · Teste de botões, LED e bipe |

### Editar nome, senha e IP só com o botão

| Ação | Nome e senha | Endereço IP |
|---|---|---|
| Girar | Escolhe a letra | Muda o número destacado |
| Apertar | Acrescenta a letra | Vai para o próximo bloco |
| BACK | Apaga a última letra (vazio: sai) | Sai sem salvar |
| Segurar CONFIRM | **Salva** (o Wi-Fi reinicia) | **Salva** (o Wi-Fi reinicia) |

**Restaurar padrão:** Configurações › Restaurar, e **segure BACK por 10 s** com o aparelho já ligado. Volta o Wi-Fi para `Makita-OBI` / `12345678` / `192.168.4.1`.

> Não segure nenhum botão **na hora de ligar**: BACK e CONFIRM ficam em pinos de partida da C3 e ela entraria em modo de gravação.

## 🌐 Site (PC e celular)

| | |
|---|---|
| **Rede Wi-Fi** | `Makita-OBI` |
| **Senha** | `12345678` |
| **Endereço** | http://192.168.4.1 |

O celular continua com a internet dele, porque a rede do aparelho não oferece saída para a internet.

| Página | O que faz |
|---|---|
| Painel | Tensão, cargas, carga estimada, temperatura, células e saúde |
| Células · Detalhes | Tabela das células, dados da bateria e os 32 bytes lidos |
| Histórico | Baterias lidas, com data e hora (o site acerta o relógio do aparelho) |
| Backup e testes | Salvar backup, **baixar o `.bin`**, acender e apagar os LEDs da bateria |
| Wi-Fi · Configurações | As mesmas opções do aparelho |
| Debug | **Tela do aparelho ao vivo** com botões remotos, registro com letra ajustável e teste da linha DATA/ENABLE |

## 🧮 De onde vêm os números

| Número | Como é calculado |
|---|---|
| **Carga %** | Estimada pela tensão média das células (curva típica de Li-ion). Não é medida pela bateria |
| **Saúde %** | Nota nossa: começa em 100 e desconta cargas (1 ponto a cada 10), desequilíbrio acima de 20 mV, erro, trava e temperatura acima de 50 °C |
| **Leitura conferida** | Os dados e as tensões são lidos **duas vezes** e só valem se baterem |

## ✅ Teste sugerido

- [ ] Ligar: aparece a partida com a bateria enchendo e depois a tela inicial.
- [ ] Tirar e pôr a bateria: aparecem "Encaixe a bateria", um bipe e o LED verde.
- [ ] Girar na tela inicial: Células › Temperaturas › Saúde › Detalhes.
- [ ] Apertar: abre o menu. Testar o carrossel em Configurações › Estilo menu.
- [ ] Celular na rede `Makita-OBI`: abrir http://192.168.4.1, ver o painel e o Debug com a tela ao vivo.
- [ ] Ferramentas › Backup › Salvar agora, e baixar o `.bin` pelo site.
