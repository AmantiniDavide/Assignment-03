#ifndef SONAR_H
#define SONAR_H

class Sonar {
public:
  void init(int trigPin, int echoPin);
  float getDistance(); // returns distance in cm
private:
  int trigPin, echoPin;
};

#endif
