/*
 *    DynoTypes.hpp
 *
 *    Data type structs
 *
 */

#ifndef DYNOTYPES_HPP
#define DYNOTYPES_HPP

#include <cstdlib>

struct PowerReading
{
    float voltage;
    float current;
    float power;
    float tempC;
    int64_t timestamp;
};

struct MotorParams
{
    uint8_t pwm_pin;
    uint8_t pwm_freq;
    uint8_t ledc_channel;
    uint8_t resolution;
    uint16_t max_duty;
    uint16_t neutral_duty;
    uint16_t min_duty;
    uint16_t max_pw_us;
    uint16_t min_pw_us;
};


#endif