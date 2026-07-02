#include "button.h"
#include "config.h"

bool previousState=HIGH;

void buttonInit()
{
  pinMode(BTN_PIN,INPUT_PULLUP);
}

bool buttonPressed()
{
  bool current=digitalRead(BTN_PIN);

  if(previousState==HIGH && current==LOW)
  {
    previousState=current;
    delay(20);
    return true;
  }

  previousState=current;

  return false;
}