/*
 *    RPMMonitor.hpp
 *
 *    Hall effect sensor for rpm value
 *
 */

#include <Arduino.h>
#include "RPMMonitor.hpp"
#include "DynoConfig.hpp"

void RPMMonitor::init()
{
    pinMode(pin, INPUT_PULLUP);
    attachInterruptArg(pin, isrHandler, this, FALLING);
}

uint16_t RPMMonitor::getRPM()
{
    const uint32_t period = pulsePeriod.load();

    if (period == 0 || timeout())
    {
        return 0;
    }

    return static_cast<uint16_t>(std::round(60.0e6f / period));
}

void IRAM_ATTR RPMMonitor::onHallPulse()
{
    uint32_t nowTick = static_cast<uint32_t>(esp_timer_get_time());
    uint32_t elapsed = nowTick - previousTick.load();
    if (elapsed < TIMEOUT_US)
    {
        pulsePeriod.store(elapsed);
    }

    else
    {
        pulsePeriod.store(0);
    }

    previousTick.store(nowTick);
}

void IRAM_ATTR RPMMonitor::isrHandler(void *arg)
{
    RPMMonitor *self = static_cast<RPMMonitor *>(arg);
    self->onHallPulse();
}

bool RPMMonitor::timeout()
{
    uint32_t time = static_cast<uint32_t>(esp_timer_get_time()) - previousTick.load();
    return time > TIMEOUT_US;
}