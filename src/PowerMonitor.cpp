/*
 *    PowerMonitor.cpp
 *
 *    INA228 voltage/current sensor object handler
 *
 */

#include <esp_timer.h>
#include "PowerMonitor.hpp"

bool PowerMonitor::init()
{
    if (sensor.begin())
    {
        Serial.println("INA228_1  successfully connected.");
        sensor.setMaxCurrentShunt(max_current, shunt);
    }

    else
    {
        Serial.printf("Failed to connect to INA228: ", address, "\n");
        return false;
    }

    return true;
}

PowerReading PowerMonitor::getReading()
{
    PowerReading reading{};

    reading.timestamp = esp_timer_get_time();
    reading.current = sensor.getCurrent();
    reading.voltage = sensor.getBusVoltage();
    reading.power = sensor.getPower();
    reading.tempC = sensor.getTemperature();

    return reading;
}