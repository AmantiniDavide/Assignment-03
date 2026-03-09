/*
 * TMS - Tank Monitoring Subsystem
 * ESP32 - reads water level via sonar, publishes via MQTT
 * FSM states: CONNECTING -> CONNECTED <-> ERROR_STATE
 */

#include "constants.h"
#include "kernel/scheduler.h"
#include "devices/sonar.h"
#include "devices/led.h"
#include "tasks/sonarTask.h"
#include "tasks/commTask.h"
#include "tasks/ledTask.h"

Scheduler scheduler;
Sonar     sonar;
Led       greenLed, redLed;
SonarTask sonarTask;
CommTask  commTask;
LedTask   ledTask;

void setup() {
  Serial.begin(115200);

  sonar.init(SONAR_TRIG_PIN, SONAR_ECHO_PIN);
  greenLed.init(GREEN_LED_PIN);
  redLed.init(RED_LED_PIN);

  sonarTask.init(SONAR_TASK_PERIOD, &sonar);
  commTask.init(COMM_TASK_PERIOD,   &sonarTask);
  ledTask.init(LED_TASK_PERIOD,     &greenLed, &redLed, &commTask);

  scheduler.init(200); // base period 200ms
  scheduler.addTask(&sonarTask);
  scheduler.addTask(&commTask);
  scheduler.addTask(&ledTask);

  Serial.println("TMS started.");
}

void loop() {
  scheduler.schedule();
}
