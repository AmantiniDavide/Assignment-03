#include "manualInputTask.h"
#include "../context.h"

void ManualInputTask::init(int period, Button* button, Potentiometer* pot, CommTask* comm) {
  Task::init(period);
  this->button = button;
  this->pot    = pot;
  this->comm   = comm;
}

void ManualInputTask::tick() {
  if (button->isPressed()) {
    // Toggle between AUTO and MANUAL
    if (ctx.mode == MANUAL_MODE) {
      ctx.mode = AUTO_MODE;
    } else if (ctx.mode == AUTO_MODE) {
      ctx.mode = MANUAL_MODE;
    }
    // Notify CUS via CommTask
    comm->sendButtonPress();
  }

  // If in MANUAL mode, potentiometer controls valve
  if (ctx.mode == MANUAL_MODE) {
    ctx.valvePercent = pot->getPercent();
  }
}
