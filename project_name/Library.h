// Library for our arduino project
#include <Arduino.h>
#ifndef LIBRARY_H_
#define LIBRARY_H_

#include "rgb_lcd.h"


// class for all types of devices in this project
class Peripheral {
protected:
  String name;
public:
  Peripheral(const String& name) : name(name) {}
  virtual ~Peripheral() {}
  // Tells us the type of peripheral we1re working with
  const String& getName() const { return name; }
}; // End of class Peripheral

// Default sensor type
class Sensor : public Peripheral {
protected:
  int pin;
  float sensor_value;

public:

  // Constructor for sensor type
  Sensor(const String& name, int pin) : Peripheral(name) {
    this->pin = pin;
    sensor_value = 0;
  }
  // function used to read value from sensor
  virtual float getValue()=0;

}; // End of class Sensor

class Actuator : public Peripheral {
  protected:
  int pin;
  float output;

public:

  // Constructor for sensor type
  Actuator(const String& name, int pin) : Peripheral(name) {
    this->pin = pin;
    output = 0;
  }
  // initialization of pin
  void init() { pinMode(pin, OUTPUT); }
  // function used to set value to pin
  virtual void setValue(bool output) = 0;

}; // End of class Actuator

// Temp and Humidity not needed because included in SHT31.h

class NoiseSensor : public Sensor {
public:
  NoiseSensor(int pin) : Sensor("Noise", pin) {}
  // Returns a float representing noise level in dB
  float getValue() override;
  
}; // End of class NoiseSensor

class LightSensor : public Sensor {
public:
  LightSensor(int pin) : Sensor("Light", pin) {}
  // Returns a float representing light
  float getValue() override;
  
}; // End of class LightSensor

class Speaker : public Actuator {
public:
  Speaker(int pin) : Actuator("Speaker", pin) {}
  // Turns speaker on
  void setValue(bool pinValue) override;
  void soundAlarm();

}; // End of class Speaker


class Led : public Actuator {
public:
  Led(int pin) : Actuator("Speaker", pin) {}
  // Turns LED on
  void setValue(bool pinValue) override;
  void blink();

}; // End of class Speaker



#endif
