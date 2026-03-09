#ifndef LED_H
#define LED_H

class Led {
public:
  void init(int pin);
  void on();
  void off();
  bool isOn();
private:
  int pin;
  bool state;
};

#endif
