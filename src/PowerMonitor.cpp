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
        Serial.printf("INA228 sensor (0x%02x) successfully connected.\n", address);
        sensor.setMaxCurrentShunt(max_current, shunt);
    }

    else
    {
        Serial.printf("INA228 sensor (0x%02x) failed to connect.\n", address);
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
    reading.shuntMilliVolts = sensor.getShuntMilliVolt();
    reading.tempC = sensor.getTemperature();

    return reading;
}

void PowerMonitor::displayReadingSERIAL(const PowerReading& reading)
{
    Serial.printf("INA228 (0x%02x):\n", address);
    Serial.println("\nBUSV\tSHUNTV\tCURRENT\tPOWER\tTEMP");
    Serial.print(reading.voltage);
    Serial.print("\t");
    Serial.print(reading.shuntMilliVolts);
    Serial.print("\t");
    Serial.print(reading.current * 1000.0f);
    Serial.print("\t");
    Serial.print(reading.power * 1000.0f);
    Serial.print("\t");
    Serial.print(reading.tempC);
    Serial.println();
    Serial.println();
}
