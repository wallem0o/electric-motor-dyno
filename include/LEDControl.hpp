/*
 *    LEDControl.cpp
 *
 *    LED handler functions for external and onboard LEDs
 *
 */

#ifndef LEDCONTROL_HPP
#define LEDCONTROL_HPP

#include <Adafruit_NeoPixel.h>

void initWS2812B(Adafruit_NeoPixel& led);
void setWS2812BtoGREEN(Adafruit_NeoPixel& led);
void setWS2812BtoPURPLE(Adafruit_NeoPixel& led);
void setWS2812BtoRED(Adafruit_NeoPixel& led);
void setWS2812BtoOFF(Adafruit_NeoPixel& led);


#endif