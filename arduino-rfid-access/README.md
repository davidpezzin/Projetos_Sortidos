# Controle de Acesso RFID

Fechadura didática com cartões RFID autorizados, servo motor e registro de acessos no Monitor Serial. A decisão de autorização está separada da leitura física do cartão.

## Componentes

- Arduino Uno ou Nano
- Leitor RC522 (SPI)
- Servo SG90
- Buzzer e LED opcional

## Instalação

1. Instale as bibliotecas **MFRC522** e **Servo** pela Arduino IDE.
2. Conecte o RC522 aos pinos SPI da sua placa e ajuste `SS_PIN`, `RST_PIN` e `SERVO_PIN` se necessário.
3. Leia a UID de um cartão no Monitor Serial e inclua-a em `AccessPolicy.h`.

## Comportamento seguro

A fechadura inicia travada, re-trava após cinco segundos e não libera cartões desconhecidos. Em produção, cartões UID não bastam: use autenticação criptográfica e um log remoto protegido.
