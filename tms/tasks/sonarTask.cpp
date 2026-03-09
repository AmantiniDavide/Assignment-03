#include "sonarTask.h"
#include "../constants.h"

void SonarTask::init(int period, Sonar* sonar) {
  Task::init(period);
  this->sonar = sonar;
  this->level = 0;
}

void SonarTask::tick() {
  float dist = sonar->getDistance();
  if (dist < 0 || dist > TANK_HEIGHT) {
    // invalid reading, keep last value
    return;
  }
  // dist = distance from sonar (top) to water surface
  // level% = (TANK_HEIGHT - dist) / TANK_HEIGHT * 100
  level = ((TANK_HEIGHT - dist) / (float)TANK_HEIGHT) * 100.0;
  if (level < 0)   level = 0;
  if (level > 100) level = 100;
}

float SonarTask::getLevel() { return level; }
