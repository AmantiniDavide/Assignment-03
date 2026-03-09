#include "logicTask.h"

void LogicTask::init(int period) {
  Task::init(period);
}

void LogicTask::tick() {
  // Main policy logic is delegated to CUS (via serial).
  // WCS only applies what CUS commands, except in MANUAL mode
  // where ManualInputTask reads the potentiometer directly.
}
