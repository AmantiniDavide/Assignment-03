#ifndef COMM_TASK_H
#define COMM_TASK_H

#include "../kernel/task.h"
#include "../context.h"

/*
 * CommTask: handles serial communication with CUS.
 * - Receives: VS:<0-100>  (valve set)  |  MS:AUTO / MS:MANUAL / MS:UNCONNECTED
 * - Sends:    VR:<0-100>  (valve report every tick)
 *             MR:AUTO/MANUAL/UNCONNECTED
 *             BP  (button press event, sent by LogicTask via flag)
 */
class CommTask : public Task {
public:
  void init(int period);
  void tick();
  void sendButtonPress();
private:
  void parseMessage(const String& msg);
  bool pendingButtonPress;
};

#endif
