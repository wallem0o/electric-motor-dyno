/*
 *    DisplayControl.cpp
 *
 *    OLED display controls
 *    SSD1306 128x64
 *
 *    Wrote with Codex because I didn't want to fight
 *    with pixel placement and I'm not creative
 *
 */

#include "DisplayControl.hpp"
#include <Wire.h>
#include <cstdio>

bool DisplayControl::init()
{
    Wire.beginTransmission(address);
    const uint8_t error = Wire.endTransmission();
    if (error != 0)
    {
        Serial.printf("OLED 0x%02X probe failed (error %u). Refresh disabled.\n", address, error);
        return false;
    }

    // main.cpp already started Wire on the dyno's custom pins.
    if (!display.begin(SSD1306_SWITCHCAPVCC, address, false, false))
    {
        Serial.println("OLED initialization failed. Refresh disabled.");
        return false;
    }
    Wire.beginTransmission(address);
    if (Wire.endTransmission() != 0)
    {
        Serial.println("OLED stopped responding after initialization. Refresh disabled.");
        return false;
    }
    display.clearDisplay();
    display.setTextWrap(false);
    display.setTextSize(1);
    Serial.printf("OLED 0x%02X acknowledged. Initialization sent.\n", address);
    return true;
}

void DisplayControl::displayData(const DataReading &data)
{
    char buf[32];

    display.clearDisplay();
    auto textAt = [this](int x, int y, const char *text)
    {
        display.setCursor(x, y);
        display.print(text);
    };
    // Checkered flag and reverse-video title strip.
    display.fillRect(0, 0, 128, 8, SSD1306_WHITE);
    for (int y = 0; y < 4; ++y)
        for (int x = y % 2; x < 8; x += 2)
            display.fillRect(2 + x * 2, y * 2, 2, 2, SSD1306_BLACK);

    display.setTextColor(SSD1306_BLACK);
    textAt(22, 0, "DYNO");
    snprintf(buf, sizeof(buf), "%5u RPM", static_cast<unsigned>(data.rpm));
    textAt(72, 0, buf);

    display.setTextColor(SSD1306_WHITE);
    textAt(1, 9, "UNIT");
    textAt(48, 9, "IN");
    textAt(95, 9, "OUT");
    display.drawFastVLine(34, 9, 46, SSD1306_WHITE);
    display.drawFastVLine(81, 9, 46, SSD1306_WHITE);

    // Reduce precision if needed to fit seven characters per channel.
    auto number = [&](int x, int y, float value, int precision)
    {
        for (; precision >= 0; --precision)
        {
            if (snprintf(buf, sizeof(buf), "%7.*f", precision, value) == 7)
            {
                textAt(x, y, buf);
                return;
            }
        }
        textAt(x, y, "    OVF");
    };
    auto row = [&](int y, const char *label, float input, float output, int precision)
    {
        textAt(1, y, label);
        number(37, y, input, precision);
        number(85, y, output, precision);
    };
    const auto &in = data.powerIn;
    const auto &out = data.powerOut;
    row(17, "BUS V", in.voltage, out.voltage, 2);
    row(25, "SH mV", in.shuntMilliVolts, out.shuntMilliVolts, 2);
    row(33, "AMP A", in.current, out.current, 3);
    row(41, "PWR W", in.power, out.power, 2);
    row(49, "TEMPC", in.tempC, out.tempC, 2);

    // Motor, generator and ambient in Celsius. Hide disconnected probes.
    display.fillRect(0, 56, 128, 8, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
    auto temperature = [&](int x, char label, float value)
    {
        if (value >= -55 && value <= 125)
            snprintf(buf, sizeof(buf), "%c:%3.0f", label, value);
        else
            snprintf(buf, sizeof(buf), "%c: --", label);
        textAt(x, 57, buf);
        display.drawCircle(x + 31, 58, 1, SSD1306_BLACK);
        textAt(x + 35, 57, "C");
    };
    temperature(1, 'M', data.motorTemp);
    temperature(43, 'G', data.genTemp);
    temperature(85, 'A', data.ambientTemp);
    display.display();
}
