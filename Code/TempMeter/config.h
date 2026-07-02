#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

//======================
// TFT ST7789
//======================

#define TFT_CS     10
#define TFT_DC      9
#define TFT_RST     8
#define TFT_BLK     5

//======================
// DHT22
//======================

#define DHTPIN      2
#define DHTTYPE     DHT22

//======================
// Button
//======================

#define BTN_PIN     3

//======================
// LED
//======================

#define LED_PIN     6

//======================
// Temperature alarm

#define TEMP_ALARM 30.0

#endif