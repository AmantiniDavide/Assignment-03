#include "valvetask.h"
#include "../context.h"

void ValveTask::init(int period, Valve* valve) {
  Task::init(period);
  this->valve = valve;
}

void ValveTask::tick() {
  valve->setPercent(ctx.valvePercent);
}
