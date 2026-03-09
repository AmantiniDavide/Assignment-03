#ifndef BUTTON_H
#define BUTTON_H

class Button {
public:
  void init(int pin);
  bool isPressed();       // true on rising edge (debounced)
private:
  int pin;
  bool lastState;
  unsigned long lastDebounce;
};

#endif
