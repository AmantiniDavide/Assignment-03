#ifndef DISPLAY_H
#define DISPLAY_H

#include <LiquidCrystal.h>
#include "../context.h"

class Display {
public:
  void init(int rs, int en, int d4, int d5, int d6, int d7);
  void update(int valvePercent, SystemMode mode);
private:
  LiquidCrystal* lcd;
};

#endif
