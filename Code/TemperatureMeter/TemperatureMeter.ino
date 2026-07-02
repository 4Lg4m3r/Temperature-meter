#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <DHT.h>

// Pin definitions
// Display
#define TFT_CS    10 // PB2
#define TFT_DC    9 // PB1
#define TFT_RST   8 // PB0
#define TFT_BLK   5 // PD5

// AM2032 (DHT22)
#define DHTPIN    2 // PD2
#define DHTTYPE   DHT22

// Button
#define BTN_PIN   3 // PD3

// LED
#define LED_PIN   6 // PD6


Adafruit_ST7789 display = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
DHT dht(DHTPIN, DHTTYPE);

bool fahrenheit = false;
bool previousButton = HIGH;
unsigned long previousRead = 0;
const unsigned long interval = 2000;


void setup() 
{
  Serial.begin(9600);

  if (digitalRead(BTN_PIN) == LOW)
  {
    Serial.println("Pressed");
  }

  pinMode(BTN_PIN, INPUT_PULLUP);

  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  dht.begin();

  display.init(240,320);

  display.setRotation(1);

  display.fillScreen(ST77XX_BLACK);

  display.setTextColor(ST77XX_WHITE);

  display.setTextSize(2);

  display.setCursor(40,100);

  display.println("Thermometer");

  delay(1500);

}

void checkButton()
{
    bool state = digitalRead(BTN_PIN);

    if(state == LOW && previousButton == HIGH)
    {
      fahrenheit = !fahrenheit;
      delay(150);
    }

    previousButton = state;
}



void drawScreen(float temp,float hum)
{
  display.fillScreen(ST77XX_BLACK);

  display.setCursor(10,20);

  display.setTextSize(3);

  if(fahrenheit)
  {
    display.print(temp*9/5+32);
    display.println(" F");
  }
  else
  {
    display.print(temp);
    display.println(" C");
  }

  display.setTextSize(2);

  display.setCursor(10,90);

  display.print("Humidity");

  display.setCursor(10,120);

  display.print(hum);

  display.println("%");

  display.setCursor(10,170);

  if(hum < 40)
    display.println("Dry");

  else if(hum <= 60)
    display.println("Comfort");

  else
    display.println("Humid");
}


void checkLED(float temp)
{
  if(temp > 30)
    digitalWrite(LED_PIN,HIGH);

  else
    digitalWrite(LED_PIN,LOW);
}


void loop()
{
  checkButton();

  if(millis()-previousRead > interval)
  {
    previousRead = millis();

    float humidity = dht.readHumidity();

    float temperature = dht.readTemperature();

    if(isnan(humidity) || isnan(temperature))
      return;

    drawScreen(temperature,humidity);

    checkLED(temperature);
  }
}
