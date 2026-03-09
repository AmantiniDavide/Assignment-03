#ifndef CONTEXT_H
#define CONTEXT_H

enum SystemMode { AUTO_MODE, MANUAL_MODE, UNCONNECTED_MODE };

struct Context {
  int  valvePercent;    // 0-100
  SystemMode mode;
  bool cusConnected;
};

extern Context ctx;

#endif
