#include "config.h"

#include "display.h"
#include "sensor.h"
#include "button.h"

bool fahrenheit=false;

unsigned long previousMillis=0;

const unsigned long interval=2000;

void setup()
{
  pinMode(LED_PIN,OUTPUT);

  displayInit();

  displayWelcome();

  displayDrawLayout();

  sensorInit();

  buttonInit();
}

void loop()
{
  if(buttonPressed())
    fahrenheit=!fahrenheit;

  if(millis()-previousMillis>interval)
  {
    previousMillis=millis();

    float t=readTemperature();

    float h=readHumidity();

    if(isnan(t)||isnan(h))
      return;

    displayValues(t,h,fahrenheit);

    digitalWrite(LED_PIN,t>TEMP_ALARM);
  }
}