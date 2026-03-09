#include "button.h"
#include "Arduino.h"
#include "../constants.h"

void Button::init(int pin) {
  this->pin = pin;
  lastState = false;
  lastDebounce = 0;
  pinMode(pin, INPUT_PULLUP);
}

bool Button::isPressed() {
  bool reading = (digitalRead(pin) == LOW); // pullup: LOW when pressed
  if (reading && !lastState && (millis() - lastDebounce > DEBOUNCE_TIME)) {
    lastState = true;
    lastDebounce = millis();
    return true;
  }
  if (!reading) lastState = false;
  return false;
}
