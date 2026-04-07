#ifndef CINEMATICA_H
#define CINEMATICA_H

#include <cmath>

// ****
// PARÁMETROS DEL ROBOT
// ****
float r = 0.045 / 2.0;
float L = 0.10;
float h = 0.05;

// ****
// REFERENCIA
// ****
float xhd = 0;
float yhd = 0;


// ****
// ESTADOS
// ****
float x = 0, y = 0, theta = 0;

// ****
// CONTROL
// ****
float V = 0;
float w = 0;

float vd = 0;
float vi = 0;

float wd = 0;
float wi = 0;

int wd_dir = 1;
int wi_dir = 1;

// ****
// GANANCIAS PROPORCIONALES
// ****
float Kp = 0.5;   // posición

// ****
// CONTROL PRINCIPAL
// ****
void control(float wim, float wdm, float dt) {

  // ****
  // ODOMETRÍA
  // ****
  float Vm = ((wdm + wim) * r) / 2.0;
  float wm = ((wdm - wim) * r) / L;

  theta += wm * dt;

  float xp = Vm * cos(theta);
  float yp = Vm * sin(theta);

  x += xp * dt;
  y += yp * dt;

  // ****
  // PUNTO H
  // ****
  float xh = x + h * cos(theta);
  float yh = y + h * sin(theta);

  // ****
  // ERROR
  // ****
  float ex = xhd - xh;
  float ey = yhd - yh;

  // ****
  // CONTROL PROPORCIONAL
  // ****
  float ux = Kp * ex;
  float uy = Kp * ey;

  // ****
  // TRANSFORMACIÓN A (V, w)
  // ****
  V = ux * cos(theta) + uy * sin(theta);
  w = (-ux * sin(theta) + uy * cos(theta)) / h;

  // ****
  // CINEMÁTICA DIFERENCIAL
  // ****
  vd = V + (w * L) / 2.0;
  vi = V - (w * L) / 2.0;

  wd = vd / r;
  wi = vi / r;

  // ****
  // DIRECCIÓN
  // ****
  wd_dir = (wd >= 0) ? 1 : -1;
  wi_dir = (wi >= 0) ? 1 : -1;
}

#endif
