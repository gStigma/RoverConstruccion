#ifndef ENCODER_H
#define ENCODER_H

#define Nmotores 4

// ****
// ORDEN DE LLANTAS
// ****
// [0] Front Right (FR)
// [1] Back Right  (BR)
// [2] Front Left  (FL)
// [3] Back Left   (BL)

const int enca[] = {32, 33, 34, 35};
const int encb[] = {36, 39, 25, 26};

// ****
// VARIABLES DE POSICIÓN
// ****
volatile long posi[Nmotores] = {0,0,0,0};   // contador de pulsos (ISR)

// ****
// VARIABLES PARA VELOCIDAD
// ****
long pos_prev[Nmotores] = {0,0,0,0};        // pulsos anteriores
float vel[Nmotores] = {0,0,0,0};            // velocidad rad/s
float vel_prev[Nmotores] = {0,0,0,0};       // para filtro

// ****
// PARÁMETROS DEL ENCODER
// ****
const int pulsosPorVueltaMotor = 7;
const int relacion = 30;
const int PPR = pulsosPorVueltaMotor * relacion; // pulsos por vuelta rueda

// ****
// PROTOTIPO
// ****
void leerEncoder(int j);

// ****
// SETUP
// ****
void setupEncoder() {
  for (int i = 0; i < Nmotores; i++) {
    pinMode(enca[i], INPUT);
    pinMode(encb[i], INPUT);
  }

  attachInterrupt(digitalPinToInterrupt(enca[0]), [] { leerEncoder(0); }, RISING);
  attachInterrupt(digitalPinToInterrupt(enca[1]), [] { leerEncoder(1); }, RISING);
  attachInterrupt(digitalPinToInterrupt(enca[2]), [] { leerEncoder(2); }, RISING);
  attachInterrupt(digitalPinToInterrupt(enca[3]), [] { leerEncoder(3); }, RISING);
}

// ****
// CÁLCULO DE VELOCIDAD
// ****
void loopEncoder(float dt) {

  if (dt <= 0) return;

  noInterrupts();

  for (int i = 0; i < Nmotores; i++) {

    long pos_actual = posi[i];
    long delta = pos_actual - pos_prev[i];

    pos_prev[i] = pos_actual;

    // -------------------------
    // Pulsos → rad/s
    // -------------------------
    float w = (delta * 2.0 * PI) / (PPR * dt);

    // -------------------------
    // FILTRO (suaviza ruido)
    // -------------------------
    vel[i] = 0.7 * vel_prev[i] + 0.3 * w;
    vel_prev[i] = vel[i];

    // -------------------------
    // PROTECCIÓN (ruido extremo)
    // -------------------------
    if (abs(vel[i]) > 100.0) {
      vel[i] = 0;
    }
  }

  interrupts();
}

// ****
// ISR ENCODER
// ****
void leerEncoder(int j) {

  int a = digitalRead(enca[j]);
  int b = digitalRead(encb[j]);

  if (a == b)
    posi[j]++;
  else
    posi[j]--;
}

#endif
