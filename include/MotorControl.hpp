/*
 *    MotorControl.hpp
 *
 *    Motor class
 */

#ifndef MotorControl_HPP
#define MotorControl_HPP

#include <cstdint>
#include "DynoTypes.hpp"

class MotorControl
{
public:
    MotorControl(const MotorParams& params_, const uint8_t joystickPin_) : params(params_), joystickPin(joystickPin_) {}

    bool init();
    void arm();
    void runMotor(bool display);

private:
    MotorParams params;
    uint8_t joystickPin;
    uint16_t joystickDuty(uint16_t raw);
    uint16_t clampPW(uint16_t value);
};

#endif