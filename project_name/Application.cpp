/*********************************************************************
 * @file  Apllication.cpp
 * @author <mettre l'adresse mail ou nom prenom>
 * @brief Fichier source de l'application
 *********************************************************************/
#include "Application.h"
#include <Wire.h>
#include "rgb_lcd.h"
#include "SHT31.h"
#include "Library.h"


Application::Application() : speaker_alarm(13)
{
  ;
}
  
Application::~Application()
{
  // Code
  ;
}  

void Application::init(void)
{
  Wire.begin();
  lcd.begin(16, 2);
  sht31.begin();
}


void Application::run(void)
{
  float temp = sht31.getTemperature();
  float hum = sht31.getHumidity();
  float noise = analogRead(A0);
  bool alarm_on = false;

  // print temperature on left side of 1st row
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp, 1);
  lcd.print("C  ");

  // print humidity on right side of 1st row
  lcd.print("H:");
  lcd.print(hum, 1);
  lcd.print("%");
  lcd.setCursor(0, 1);
  lcd.print("N:");
  lcd.print(noise, 0);
  lcd.print("   ");

  // Alarm logic
  lcd.setCursor(13, 1);
  if (temp > 27) {
    alarm_on = true;
    lcd.print("T");
  } else {
    lcd.print(" ");
  }

  lcd.setCursor(14, 1);
  if (hum > 60) {
    alarm_on = true;
    lcd.print("H");
  } else {
    lcd.print(" ");
  }
  
  lcd.setCursor(15, 1);
  if (noise > 300) {
    alarm_on = true;
    lcd.print("N");
  } else {
    lcd.print(" ");
  }
  lcd.setCursor(6, 1);
  lcd.print("       ");
  if (alarm_on == true) {
    lcd.print("ALARM: ");
    speaker_alarm.soundAlarm();
  }

  delay(300);
}
