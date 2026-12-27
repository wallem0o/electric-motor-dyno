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
#include <cstring>
#include "DynoConfig.hpp"
#include "MotorControl.hpp"
#include "PowerMonitor.hpp"
#include "LEDControl.hpp"
#include "DisplayControl.hpp"

namespace
{
	Adafruit_NeoPixel boardLed(1, LED_PIN, NEO_GRB + NEO_KHZ800);

	PowerMonitor inputPower(INA228_1_ADDR, INA_MAX_CURRENT, INA_SHUNT);
	PowerMonitor outputPower(INA228_2_ADDR, INA_MAX_CURRENT, INA_SHUNT);

	OneWire onewire(ONE_WIRE_BUS);
	DallasTemperature tempSensors(&onewire);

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

	DisplayControl oled;
	bool oledReady = false;
	DataReading data{};
	uint32_t lastDisplayUpdate = 0;

	void printAddress(DeviceAddress deviceAddress)
	{
		for (uint8_t i = 0; i < 8; i++)
		{
			if (deviceAddress[i] < 16)
				Serial.print("0");
			Serial.print(deviceAddress[i], HEX);
		}
		Serial.println();
	}

	void scanI2C(TwoWire &bus = Wire)
	{
		for (uint8_t addr : {0x3C, 0x40, 0x41})
		{
			bus.beginTransmission(addr);
			uint8_t err = bus.endTransmission();

			if (err == 0)
				Serial.printf("0x%02X: FOUND\n", addr);
			else
				Serial.printf("0x%02X: FAILED (error %u)\n", addr, err);
		}
	}
}

void setup()
{
	Serial.begin(115200);

	initWS2812B(boardLed);
	delay(1000);
	setWS2812BtoPURPLE(boardLed);
	Serial.println("\nProgram commence.");

	analogSetAttenuation(ADC_11db);

	tempSensors.begin();
	tempSensors.setWaitForConversion(false);

	DeviceAddress test1, test2, test3;
	tempSensors.getAddress(test1, 0);
	tempSensors.getAddress(test2, 1);
	tempSensors.getAddress(test3, 2);

	printAddress(test1);
	printAddress(test2);
	printAddress(test3);

	pinMode(HALL_PIN, INPUT_PULLUP);

	if (Wire.begin(SDA_PIN, SCL_PIN, 100000))
	{
		Serial.println("I2C controller initialized.");

		Serial.println("I2C scan at startup");
		scanI2C();
		Serial.println("Finished scan");

		inputPower.init();
		outputPower.init();
		Serial.println("I2C scan immediately before oled.init()");
		scanI2C();
		oledReady = oled.init();
		Serial.println("I2C scan immediately after oled.init()");
		scanI2C();
		Serial.println("Finished post-OLED scan");
	}

	else
	{
		Serial.println("I2C Connection Failed.");
		while (1)
		{
			setWS2812BtoRED(boardLed);
			delay(500);
			setWS2812BtoOFF(boardLed);
			delay(500);
		}
	}

	bldc.init();
	bldc.arm();
	delay(1000);
}

void loop()
{
	setWS2812BtoGREEN(boardLed);
	Serial.println("\nProgram looping...");

	int hallState = digitalRead(12);

	bldc.runMotor(false);

	tempSensors.requestTemperatures();

	float motorTempC = tempSensors.getTempC(MOTOR_TEMP_ADDR);
	float genTempC = tempSensors.getTempC(GEN_TEMP_ADDR);
	float ambTempC = tempSensors.getTempC(AMBIENT_TEMP_ADDR);

	Serial.printf("Temps: %.2f, %.2f, %.2f\n\n", motorTempC, genTempC, ambTempC);

	data.powerIn = inputPower.getReading();
	data.powerOut = outputPower.getReading();

	data.motorTemp = motorTempC;
	data.genTemp = genTempC;
	data.ambientTemp = ambTempC;

	data.rpm = 12480; // Temporary test value

	inputPower.displayReadingSERIAL(data.powerIn);
	outputPower.displayReadingSERIAL(data.powerOut);

	if (oledReady && millis() - lastDisplayUpdate >= 200)
	{
		oled.displayData(data);
		lastDisplayUpdate = millis();
	}

	delay(100);
}
