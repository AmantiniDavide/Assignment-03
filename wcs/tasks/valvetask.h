#ifndef VALVE_TASK_H
#define VALVE_TASK_H

#include "../kernel/task.h"
#include "../devices/valve.h"

class ValveTask : public Task {
public:
  void init(int period, Valve* valve);
  void tick();
private:
  Valve* valve;
};

#endif
