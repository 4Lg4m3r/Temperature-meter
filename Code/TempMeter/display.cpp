#include "display.h"
#include "config.h"

#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

Adafruit_ST7789 tft(TFT_CS, TFT_DC, TFT_RST);

void displayInit()
{
  pinMode(TFT_BLK, OUTPUT);

  analogWrite(TFT_BLK, 255);

  tft.init(240,320);

  tft.setRotation(2);

  tft.fillScreen(ST77XX_BLACK);
}


void displayWelcome()
{
  tft.fillScreen(ST77XX_BLACK);

  tft.setTextColor(ST77XX_WHITE);

  tft.setTextSize(4);

  tft.setCursor(40,70);
  tft.print("Temp");

  tft.setCursor(40,120);
  tft.print("Meter");

  tft.setTextSize(2);

  tft.setCursor(70,220);
  tft.print("Loading...");

  delay(1500);
}


void displayDrawLayout()
{
  tft.fillScreen(ST77XX_BLACK);

  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);

  tft.setCursor(10,10);
  tft.println("Temperature");

  tft.setCursor(10,110);
  tft.println("Humidity");

  tft.setCursor(10,180);
  tft.println("Status");
}


void displayValues(float temperature, float humidity, bool fahrenheit)
{
  // Erase only the temperature area
  tft.fillRect(10, 35, 220, 50, ST77XX_BLACK);

  // Temperature colour
  if (temperature < 18)
    tft.setTextColor(ST77XX_CYAN);
  else if (temperature < 28)
    tft.setTextColor(ST77XX_GREEN);
  else
    tft.setTextColor(ST77XX_RED);

  tft.setTextSize(4);
  tft.setCursor(10, 40);

  if (fahrenheit)
  {
    tft.print(temperature * 9.0 / 5.0 + 32.0, 1);
    tft.print(" F");
  }
  else
  {
    tft.print(temperature, 1);
    tft.print(" C");
  }

  // Erase humidity value only
  tft.fillRect(10, 135, 220, 30, ST77XX_BLACK);

  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(3);

  tft.setCursor(10, 135);
  tft.print(humidity, 1);
  tft.print(" %");

  // Erase status only
  tft.fillRect(10, 205, 220, 30, ST77XX_BLACK);

  tft.setTextSize(2);

  if (humidity < 40)
  {
    tft.setTextColor(ST77XX_YELLOW);
    tft.setCursor(10,205);
    tft.print("Dry");
  }
  else if (humidity <= 60)
  {
    tft.setTextColor(ST77XX_GREEN);
    tft.setCursor(10,205);
    tft.print("Comfort");
  }
  else
  {
    tft.setTextColor(ST77XX_CYAN);
    tft.setCursor(10,205);
    tft.print("Humid");
  }
}