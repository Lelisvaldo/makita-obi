# Como contribuir

Toda ajuda é bem-vinda: testes com outros modelos de bateria, correções, traduções e ideias.

## 🐞 Achou um problema?

Abra uma *issue* com:

| O que mandar | Exemplo |
|---|---|
| Modelo da bateria | BL1830B, BL1850B, BL1860B… |
| O que aconteceu | "a leitura falha", "capacidade errada" |
| Saída do serial ou do Debug do site | copie e cole o texto (botão Copiar no Debug) |
| `/api/diag` | abra `http://192.168.4.1/api/diag` e cole o resultado |

## 🔋 Testou com outra bateria?

Isso ajuda muito. Mande o modelo e o resultado de `http://192.168.4.1/api/read`. O campo `raw` tem a memória da bateria, que ajuda a mapear os campos.

## 🛠️ Mandar código

1. Faça um *fork* e crie um *branch*.
2. Compile com `pio run -e esp32c3_web` antes de mandar.
3. **Nada que grave na bateria sem backup antes e conferência depois.**
4. Descreva no *pull request* o que mudou e como testou.

## 📏 Combinados

- Documentação em português do Brasil. Resumo em inglês é bem-vindo.
- Seja gentil e paciente: projeto feito nas horas vagas.
- Ao contribuir, você aceita que o seu código saia sob a licença MIT do projeto.
