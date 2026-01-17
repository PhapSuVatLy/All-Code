#include <OneWire.h>
#include <DallasTemperature.h>
unsigned int t;
float n;
#define ONE_WIRE_BUS 4        // Cài đặt chân GPIO sử dụng chân D2
#define TRIGGER D8
#define ECHO    D7
OneWire oneWire(ONE_WIRE_BUS); // sử dụng chân D2 để giao tiếp onewire
unsigned long timeUpdate;
DallasTemperature nhietdo(&oneWire); //liên kết hai thư viện và đọc giá trị cảm biến 
 
void setup(void) {
  Serial.begin(9600);
    pinMode(TRIGGER, OUTPUT);
  pinMode(ECHO, INPUT);
  nhietdo.begin(); 
}
 
void loop() {
  if(millis()-timeUpdate >1000) {
  long duration, distance;
  digitalWrite(TRIGGER, LOW);  
  delayMicroseconds(2); 
  
  digitalWrite(TRIGGER, HIGH);
  delayMicroseconds(10); 
  
  digitalWrite(TRIGGER, LOW);
  duration = pulseIn(ECHO, HIGH);
  distance = (duration/2) / 29.1;
  Serial.println(distance);
    nhietdo.requestTemperatures(); 
    Serial.print("Nhiet do:");
   // in giá trị cảm biến ra màn hình
    Serial.println(nhietdo.getTempCByIndex(0)); 
    timeUpdate = millis();
  }
}
