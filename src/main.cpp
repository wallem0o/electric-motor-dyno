#include <Arduino.h>
#include <cmath>
#include <Adafruit_NeoPixel.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <INA228.h>

constexpr int LED_PIN = 48;
constexpr int HALL_PIN = 12;
constexpr int ONE_WIRE_BUS = 9;
constexpr int SDA_PIN = 3;
constexpr int SCL_PIN = 46;
constexpr int PWM_PIN = 15;
constexpr int VRY_PIN = 1;

constexpr int PWM_FREQ = 50;
constexpr int LEDC_CHANNEL = 0;
constexpr int RESOLUTION = 14;
constexpr int MIN_PW_US = 1000;
constexpr int MAX_PW_US = 2000;
constexpr uint16_t MIN_DUTY_CYCLE = (1000 * 16384) / 20000;
constexpr uint16_t NEUTRAL_DUTY_CYCLE = (1500 * 16384) / 20000;
constexpr uint16_t MAX_DUTY_CYCLE = (MAX_PW_US * 16384) / 20000; // When fully set up, test for true max with rpm graph.

Adafruit_NeoPixel boardLed(1, LED_PIN, NEO_GRB + NEO_KHZ800);
OneWire onewire(ONE_WIRE_BUS);
DallasTemperature tempSensors(&onewire);
INA228 ina228_1(0x40);
INA228 ina228_2(0x41);
DeviceAddress thermom_1, thermom_2, thermom_3;

void setup()
{
  Serial.begin(115200);

  boardLed.begin();
  boardLed.setBrightness(100);
  boardLed.setPixelColor(0, 255, 165, 0);
  boardLed.show();

  Serial.println();
  Serial.println("Program initialized...");

  analogSetAttenuation(ADC_11db);

  tempSensors.begin();
  Serial.print("Locating devices...");
  Serial.print("Found ");
  Serial.print(tempSensors.getDeviceCount(), DEC);
  Serial.println(" devices.");
  tempSensors.getAddress(thermom_1, 0);
  tempSensors.getAddress(thermom_2, 1);
  tempSensors.getAddress(thermom_3, 2);

  void printAddress(DeviceAddress deviceAddress);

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

    if (ina228_1.begin())
    {
      Serial.println("INA228_1  successfully connected.");
      ina228_1.setMaxCurrentShunt(80, 0.002);
    }
    else
    {
      Serial.println("Failed to connect to INA228_1 sensor.");
    }

    if (ina228_2.begin())
    {
      Serial.println("INA228_2 successfully connected.");
      ina228_2.setMaxCurrentShunt(80, 0.002);
    }
    else
    {
      Serial.println("Failed to connect to INA228_2 sensor.");
      while (1)
        ;
    }
  }

  else
  {
    Serial.println("I2C Connection Failed.");
  }

  ledcSetup(LEDC_CHANNEL, PWM_FREQ, RESOLUTION);
  Serial.println("LEDC initializing...");
  ledcAttachPin(PWM_PIN, LEDC_CHANNEL);
  Serial.println("Arming motor...");
  ledcWrite(LEDC_CHANNEL, NEUTRAL_DUTY_CYCLE);
  delay(5000);

  boardLed.setPixelColor(0, 125, 0, 255);
  boardLed.show();
  Serial.println("Program looping...");
}

void loop()
{

  int joystickDuty(int raw);

  int hallState = digitalRead(12);
  int yRaw = analogRead(VRY_PIN);
  uint16_t throttleDuty = joystickDuty(yRaw);
  ledcWrite(LEDC_CHANNEL, throttleDuty);

  Serial.println(throttleDuty);

 // tempSensors.requestTemperatures();

  float tempC_1 = tempSensors.getTempCByIndex(0);
  float tempC_2 = tempSensors.getTempCByIndex(1);
  float tempC_3 = tempSensors.getTempCByIndex(2);

  float busVoltage1 = ina228_1.getBusVoltage();
  float current1 = ina228_1.getCurrent();
  float inaTempC1 = ina228_1.getTemperature();
  float busVoltage2 = ina228_2.getBusVoltage();
  float current2 = ina228_2.getCurrent();
  float inaTempC2 = ina228_2.getTemperature();
}

void printAddress(DeviceAddress deviceAddress)
{
  for (uint8_t i = 0; i < 8; i++)
  {
    // zero pad the address if necessary
    if (deviceAddress[i] < 16)
      Serial.print("0");
    Serial.print(deviceAddress[i], HEX);
  }
}

int joystickDuty(int raw)
{
  int clampPW(int value);
  float yFactor = (raw - 2048) / 2048.0;

  if (abs(yFactor) < 0.08) {
    return NEUTRAL_DUTY_CYCLE;
  }

  else {
    int pw = clampPW(1500 + round(yFactor * 500));
    int duty = (pw * 16384) / 20000;
    return duty;
  }
}

int clampPW(int value)
{
  return max(MIN_PW_US, min(MAX_PW_US, value));
}