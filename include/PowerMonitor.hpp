/*
 *    PowerMonitor.hpp
 *
 *    INA228 voltage/current sensor object handler
 *
 */

#ifndef POWERMONITOR_HPP
#define POWERMONITOR_HPP

#include <INA228.h>
#include "DynoTypes.hpp"

class PowerMonitor
{
public:
    PowerMonitor(const uint8_t& address_, const uint8_t max_current_, const float shunt_) : sensor(address_), max_current(max_current_), shunt(shunt_), address(address_) {}

    bool init();
    PowerReading getReading();
    void displayReadingSERIAL(const PowerReading& reading);

private:
    INA228 sensor;
    uint8_t address;
    uint8_t max_current;
    float shunt;
};

#endif
