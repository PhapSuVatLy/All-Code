#define TRIGGER D1
#define ECHO    D2

// NodeMCU Pin D1 > TRIGGER | Pin D2 > ECHO
#include "DHTesp.h"
#include <ESP8266WiFi.h>


// You should get Auth Token in the Blynk App.
// Go to the Project Settings (nut icon).

// Your WiFi credentials.
// Set password to "" for open networks.
DHTesp dht;
float temperature, humidity;
unsigned long timeShowOled=millis();
char ssid[] = "Sao Le";
char pass[] = "77777777";
void setup() {
  Serial.begin (9600);
  pinMode(TRIGGER, OUTPUT);
  pinMode(ECHO, INPUT);
  dht.setup(16, DHTesp::DHT11);
}

void loop() {
  long duration, distance;
  digitalWrite(TRIGGER, LOW);  
  delayMicroseconds(2); 
  
  digitalWrite(TRIGGER, HIGH);
  delayMicroseconds(10); 
  
  digitalWrite(TRIGGER, LOW);
  duration = pulseIn(ECHO, HIGH);
  distance = (duration/2) / 29.1;
  Serial.println(distance);
  if(millis()-timeShowOled>dht.getMinimumSamplingPeriod()){
        float t = dht.getTemperature();
        float h = dht.getHumidity();
        if(dht.getStatusString()=="OK"){
          temperature=t;
          humidity=h;
          Serial.println(temperature);
          Serial.println(humidity);
        }
        timeShowOled=millis();
      }
}