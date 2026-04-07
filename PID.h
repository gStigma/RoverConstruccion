#ifndef PID_H
#define PID_H

float kp = 1.67;
float ki = 0.23;
float kd = 0.73;

float eiIntegral = 0;
float edIntegral = 0;

float eiprev = 0;
float edprev = 0;

float pwmd = 0;
float pwmi = 0;

int udDir = 1;
int uiDir = 1;

void PID(float dt, float vd, float vi, float vdm, float vim) {

  // ERROR CORRECTO
  float ed = vd - vdm;
  float ei = vi - vim;

  // INTEGRAL
  edIntegral += ed * dt;
  eiIntegral += ei * dt;

  // DERIVADA
  float dedt = (ed - edprev) / dt;
  float deit = (ei - eiprev) / dt;

  // PID COMPLETO
  float ud = kp * ed + ki * edIntegral + kd * dedt;
  float ui = kp * ei + ki * eiIntegral + kd * deit;

  // DIRECCIÓN
  udDir = (ud >= 0) ? 1 : -1;
  uiDir = (ui >= 0) ? 1 : -1;

  // PWM
  pwmd = constrain(abs(ud) * 100, 0, 255);
  pwmi = constrain(abs(ui) * 100, 0, 255);

  // GUARDAR ERROR
  edprev = ed;
  eiprev = ei;
}

#endif
