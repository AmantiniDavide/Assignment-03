#include "scheduler.h"
#include "Arduino.h"

void Scheduler::init(int basePeriod) {
  this->basePeriod = basePeriod;
  nTasks = 0;
}

bool Scheduler::addTask(Task* task) {
  if (nTasks < MAX_TASKS) {
    taskList[nTasks++] = task;
    return true;
  }
  return false;
}

void Scheduler::schedule() {
  for (int i = 0; i < nTasks; i++) {
    taskList[i]->incTimeElapsed();
    if (taskList[i]->getTimeElapsed() >= taskList[i]->getPeriod()) {
      taskList[i]->tick();
      taskList[i]->resetTimeElapsed();
    }
  }
  delay(basePeriod);
}
