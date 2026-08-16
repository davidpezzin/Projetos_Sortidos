# Recruiter Portfolio Labs

Coleção de projetos curtos, independentes e demonstráveis. Cada pasta foi pensada como um repositório próprio: tem objetivo claro, instruções para executar e decisões técnicas que podem ser discutidas em entrevista.

| Projeto | Área | Demonstra |
| --- | --- | --- |
| `arduino-greenhouse-controller` | IoT/embarcados | Leitura de sensores, regras de segurança e acionamento de relés |
| `arduino-rfid-access` | IoT/segurança | Máquina de estados, lista de permissões e auditoria serial |
| `inventory-api` | Back-end | API HTTP sem dependências, validação e persistência JSON |
| `delivery-route-planner` | Algoritmos | Menor caminho, modelagem de grafos e CLI |
| `log-insights` | Dados/observabilidade | Análise de logs JSONL, percentil e relatórios |
| `habit-dashboard` | Front-end | Interface responsiva, acessibilidade e armazenamento local |

## Como usar

Os três projetos Python não dependem de pacotes externos. Para executar os testes de cada um, entre em sua pasta e rode:

```powershell
python -m unittest discover -s tests -v
```

Os projetos Arduino usam sketches e bibliotecas C++ separados para facilitar testes e revisão. Abra o arquivo `.ino` correspondente na Arduino IDE, instale as bibliotecas indicadas no README do projeto e ajuste os pinos ao seu circuito.

## Publicação recomendada

Publique cada pasta como um repositório separado, com uma pequena demonstração em vídeo e fotos do circuito quando aplicável. Use commits que representem etapas reconhecíveis, como `feat: implementa regra de irrigação` ou `test: cobre cenário de tanque vazio`.

> A qualidade do histórico e a capacidade de explicar decisões técnicas valem muito mais para recrutadores do que volume de quadradinhos no GitHub.
