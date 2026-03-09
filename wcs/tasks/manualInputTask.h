#ifndef MANUAL_INPUT_TASK_H
#define MANUAL_INPUT_TASK_H

#include "../kernel/task.h"
#include "../devices/button.h"
#include "../devices/potentiometer.h"
#include "commTask.h"

/*
 * ManualInputTask FSM:
 *   AUTO_INPUT → (button press) → MANUAL_INPUT → (button press) → AUTO_INPUT
 * In MANUAL_INPUT: reads potentiometer and updates ctx.valvePercent
 */
class ManualInputTask : public Task {
public:
  void init(int period, Button* button, Potentiometer* pot, CommTask* comm);
  void tick();
private:
  Button*        button;
  Potentiometer* pot;
  CommTask*      comm;
};

#endif
