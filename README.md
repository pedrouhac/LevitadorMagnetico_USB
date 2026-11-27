# Levitador Magnético USB

Códigos para **Arduino Uno** de controle PWM (8 bits, `0`–`255`) no **Pino 11** para acionar a bobina de um levitador magnético com fonte USB externa de `5V` e transistor NPN **BC548**.

## Circuito e Ligações
* **Pino 11 (PWM):** Resistor de `220 Ω` → **Base** (centro) do **BC548**.
* **Bobina:** Um lado em `+5V` (fonte USB / pino `5V`) e o retorno exclusivamente no **Coletor** do **BC548**.
* **Emissor do BC548:** Ligado ao **`GND` comum** (interligado ao `GND` do Arduino e ao negativo da fonte USB).
* **Serial:** `9600` baud.

> Garanta o **terra comum (`GND`)** entre fonte, protoboard e Arduino antes de energizar.

## Arquivos
* **`LevitadorMagnetico_Manual.ino`:** Define uma tensão de `0.00V` a `tensaoMax` (`5.0V`) via **Monitor Serial** e mantém o valor fixo até o próximo envio.
* **`LevitadorMagnetico.ino`:** Faz varredura contínua de subida (`0` → `255`) e descida (`255` → `0`) no PWM, exibindo PWM e tensão aproximada a cada passo (`passo = 5`, `intervaloMs = 40`).

## Como Usar
1. Conecte o Arduino Uno via USB e selecione a placa e a porta na **Arduino IDE**.
2. Abra `LevitadorMagnetico_Manual.ino` ou `LevitadorMagnetico.ino` e clique em **Carregar**.
3. Abra o **Monitor Serial** em **`9600` baud** para acompanhar os valores (e enviar a tensão desejada no modo manual).