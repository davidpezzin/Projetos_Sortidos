# Controlador de Estufa Inteligente

Firmware para uma estufa pequena que mede temperatura e umidade do solo, liga uma bomba de irrigação quando necessário e aciona ventilação em calor excessivo. A regra de controle fica isolada em C++ puro, o que torna a lógica simples de revisar e testar fora da placa.

## Componentes

- Arduino Uno ou Nano
- DHT22 (temperatura)
- Sensor capacitivo de umidade do solo
- Chave bóia para nível mínimo de água
- Módulo relé de 2 canais (bomba e ventilador)

## Instalação

1. Instale a biblioteca **DHT sensor library** (Adafruit) pela Arduino IDE.
2. Abra `greenhouse_controller.ino` e ajuste os pinos e os limites em `ControlPolicy.h`.
3. Mantenha os relés desligados durante a montagem; confirme no Monitor Serial antes de conectar cargas.

## Cenários importantes

- Solo seco + reservatório cheio → irriga.
- Reservatório vazio → bloqueia a bomba e gera alarme.
- Sensor inválido ou fora de faixa → entra em modo seguro: bomba desligada, ventilador e alarme ligados.

## O que discutir em entrevista

Separação entre hardware e regra de negócio, comportamento fail-safe e calibração do sensor de solo (os valores analógicos variam por modelo e substrato).
