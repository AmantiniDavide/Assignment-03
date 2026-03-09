#ifndef LED_TASK_H
#define LED_TASK_H

#include "../kernel/task.h"
#include "../devices/led.h"
#include "../tasks/commTask.h"

class LedTask : public Task {
public:
  void init(int period, Led* greenLed, Led* redLed, CommTask* commTask);
  void tick();
private:
  Led* greenLed;
  Led* redLed;
  CommTask* commTask;
};

#endif
