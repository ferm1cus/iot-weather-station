#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "dolphin.h"

#define SEALEVELPRESSURE_HPA (1013.25)
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

unsigned long prev_time = 0;
const unsigned long interval = 30000UL;

Adafruit_BME280 bme;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire,  -1);

// put function declarations here:
void printReadings(float temp, float humidity, float pressure);
void drawScreen(float temp, float humidity, float pressure); 

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200); 
  Wire.begin(21, 22);

  if (!bme.begin(0x76)) {
    Serial.println("Failed to intialize BME280.");
    while (1);
  }
  Serial.println("BME280 initialized.");

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Failed to initialize SSD1306.");
    while(1) delay(10);
  }
  Serial.println("SSD1306 initialized.");

  // SSD1306 configs
  display.setTextColor(1);
  display.setTextWrap(false);
  display.cp437(true);
  display.clearDisplay();
  
  prev_time = millis() - interval;
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long cur_time = millis();

  if (cur_time - prev_time >= interval) {
    prev_time = cur_time;

    float temp = bme.readTemperature();
    float humidity = bme.readHumidity();
    float pressure = bme.readPressure() / 100.0F;

    printReadings(temp, humidity, pressure);

    drawScreen(temp, humidity, pressure);
  }
}

// put function definitions here:
void printReadings(float temp, float humidity, float pressure) {
  Serial.print("Temperature: ");
  Serial.print(temp, 1);
  Serial.print(" °C | Humidity: ");
  Serial.print(humidity, 1);
  Serial.print(" % | Pressure: ");
  Serial.print(pressure, 1);
  Serial.println(" hPa");
}

void drawScreen(float temp, float humidity, float pressure) {
    display.clearDisplay();

    // temerature reading
    display.setCursor(3, 4);
    display.print("Temperature:");

    display.setCursor(3, 14);
    display.print(temp, 1);
    display.write(248);
    display.print("C");

    // humidity reading
    display.setCursor(3, 24);
    display.print("Humidity:");

    display.setCursor(3, 33);
    display.print(humidity, 1);
    display.print(" %");

    // pressure_reading
    display.setCursor(4, 44);
    display.print("Pressure:");

    display.setCursor(3, 53);
    display.print(pressure, 1);
    display.print(" hPa");
    
    // flipper zero dolphin to fill space
    display.drawBitmap(69, 1, dolphin_bits, 59, 63, 1);
    display.display();
}