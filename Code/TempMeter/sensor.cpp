#include "sensor.h"
#include "config.h"

#include <DHT.h>

DHT dht(DHTPIN,DHTTYPE);

void sensorInit()
{
  dht.begin();
}

float readTemperature()
{
  return dht.readTemperature();
}

float readHumidity()
{
  return dht.readHumidity();
}