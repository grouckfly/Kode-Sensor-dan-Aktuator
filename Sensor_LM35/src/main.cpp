#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
const int PIN_LM35 = A1;
LiquidCrystal_I2C lcd(0x27, 20, 4);

void setup() {
  Serial.begin(9600);
  Wire.begin();
  lcd.init();
  lcd.backlight();
  analogReference(INTERNAL);
  
}

void loop() {
  int nilaiADC = analogRead(PIN_LM35);
  float suhuCelsius = (nilaiADC / 1023.0) * 110.0;
  
  Serial.print("Nilai ADC: ");
  Serial.print(nilaiADC);
  Serial.print(" -> Suhu: ");
  Serial.print(suhuCelsius, 2);
  Serial.println(" C");
  
  lcd.setCursor(0, 0);
  lcd.print("Suhu Ruangan:");
  
  lcd.setCursor(0, 1);
  lcd.print(suhuCelsius, 2);
  lcd.print(" ");
  lcd.write(223);
  lcd.print("C");
  
  delay(1000);
}