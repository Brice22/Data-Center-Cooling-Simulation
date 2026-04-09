#include <LiquidCrystal.h>
#include <DHT.h>

LiquidCrystal lcd(12, 11, 8, 9, 10, 13);
DHT dht(2, DHT11);

void setup() {
  // put your setup code here, to run once:
lcd.begin(16, 2);
lcd.setCursor(0,0);
lcd.print("Prime Data Ctr");
lcd.setCursor(0, 1);
lcd.print("BMS Cooling System");
delay(2000);
dht.begin();
pinMode(7, OUTPUT);
digitalWrite(7, HIGH);
}

void loop() {
  // put your main code here, to run repeatedly:
float tempC = dht.readTemperature();
float humid = dht.readHumidity();
float tempF = (tempC * 9.0 / 5.0) + 32.0;

int potValue = analogRead(A0);
float setpoint = map(potValue, 0, 1023, 600, 900) / 10.0;

lcd.clear();
lcd.setCursor(0, 0);
lcd.print("Temp:");
lcd.print(tempF, 1);
lcd.print("F ");
if (tempF >= setpoint) {
  digitalWrite(7, LOW);
  lcd.print("Cooling");
} else{
  digitalWrite(7, HIGH);
  lcd.print("Normal");
}

lcd.setCursor(0, 1);
lcd.print("Humid:");
lcd.print(humid, 0);
lcd.print("%");
lcd.print(" SP:");
lcd.print(setpoint, 0);
lcd.print("F");




delay(2000);
}
