#ifndef COMM_TASK_H
#define COMM_TASK_H

#include "../kernel/task.h"
#include "../tasks/sonarTask.h"

// FSM states
enum CommState { CONNECTING, CONNECTED, ERROR_STATE };

class CommTask : public Task {
public:
  void init(int period, SonarTask* sonarTask);
  void tick();
  bool isConnected();
private:
  SonarTask* sonarTask;
  CommState state;
  void connectWifi();
  void connectMQTT();
};

#endif
