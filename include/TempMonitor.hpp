/*
 *    TempMonitor.hpp
 *
 *    Temperature sensor object handler
 *
 */

#ifndef TEMPMONITOR_HPP
#define TEMPMONITOR_HPP

#include <Wire.h>
#include <cstring>
#include <DallasTemperature.h>

class TempMonitor
{
public:
    TempMonitor(DallasTemperature &bus_, const DeviceAddress &address_) : bus(bus_) {
        std::copy_n(address_, 8, address);
    }

    float getTemp();

private:
    DallasTemperature &bus;
    DeviceAddress address;
};

#endif