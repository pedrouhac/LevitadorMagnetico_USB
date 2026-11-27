// Controle manual de tensão em Volts via Monitor Serial - Pino 11
// Bobina: Pino 11 -> Resistor 220 Ohms -> Base do BC548

const int pinoBobina = 11;
const float tensaoMax = 5.0; // Ajuste aqui se sua fonte de referência for diferente (ex.: 5.0V)

int potenciaPWM = 0;
float tensaoAtual = 0.0;

void mostrarEstado() {
  Serial.print("Tensao definida: ");
  Serial.print(tensaoAtual, 2);
  Serial.print("V | PWM: ");
  Serial.println(potenciaPWM);
}

void setup() {
  pinMode(pinoBobina, OUTPUT);
  analogWrite(pinoBobina, potenciaPWM);

  Serial.begin(9600);
  Serial.println("Controle manual por tensao pronto!");
  Serial.println("Digite a tensao em Volts (ex.: 0, 1.5, 2.5, 3.75, 5) e aperte Enter.");
  mostrarEstado();
}

void loop() {
  if (Serial.available() > 0) {
    float tensaoDigitada = Serial.parseFloat();

    // Limpa caracteres restantes no buffer serial (como '\n' ou '\r')
    while (Serial.available() > 0) {
      Serial.read();
    }

    tensaoAtual = constrain(tensaoDigitada, 0.0, tensaoMax);
    potenciaPWM = (int)round((tensaoAtual / tensaoMax) * 255.0);
    potenciaPWM = constrain(potenciaPWM, 0, 255);

    // Recalcula a tensão real correspondente ao passo discreto do PWM (0..255)
    tensaoAtual = (potenciaPWM / 255.0) * tensaoMax;

    analogWrite(pinoBobina, potenciaPWM);
    mostrarEstado();
  }

  delay(20);
}