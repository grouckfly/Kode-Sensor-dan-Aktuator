#include "DHT.h" 
#include <LiquidCrystal_I2C.h> 

#define DHTPIN 11     
#define DHTTYPE DHT11

LiquidCrystal_I2C lcd(0x27, 20, 4);
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  Serial.println("Pengujian DHT11!");
  dht.begin();
  lcd.init();      
  lcd.backlight(); 
}

void loop() {
  delay(500);

  float humidity_1 = dht.readHumidity();
  float celcius_1 = dht.readTemperature();

  if (isnan(humidity_1) || isnan(celcius_1)) {
    Serial.println("Pembacaan data dari module sensor gagal!");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Gagal Baca Sensor");
    return;
  }
  
  float htoc = dht.computeHeatIndex(celcius_1, humidity_1, false);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Suhu       : ");
  lcd.print(celcius_1);
  lcd.write(223);
  lcd.print("C");

  lcd.setCursor(0, 1); 
  lcd.print("Kelembapan : ");
  lcd.print(humidity_1);
  lcd.print(" %");
  
  lcd.setCursor(0, 2); 
  lcd.print("Indeks Panas: ");
  lcd.print(htoc);

  Serial.print("Suhu: ");
  Serial.print(celcius_1);
  Serial.print("°C | ");
  Serial.print("Kelembapan: ");
  Serial.print(humidity_1);
  Serial.println(" %");
}