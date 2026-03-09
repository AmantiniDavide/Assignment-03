#ifndef CONSTANTS_H
#define CONSTANTS_H

// Pin definitions
#define SONAR_TRIG_PIN    5
#define SONAR_ECHO_PIN    18
#define GREEN_LED_PIN     2
#define RED_LED_PIN       4

// MQTT
#define MQTT_BROKER       "broker.hivemq.com"
#define MQTT_PORT         1883
#define MQTT_TOPIC_LEVEL  "smarttank/level"
#define MQTT_CLIENT_ID    "TMS_ESP32"

// WiFi
#define WIFI_SSID         "YOUR_SSID"
#define WIFI_PASSWORD     "YOUR_PASSWORD"

// Sonar
#define SONAR_MAX_DISTANCE  400  // cm
#define TANK_HEIGHT         100  // cm (full height of tank)

// Task periods (ms)
#define SONAR_TASK_PERIOD   1000
#define COMM_TASK_PERIOD    1000
#define LED_TASK_PERIOD     200

#endif
