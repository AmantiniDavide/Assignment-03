#include "display.h"
#include "Arduino.h"
#include "../constants.h"

void Display::init(int rs, int en, int d4, int d5, int d6, int d7) {
  lcd = new LiquidCrystal(rs, en, d4, d5, d6, d7);
  lcd->begin(LCD_COLS, LCD_ROWS);
  lcd->clear();
  lcd->print("WCS Starting...");
}

void Display::update(int valvePercent, SystemMode mode) {
  lcd->clear();
  // Row 0: valve opening
  lcd->setCursor(0, 0);
  lcd->print("Valve: ");
  lcd->print(valvePercent);
  lcd->print("%   ");
  // Row 1: mode
  lcd->setCursor(0, 1);
  switch (mode) {
    case AUTO_MODE:        lcd->print("Mode: AUTO     "); break;
    case MANUAL_MODE:      lcd->print("Mode: MANUAL   "); break;
    case UNCONNECTED_MODE: lcd->print("UNCONNECTED    "); break;
  }
}
