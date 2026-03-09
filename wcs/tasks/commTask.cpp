#include "commTask.h"
#include "../constants.h"
#include "Arduino.h"

void CommTask::init(int period) {
  Task::init(period);
  pendingButtonPress = false;
  Serial.begin(SERIAL_BAUD);
}

void CommTask::tick() {
  // Read incoming messages from CUS
  while (Serial.available()) {
    String msg = Serial.readStringUntil('\n');
    msg.trim();
    if (msg.length() > 0) parseMessage(msg);
  }

  // Send valve report
  Serial.print(MSG_VALVE_REPORT);
  Serial.println(ctx.valvePercent);

  // Send mode report
  Serial.print(MSG_MODE_REPORT);
  switch (ctx.mode) {
    case AUTO_MODE:        Serial.println("AUTO");        break;
    case MANUAL_MODE:      Serial.println("MANUAL");      break;
    case UNCONNECTED_MODE: Serial.println("UNCONNECTED"); break;
  }

  // Send button press if pending
  if (pendingButtonPress) {
    Serial.println(MSG_BUTTON_PRESS);
    pendingButtonPress = false;
  }

  ctx.cusConnected = true; // if we're here, serial is working
}

void CommTask::sendButtonPress() {
  pendingButtonPress = true;
}

void CommTask::parseMessage(const String& msg) {
  if (msg.startsWith(MSG_VALVE_SET)) {
    // VS:50  → set valve to 50%
    int val = msg.substring(3).toInt();
    if (ctx.mode == AUTO_MODE || ctx.mode == UNCONNECTED_MODE) {
      ctx.valvePercent = val;
    }
  } else if (msg.startsWith(MSG_MODE_SET)) {
    // MS:AUTO or MS:MANUAL or MS:UNCONNECTED
    String modeStr = msg.substring(3);
    if (modeStr == "AUTO")        ctx.mode = AUTO_MODE;
    else if (modeStr == "MANUAL") ctx.mode = MANUAL_MODE;
    else if (modeStr == "UNCONNECTED") ctx.mode = UNCONNECTED_MODE;
  }
}
