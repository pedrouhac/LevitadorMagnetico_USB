// Ciclo automatico de subida e descida com tensao aproximada - Pino 11
// Bobina: Pino 11 -> Resistor 220 Ohms -> Base do BC548

const int pinoBobina = 11;

int potenciaPWM = 0;      // 0 = 0.00V | 255 = ~5.00V
int passo = 5;            // Incremento/decremento por etapa
int intervaloMs = 40;     // Tempo entre cada passo (em ms)

void setup() {
  pinMode(pinoBobina, OUTPUT);
  analogWrite(pinoBobina, potenciaPWM);

  Serial.begin(9600);
  Serial.println("Ciclo automatico iniciado!");
}

void loop() {
  analogWrite(pinoBobina, potenciaPWM);

  float tensaoAprox = (potenciaPWM / 255.0) * 5.0;
  Serial.print("PWM: ");
  Serial.print(potenciaPWM);
  Serial.print(" | Tensao aprox.: ");
  Serial.print(tensaoAprox, 2);
  Serial.println("V");

  potenciaPWM += passo;

  if (potenciaPWM >= 255) {
    potenciaPWM = 255;
    passo = -abs(passo);
  } else if (potenciaPWM <= 0) {
    potenciaPWM = 0;
    passo = abs(passo);
  }

  delay(intervaloMs);
}