#include <Wire.h>
#include <Adafruit_BMP280.h>

Adafruit_BMP280 bmp;

int potPin = 2;      
int ledPin = 9;      

const float HYSTERESIS = 0.5; 
bool ketelAan = false;

void setup() {
  Serial.begin(115200);

  Wire.begin(19, 18); 

  analogReadResolution(12);          
  analogSetAttenuation(ADC_11db);    

  pinMode(ledPin, OUTPUT);

  if (!bmp.begin(0x76)) {
    if (!bmp.begin(0x77)) {
      Serial.println("BMP280 niet gevonden!");
      while(1);
    } else {
      Serial.println("BMP280 gevonden op 0x77!");
    }
  } else {
    Serial.println("BMP280 gevonden op 0x76!");
  }
}

void loop() {
  float tempSensor = bmp.readTemperature();

  int potValue = analogRead(potPin); 
  float tempGewenst = map(potValue, 0, 4095, 0, 34);

  if (tempSensor < tempGewenst - HYSTERESIS) {
    ketelAan = true;
  } else if (tempSensor > tempGewenst + HYSTERESIS) {
    ketelAan = false;
  }
  digitalWrite(ledPin, ketelAan ? HIGH : LOW);

  Serial.print("Temperatuur sensor = ");
  Serial.print(tempSensor);
  Serial.print(" °C, Gewenste temperatuur = ");
  Serial.print(tempGewenst);
  Serial.print(" °C, Ketel = ");
  Serial.println(ketelAan ? "AAN" : "UIT");

  delay(50);
}