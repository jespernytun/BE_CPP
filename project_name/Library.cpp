// Library.cpp

#include "Library.h"
#include <Arduino.h>
// Library for the temperature and humidity sensors
#define NOISE_INTERVAL 3
#define LIGHT_MIN 0
#define LIGHT_MAX 1023
// Returns current noise level in dB
float NoiseSensor::getValue() {
  //int raw_value = 0;
  //for (int i = 0; i < NOISE_INTERVAL; i++) {
    //raw_value += analogRead(pin);
  //}
  //sensor_value = raw_value/NOISE_INTERVAL;
  sensor_value = analogRead(pin);
  return sensor_value;
}

// Not in use, no more analog pins available on board
float LightSensor::getValue() {
  int raw_value = analogRead(pin);
  sensor_value = map(raw_value, LIGHT_MIN, LIGHT_MAX, 0, 100);
  sensor_value = constrain(sensor_value, 0, 100);
  return sensor_value;
}

void Speaker::setValue(bool pinValue) {
    if (pinValue) {
      tone(pin, 1000);  // 1kHz beep
    } else {
      noTone(pin);
    }
}

void Speaker::soundAlarm() {
  setValue(1);
  delay(200);
  setValue(0);
  delay(200);
}
