/*
 *    DisplayControl.hpp
 *
 *    OLED display controls
 *    SSD1306 128x64
 * 
 *    Wrote with Codex because I didn't want to fight 
 *    with pixel placement and I'm not creative
 *
 */

#ifndef DISPLAYCONTROL_HPP
#define DISPLAYCONTROL_HPP

#include <Adafruit_SSD1306.h>
#include "DynoTypes.hpp"

class DisplayControl
{
public:
    static constexpr uint8_t address = 0x3C;
    bool init();
    void displayData(const DataReading& data);

private:
    Adafruit_SSD1306 display{128, 64, &Wire, -1, 100000, 100000};
};

#endif
