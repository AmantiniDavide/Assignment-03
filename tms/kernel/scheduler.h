#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "task.h"
#define MAX_TASKS 10

class Scheduler {
public:
  void init(int basePeriod);
  bool addTask(Task* task);
  void schedule();
private:
  int basePeriod;
  Task* taskList[MAX_TASKS];
  int nTasks;
};

#endif
