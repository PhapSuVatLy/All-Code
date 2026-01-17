#include <OneWire.h>
#include <DallasTemperature.h>
unsigned int t;
float n;
#define ONE_WIRE_BUS 4          // Cài đặt chân GPIO sử dụng chân D2

OneWire oneWire(ONE_WIRE_BUS); // sử dụng chân D2 để giao tiếp onewire

DallasTemperature nhietdo(&oneWire); //liên kết hai thư viện và đọc giá trị cảm biến 
 
void setup(void) {
  Serial.begin(9600);
  nhietdo.begin(); 
}
 
void loop() {
  
  if(millis()-t >1000) {
    // Yêu cầu thông tin từ cảm biến
    nhietdo.requestTemperatures(); 
    Serial.print("Nhiet do:");
   // in giá trị cảm biến ra màn hình
    Serial.println(nhietdo.getTempCByIndex(0)); 
    t=millis();
  }
}
