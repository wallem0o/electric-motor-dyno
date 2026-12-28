/*
 *    RPMMonitor.hpp
 *
 *    Hall effect sensor for rpm value
 *
 */

#include <Arduino.h>
#include "RPMMonitor.hpp"

void RPMMonitor::init()
{
    pinMode(pin, INPUT_PULLUP);
}

uint16_t RPMMonitor::getRPM()
{
    // to research
}