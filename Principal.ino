


#include "Motores.h"
#include "PID.h"
#include "Cinematica.h"
#include "Encoder.h"

unsigned long t_prev = 0;


void setup() {
  Serial.begin(115200);

  setupMotores();
  setupEncoder();

  t_prev = millis();
}

void loop() {

  unsigned long t_now = millis();
  float dt = (t_now - t_prev) / 1000.0;
  t_prev = t_now;

  // Leer encoders
  loopEncoder(dt);

  // LADO DERECHO (FR + BR)
  float wdm = (vel[0] + vel[1]) / 2.0;
  
  // LADO IZQUIERDO (FL + BL)
  float wim = (vel[2] + vel[3]) / 2.0;

  // CONTROL
  control(wim, wdm, dt);

  // PID
  PID(dt, vd, vi, wdm, wim);

  // MOVER ROBOT
  moverRobot(pwmd, pwmi, udDir, uiDir);

}
