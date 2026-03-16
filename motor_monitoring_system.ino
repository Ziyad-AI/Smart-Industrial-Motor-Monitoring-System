#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD setup
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Sensor pins
const int tempPin = A0;
const int currentPin = A1;
const int buzzerPin = 8;

// Threshold values
float maxTemp = 45.0;
float maxCurrent = 2.0;

void setup() {
  lcd.begin(16, 2);
  lcd.backlight();

  pinMode(buzzerPin, OUTPUT);

  lcd.setCursor(0,0);
  lcd.print("Motor Monitor");
  delay(2000);
  lcd.clear();
}

void loop() {

  // Read temperature (TMP36)
  int tempValue = analogRead(tempPin);
  float voltage = tempValue * (5.0 / 1023.0);
  float temperature = (voltage - 0.5) * 100;

  // Read current sensor
  int currentValue = analogRead(currentPin);
  float currentVoltage = currentValue * (5.0 / 1023.0);
  float current = (currentVoltage - 2.5) / 0.185; 

  // Display temperature
  lcd.setCursor(0,0);
  lcd.print("T:");
  lcd.print(temperature);
  lcd.print("C ");

  // Display current
  lcd.print("I:");
  lcd.print(current);
  lcd.print("A ");

  // Alarm condition
  if (temperature > maxTemp || current > maxCurrent) {
    
    digitalWrite(buzzerPin, HIGH);

    lcd.setCursor(0,1);
    lcd.print("OVERLOAD ALERT ");
  }
  else {
    
    digitalWrite(buzzerPin, LOW);

    lcd.setCursor(0,1);
    lcd.print("Status: NORMAL ");
  }

  delay(1000);
}
