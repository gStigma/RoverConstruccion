#ifndef MOTORES_H 
#define MOTORES_H

#include <Arduino.h>

// ****
// CONFIGURACIÓN 4 MOTORES BTS7960
// ****

// Pines SEGÚN TU TABLA
const int RPWM[] = {19, 5, 16, 22};
const int LPWM[] = {18, 17, 4, 23};

// Enable común
const int ENABLE_PIN = 13;

// Parámetros PWM
const int freq = 20000;
const int resolution = 8;

// ****
// SETUP
// ****
void setupMotores() {

  pinMode(ENABLE_PIN, OUTPUT);
  digitalWrite(ENABLE_PIN, HIGH);

  for (int i = 0; i < 4; i++) {

    // Attach PWM directamente al pin (API nueva)
    ledcAttach(RPWM[i], freq, resolution);
    ledcAttach(LPWM[i], freq, resolution);
  }
}

// ****
// CONTROL INDIVIDUAL
// ****
void setMotor(int i, float pwmVal, int dir) {

  pwmVal = constrain(pwmVal, 0, 255);

  if (dir > 0) {
    // ADELANTE
    ledcWrite(RPWM[i], pwmVal);
    ledcWrite(LPWM[i], 0);
  } else {
    // ATRÁS
    ledcWrite(RPWM[i], 0);
    ledcWrite(LPWM[i], pwmVal);
  }
}

// ****
// CONTROL DIFERENCIAL
// ****
void moverRobot(float pwmD, float pwmI, int dirD, int dirI) {

  // Derecha
  setMotor(0, pwmD, dirD);
  setMotor(1, pwmD, dirD);

  // Izquierda
  setMotor(2, pwmI, dirI);
  setMotor(3, pwmI, dirI);
}

#endif
