// Library.cpp

#include "Library.h"
#include <Arduino.h>
// Library for the temperature and humidity sensors
#define NOISE_INTERVAL 20
// Returns current noise level in dB
float NoiseSensor::getValue() {
  sensor_value = 0;
  for (int i = 0; i < NOISE_INTERVAL; i++) {
    sensor_value += analogRead(pin);
  }
  sensor_value = sensor_value/NOISE_INTERVAL;
  return sensor_value;
}

float LightSensor::getValue() {
  sensor_value = analogRead(pin);
  return sensor_value;
}
