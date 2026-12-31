/*
 *    config.hpp
 *
 *    Configurations header file
 *    Constants and enums
 */

#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <cstdint>

// pins
constexpr uint16_t LED_PIN = 48;
constexpr uint8_t HALL_PIN = 12;
constexpr uint8_t ONE_WIRE_BUS = 9;
constexpr uint8_t SDA_PIN = 3;
constexpr uint8_t SCL_PIN = 46;
constexpr uint8_t PWM_PIN = 15;
constexpr uint8_t VRY_PIN = 1;

// motor
constexpr uint8_t PWM_FREQ = 50;
constexpr uint8_t LEDC_CHANNEL = 0;
constexpr uint8_t RESOLUTION = 14;
constexpr uint16_t MIN_PW_US = 1000;
constexpr uint16_t MAX_PW_US = 2000;
constexpr uint16_t MIN_DUTY_CYCLE = (1000 * 16384) / 20000;
constexpr uint16_t NEUTRAL_DUTY_CYCLE = (1500 * 16384) / 20000;
constexpr uint16_t MAX_DUTY_CYCLE = (MAX_PW_US * 16384) / 20000; // When fully set up, test for true max with rpm graph.
constexpr uint8_t MOTOR_TEMP_ADDR[8] = {
    0x28, 0xFF, 0xCA, 0x28, 0x4A, 0x04, 0x00, 0xDB};
constexpr uint8_t GEN_TEMP_ADDR[8] = {
    0x28, 0xC4, 0x1B, 0x1F, 0x00, 0x00, 0x80, 0x7F};
constexpr uint8_t AMBIENT_TEMP_ADDR[8] = {
    0x28, 0x22, 0x18, 0x1F, 0x00, 0x00, 0x80, 0xAA};

// ina
constexpr uint8_t INA228_1_ADDR = 0x40;
constexpr uint8_t INA228_2_ADDR = 0x41;
constexpr uint8_t INA_MAX_CURRENT = 80;
constexpr float INA_SHUNT = 0.002f;

// hall
constexpr uint32_t TIMEOUT_US = 200000;

#endif