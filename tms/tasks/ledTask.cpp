#include "ledTask.h"

void LedTask::init(int period, Led* greenLed, Led* redLed, CommTask* commTask) {
  Task::init(period);
  this->greenLed = greenLed;
  this->redLed   = redLed;
  this->commTask = commTask;
}

void LedTask::tick() {
  if (commTask->isConnected()) {
    greenLed->on();
    redLed->off();
  } else {
    greenLed->off();
    redLed->on();
  }
}
