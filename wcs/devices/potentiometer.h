#ifndef POTENTIOMETER_H
#define POTENTIOMETER_H

class Potentiometer {
public:
  void init(int pin);
  int getPercent(); // 0-100
private:
  int pin;
};

#endif
