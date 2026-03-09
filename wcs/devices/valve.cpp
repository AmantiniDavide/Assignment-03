#include "valve.h"
#include "../constants.h"

void Valve::init(int pin) {
  servo.attach(pin);
  percent = 0;
  servo.write(SERVO_MIN_ANGLE);
}

void Valve::setPercent(int p) {
  if (p < 0)   p = 0;
  if (p > 100) p = 100;
  percent = p;
  int angle = map(p, 0, 100, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
  servo.write(angle);
}

int Valve::getPercent() { return percent; }
