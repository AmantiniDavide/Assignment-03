#include "displayTask.h"
#include "../context.h"

void DisplayTask::init(int period, Display* display) {
  Task::init(period);
  this->display = display;
}

void DisplayTask::tick() {
  display->update(ctx.valvePercent, ctx.mode);
}
