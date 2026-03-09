#include "potentiometer.h"
#include "Arduino.h"

void Potentiometer::init(int pin) {
  this->pin = pin;
}

int Potentiometer::getPercent() {
  int raw = analogRead(pin); // 0-1023
  return map(raw, 0, 1023, 0, 100);
}
