#ifndef VALVE_H
#define VALVE_H

#include <Servo.h>

class Valve {
public:
  void init(int pin);
  void setPercent(int percent); // 0-100 → 0-90 degrees
  int  getPercent();
private:
  Servo servo;
  int percent;
};

#endif
