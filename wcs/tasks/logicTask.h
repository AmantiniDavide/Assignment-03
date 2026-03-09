#ifndef LOGIC_TASK_H
#define LOGIC_TASK_H

// LogicTask is intentionally minimal in WCS:
// the main logic (L1/L2 thresholds, T1/T2 timeouts) lives in CUS.
// WCS logic is handled by ManualInputTask (button/potentiometer).

#include "../kernel/task.h"

class LogicTask : public Task {
public:
  void init(int period);
  void tick();
};

#endif
