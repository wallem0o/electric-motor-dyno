/*
 *    Motor.hpp
 *
 */

#include <algorithm>
#include <cmath>
#include <Arduino.h>
#include "MotorControl.hpp"

bool MotorControl::init()
{
    if (ledcSetup(params.ledc_channel, params.pwm_freq, params.resolution) == 0)
    {
        Serial.println("Failed to initialize LEDC.");
        return false;
    }
    Serial.println("LEDC initialized");
    return true;
}

void MotorControl::arm()
{
    ledcAttachPin(params.pwm_pin, params.ledc_channel);
    ledcWrite(params.ledc_channel, params.neutral_duty);
    Serial.println("Listen for ESC arming tone...");
    delay(5000);
}

void MotorControl::runMotor(bool display)
{
    uint16_t yRaw = analogRead(joystickPin);
    uint16_t throttleDuty = joystickDuty(yRaw);
    ledcWrite(params.ledc_channel, throttleDuty);

    if (display)
    {
        Serial.println(yRaw);
        Serial.println(throttleDuty);
    }
}

uint16_t MotorControl::joystickDuty(uint16_t raw)
{
    float yFactor = (raw - 2048.0) / 2048.0;

    if (abs(yFactor) < 0.08)
    {
        return params.neutral_duty;
    }

    else
    {
        uint16_t pw = clampPW(1500 + round(yFactor * 500));
        uint16_t duty = (pw * (1U << params.resolution)) / (1000000U / params.pwm_freq);
        ;
        return duty;
    }
}

uint16_t MotorControl::clampPW(uint16_t value)
{
    return std::max(params.min_pw_us,
                    std::min(params.max_pw_us, value));
}