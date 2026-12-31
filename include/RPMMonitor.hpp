/*
 *    RPMMonitor.hpp
 *
 *    Hall effect sensor for rpm value
 *
 */

#ifndef RPMMONITOR_HPP
#define RPMMONITOR_HPP

#include <cstdlib>
#include <atomic>

class RPMMonitor
{
public:
    RPMMonitor(uint8_t pin_) : pin(pin_) {}

    void init();
    uint16_t getRPM();

private:
    void IRAM_ATTR onHallPulse();
    static void IRAM_ATTR isrHandler(void *arg);
    bool timeout();

    uint8_t pin;
    std::atomic<uint32_t> previousTick = {0};
    std::atomic<uint32_t> pulsePeriod = {0};
};

#endif