#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <Adafruit_BMP280.h>
#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// We'll try to use BME first, fall back to BMP
Adafruit_BME280 bme;
Adafruit_BMP280 bmp;
bool isBME = false;
bool isBMP = false;

void setup() {
  lcd.begin(16,2);
  lcd.print("Starting...");
  delay(800);
  lcd.clear();

  Wire.begin();
  // Try BME addresses
  if (bme.begin(0x76) || bme.begin(0x77)) {
    isBME = true;
    lcd.print("BME280 found");
    delay(800);
    return;
  }
  // Try BMP addresses
  if (bmp.begin(0x76) || bmp.begin(0x77)) {
    isBMP = true;
    lcd.print("BMP280 found");
    delay(800);
    return;
  }

  lcd.print("No sensor!");
}

void loop() {
  lcd.clear();
  if (isBME) {
    float t = bme.readTemperature();
    float p = bme.readPressure() / 100.0;
    lcd.setCursor(0,0);
    lcd.print("T:");
    lcd.print(t,1);
    lcd.print("C");
    lcd.setCursor(0,1);
    lcd.print("P:");
    lcd.print(p,1);
    lcd.print("hPa");
  } else if (isBMP) {
    float t = bmp.readTemperature();
    float p = bmp.readPressure() / 100.0;
    lcd.setCursor(0,0);
    lcd.print("T:");
    lcd.print(t,1);
    lcd.print("C");
    lcd.setCursor(0,1);
    lcd.print("P:");
    lcd.print(p,1);
    lcd.print("hPa");
  } else {
    lcd.print("No sensor detected");
  }
  delay(1000);
}
