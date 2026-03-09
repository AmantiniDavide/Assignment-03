/*
 * WCS - Water Channel Subsystem
 * Arduino UNO - controls valve (servo), reads button/potentiometer, shows LCD
 *
 * FSM (mode):
 *   AUTO_MODE <---> MANUAL_MODE  (toggled by button press)
 *   Any mode --> UNCONNECTED_MODE (set by CUS via serial if TMS offline)
 *
 * Communication protocol with CUS (serial):
 *   CUS → WCS:  VS:<0-100>   set valve percent
 *               MS:AUTO|MANUAL|UNCONNECTED  set mode
 *   WCS → CUS:  VR:<0-100>   current valve percent
 *               MR:AUTO|MANUAL|UNCONNECTED  current mode
 *               BP            button press event
 */

#include "constants.h"
#include "context.h"
#include "kernel/scheduler.h"
#include "devices/button.h"
#include "devices/potentiometer.h"
#include "devices/valve.h"
#include "devices/display.h"
#include "tasks/commTask.h"
#include "tasks/manualInputTask.h"
#include "tasks/valvetask.h"
#include "tasks/displayTask.h"
#include "tasks/logicTask.h"

// LCD pins: RS, EN, D4, D5, D6, D7
#define LCD_RS 7
#define LCD_EN 8
#define LCD_D4 9   // Note: D9 shared with servo, use D3,4,5,6 if conflict
#define LCD_D5 10
#define LCD_D6 11
#define LCD_D7 12

Scheduler     scheduler;
Button        button;
Potentiometer pot;
Valve         valve;
Display       display;

CommTask      commTask;
ManualInputTask manualInputTask;
ValveTask     valveTask;
DisplayTask   displayTask;
LogicTask     logicTask;

void setup() {
  button.init(BUTTON_PIN);
  pot.init(POTENTIOMETER_PIN);
  valve.init(SERVO_PIN);
  display.init(LCD_RS, LCD_EN, LCD_D4, LCD_D5, LCD_D6, LCD_D7);

  commTask.init(COMM_TASK_PERIOD);
  manualInputTask.init(MANUAL_TASK_PERIOD, &button, &pot, &commTask);
  valveTask.init(VALVE_TASK_PERIOD,   &valve);
  displayTask.init(DISPLAY_TASK_PERIOD, &display);
  logicTask.init(LOGIC_TASK_PERIOD);

  scheduler.init(50);  // base period 50ms
  scheduler.addTask(&commTask);
  scheduler.addTask(&manualInputTask);
  scheduler.addTask(&valveTask);
  scheduler.addTask(&displayTask);
  scheduler.addTask(&logicTask);
}

void loop() {
  scheduler.schedule();
}
