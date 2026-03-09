#include "led.h"
#include "Arduino.h"

void Led::init(int pin) {
  this->pin = pin;
  this->state = false;
  pinMode(pin, OUTPUT);
  digitalWrite(pin, LOW);
}

void Led::on() {
  state = true;
  digitalWrite(pin, HIGH);
}

void Led::off() {
  state = false;
  digitalWrite(pin, LOW);
}

bool Led::isOn() { return state; }
