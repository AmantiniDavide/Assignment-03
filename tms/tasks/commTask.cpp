#include "commTask.h"
#include "../constants.h"
#include <WiFi.h>
#include <PubSubClient.h>

WiFiClient espClient;
PubSubClient mqttClient(espClient);

void CommTask::init(int period, SonarTask* sonarTask) {
  Task::init(period);
  this->sonarTask = sonarTask;
  this->state = CONNECTING;
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
}

void CommTask::tick() {
  switch (state) {
    case CONNECTING:
      connectWifi();
      if (WiFi.status() == WL_CONNECTED) {
        connectMQTT();
        if (mqttClient.connected()) {
          state = CONNECTED;
        } else {
          state = ERROR_STATE;
        }
      }
      break;

    case CONNECTED:
      mqttClient.loop();
      if (!mqttClient.connected()) {
        state = ERROR_STATE;
        break;
      }
      {
        float level = sonarTask->getLevel();
        char payload[32];
        snprintf(payload, sizeof(payload), "%.2f", level);
        bool ok = mqttClient.publish(MQTT_TOPIC_LEVEL, payload);
        if (!ok) state = ERROR_STATE;
      }
      break;

    case ERROR_STATE:
      // try to reconnect
      if (WiFi.status() != WL_CONNECTED) {
        connectWifi();
      } else {
        connectMQTT();
        if (mqttClient.connected()) state = CONNECTED;
      }
      break;
  }
}

bool CommTask::isConnected() { return state == CONNECTED; }

void CommTask::connectWifi() {
  if (WiFi.status() == WL_CONNECTED) return;
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  unsigned long t = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t < 5000) {
    delay(200);
  }
}

void CommTask::connectMQTT() {
  if (mqttClient.connect(MQTT_CLIENT_ID)) {
    // connected
  }
}
