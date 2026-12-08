// #include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

#define SEALEVELPRESSURE_HPA (1013.25)

unsigned long prev_time = 0;
const unsigned long interval = 30000UL;

Adafruit_BME280 bme;

// put function declarations here:

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200); // baud rate
  Wire.begin(21, 22); // SDA, SCL
  if (!bme.begin(0x76)) {
    Serial.println("Could not find valid BME280 sensor, check wiring!");
    while (1);
  }
  Serial.println("BME280 initialized.");
  
  prev_time = millis() - interval;
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long cur_time = millis();

  if (cur_time - prev_time >= interval) {
    prev_time = cur_time;

    Serial.println("=================================");
    Serial.print("Temperature: ");
    Serial.print(bme.readTemperature());
    Serial.println(" °C");

    Serial.print("Humidity: ");
    Serial.print(bme.readHumidity());
    Serial.println(" %");

    Serial.print("Pressure: ");
    Serial.print(bme.readPressure() / 100.0F);
    Serial.println(" hPa");
  }
}

// put function definitions here:
