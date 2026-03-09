#ifndef TASK_H
#define TASK_H
class Task {
public:
  virtual void init(int period) { this->period = period; this->timeElapsed = 0; }
  virtual void tick() = 0;
  int getPeriod()        { return period; }
  int getTimeElapsed()   { return timeElapsed; }
  void incTimeElapsed()  { timeElapsed += period; }
  void resetTimeElapsed(){ timeElapsed = 0; }
private:
  int period, timeElapsed;
};
#endif
