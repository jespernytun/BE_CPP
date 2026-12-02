// Library.cpp

#include "Library.h"
#include <Arduino.h>
// Library for the temperature and humidity sensors
#define NOISE_INTERVAL_MS 50

#define LIGHT_MIN 0
#define LIGHT_MAX 1023

// Returns current noise level in dB
float NoiseSensor::getValue() {
  int start = millis();
  int lo = 1023;
  int hi = 0;
  
  while (millis() - start < NOISE_INTERVAL_MS) {
    int v = analogRead(pin);
    if (v < lo) lo = v;
    if (v > hi) hi = v;
    yield();
  }
  sensor_value = 0.7*sensor_value + 0.3*(hi - lo);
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

void Led::setValue(bool pinValue) {
    if (pinValue) {
      digitalWrite(pin, 1);
    } else {
      digitalWrite(pin, 0);
    }
}

void Led::blink() {
  setValue(1);
  delay(200);
  setValue(0);
  delay(200);
}
