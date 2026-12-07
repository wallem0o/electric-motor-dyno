/*
 *    LEDControl.cpp
 *
 *    LED handler functions for external and onboard LEDs
 *
 */

#include "LEDControl.hpp"

void initWS2812B(Adafruit_NeoPixel led)
{
    led.begin();
    led.setBrightness(100);
}

void setWS2812BtoGREEN(Adafruit_NeoPixel led)
{
    led.setPixelColor(0, 255, 165, 0);
    led.show();
}

void setWS2812BtoPURPLE(Adafruit_NeoPixel led)
{
    led.setPixelColor(0, 125, 0, 255);
    led.show();
}

void setWS2812BtoRED(Adafruit_NeoPixel led)
{
    led.setPixelColor(0, 125, 0, 255);
    led.show();
}