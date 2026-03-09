#ifndef DISPLAY_TASK_H
#define DISPLAY_TASK_H

#include "../kernel/task.h"
#include "../devices/display.h"

class DisplayTask : public Task {
public:
  void init(int period, Display* display);
  void tick();
private:
  Display* display;
};

#endif
