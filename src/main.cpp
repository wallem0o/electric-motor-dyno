/*
 *    main.cpp
 *
 *    Contains the main loop
 */

#include <cmath>
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include "DynoConfig.hpp"
#include "MotorControl.hpp"
#include "PowerMonitor.hpp"
#include "TempMonitor.hpp"
#include "LEDControl.hpp"

namespace
{
  Adafruit_NeoPixel boardLed(1, LED_PIN, NEO_GRB + NEO_KHZ800);

  OneWire oneWire(ONE_WIRE_BUS);
  DallasTemperature tempBus(&oneWire);

  TempMonitor motorTemp(tempBus, MOTOR_TEMP_ADDR);
  TempMonitor generatorTemp(tempBus, GEN_TEMP_ADDR);
  TempMonitor ambientTemp(tempBus, AMBIENT_TEMP_ADDR);

  PowerMonitor inputPower(INA228_1_ADDR, INA_MAX_CURRENT, INA_SHUNT);
  PowerMonitor outputPower(INA228_2_ADDR, INA_MAX_CURRENT, INA_SHUNT);

  MotorParams bldcParams{
      PWM_PIN,
      PWM_FREQ,
      LEDC_CHANNEL,
      RESOLUTION,
      MAX_DUTY_CYCLE,
      NEUTRAL_DUTY_CYCLE,
      MIN_DUTY_CYCLE,
      MAX_PW_US,
      MIN_PW_US};

  MotorControl bldc(bldcParams, VRY_PIN);

  void printAddress(DeviceAddress deviceAddress)
  {
    for (uint8_t i = 0; i < 8; i++)
    {
      if (deviceAddress[i] < 16)
        Serial.print("0");
      Serial.print(deviceAddress[i], HEX);
    }
  }
}

OneWire onewire(ONE_WIRE_BUS);
DallasTemperature tempSensors(&onewire);
DeviceAddress thermom_1, thermom_2, thermom_3;

void setup()
{
  Serial.begin(115200);

  initWS2812B(boardLed);
  setWS2812BtoGREEN(boardLed);
  Serial.println("\nProgram commence");

  analogSetAttenuation(ADC_11db);

  tempSensors.begin();
  Serial.print("Locating devices...");
  Serial.print("Found ");
  Serial.print(tempSensors.getDeviceCount(), DEC);
  Serial.println(" devices.");
  tempSensors.getAddress(thermom_1, 0);
  tempSensors.getAddress(thermom_2, 1);
  tempSensors.getAddress(thermom_3, 2);

  Serial.print("Device 0 Address: ");
  printAddress(thermom_1);
  Serial.println();

  Serial.print("Device 1 Address: ");
  printAddress(thermom_2);
  Serial.println();

  Serial.print("Device 2 Address: ");
  printAddress(thermom_3);
  Serial.println();

  pinMode(HALL_PIN, INPUT_PULLUP);

  Wire.setPins(SDA_PIN, SCL_PIN);
  bool success = Wire.begin();

  for (int i = 0; i < 127; i++)
  {
    Wire.beginTransmission(i);
    if (Wire.endTransmission() == 0)
    {
      Serial.println(i, HEX);
    }
  }

  if (success)
  {
    Serial.println("I2C controller initialized.");

    inputPower.init();
    outputPower.init();
  }

  else
  {
    Serial.println("I2C Connection Failed.");
    while (1)
    {
      setWS2812BtoRED(boardLed);
      delay(300);
    }
  }

  bldc.init();
  bldc.arm();

}

void loop()
{
  setWS2812BtoPURPLE(boardLed);
  Serial.println("Program looping...");

  int hallState = digitalRead(12);

  bldc.runMotor();

  tempSensors.requestTemperatures();

  float tempC_1 = tempSensors.getTempCByIndex(0);
  float tempC_2 = tempSensors.getTempCByIndex(1);
  float tempC_3 = tempSensors.getTempCByIndex(2);

  PowerReading inputReading = inputPower.getReading();
  PowerReading outputReading = outputPower.getReading();
}
