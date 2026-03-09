#ifndef SONAR_TASK_H
#define SONAR_TASK_H

#include "../kernel/task.h"
#include "../devices/sonar.h"

class SonarTask : public Task {
public:
  void init(int period, Sonar* sonar);
  void tick();
  float getLevel(); // returns water level 0-100%
private:
  Sonar* sonar;
  float level;
};

#endif
