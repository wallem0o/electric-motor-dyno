/*
 *    RPMMonitor.hpp
 *
 *    Hall effect sensor for rpm value
 *
 */


#ifndef RPMMONITOR_HPP
#define RPMMONITOR_HPP

#include <cstdlib>

class RPMMonitor
{
    public: 
        RPMMonitor(uint8_t pin_) : pin(pin_) {}

        void init();
        uint16_t getRPM();

    private:
    uint8_t pin;

};

#endif