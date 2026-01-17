#define BLYNK_TEMPLATE_ID "TMPLbkhBDhtW"
#define BLYNK_DEVICE_NAME "2DS18B20"
#define BLYNK_FIRMWARE_VERSION        "0.1.0"
#define BLYNK_PRINT Serial
#define APP_DEBUG
#define USE_WEMOS_D1_MINI
#include "BlynkEdgent.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);
byte degree[8] = {0B01110,0B01010,0B01110,0B00000,
                  0B00000,0B00000,0B00000,0B00000};
#include <OneWire.h>
#include <DallasTemperature.h>
#define ONE_WIRE_BUS 14
#define TEMPERATURE_PRECISION 9 // Lower resolution
OneWire oneWire(ONE_WIRE_BUS); 
DallasTemperature sensors(&oneWire);
int numberOfDevices; // Number of temperature devices found
DeviceAddress tempDeviceAddress; // We'll use this variable to store a found device address
unsigned long times=millis();
float nhietdo1=33.9;
float nhietdo2=35.9;
float hieuchinh1=0.0;
float hieuchinh2=0.0;
WidgetLED ledconnect(V0);

void setup(){
  Serial.begin(115200);
  delay(100);
  Wire.begin();
  lcd.init();
  lcd.clear();
  lcd.backlight();
  lcd.createChar(0, degree);
  lcd.setCursor(4,0);        
  lcd.print("He thong");    
  lcd.setCursor(0,1);        
  lcd.print("canh bao nhiet!");
  delay(2000);
  lcd.clear();
  lcd.setCursor(1,0);        
  lcd.print("Dang thiet lap");    
  lcd.setCursor(2,1);        
  lcd.print("cau hinh...!");
  delay(2000);
  Serial.println("Dallas Temperature IC Control Library Demo");
  sensors.begin();
  numberOfDevices = sensors.getDeviceCount();
  Serial.print("Locating devices...");
  Serial.print("Found ");
  Serial.print(numberOfDevices, DEC);
  Serial.println(" devices.");

  Serial.print("Parasite power is: "); 
  if (sensors.isParasitePowerMode()) Serial.println("ON");
  else Serial.println("OFF");
  
  for(int i=0;i<numberOfDevices; i++)
  {
    // Search the wire for address
    if(sensors.getAddress(tempDeviceAddress, i)){
      Serial.print("Found device ");
      Serial.print(i, DEC);
      Serial.print(" with address: ");
      printAddress(tempDeviceAddress);
      Serial.println();
      
      Serial.print("Setting resolution to ");
      Serial.println(TEMPERATURE_PRECISION, DEC);
      
      // set the resolution to TEMPERATURE_PRECISION bit (Each Dallas/Maxim device is capable of several different resolutions)
      sensors.setResolution(tempDeviceAddress, TEMPERATURE_PRECISION);
      
      Serial.print("Resolution actually set to: ");
      Serial.print(sensors.getResolution(tempDeviceAddress), DEC); 
      Serial.println();
    }else{
      Serial.print("Found ghost device at ");
      Serial.print(i, DEC);
      Serial.print(" but could not detect address. Check power and cabling");
    }
  }
  BlynkEdgent.begin();

  lcd.clear();
  lcd.setCursor(0,0);        
  lcd.print("T1:");  
  lcd.setCursor(0,1);     
  lcd.print(nhietdo1,1); 
  lcd.write(0);
  lcd.print("C ");
 
  lcd.setCursor(9,0);        
  lcd.print("T2:");
  lcd.setCursor(9,1);       
  lcd.print(nhietdo2,1); 
  lcd.write(0);
  lcd.print("C ");
}
void printTemperature(DeviceAddress deviceAddress){
  // method 1 - slower
  Serial.print("Temp C: ");
  Serial.print(sensors.getTempC(deviceAddress));
  Serial.print(" Temp F: ");
  Serial.print(sensors.getTempF(deviceAddress)); // Makes a second call to getTempC and then converts to Fahrenheit
}
void loop() {
  BlynkEdgent.run();
  if(millis()-times>1000){
    sensors.requestTemperatures();
    for(int i=0;i<numberOfDevices; i++){
      if(sensors.getAddress(tempDeviceAddress, i)){
        float temp = sensors.getTempC(tempDeviceAddress);
        if(temp>0){
          if(i==0){
            nhietdo1=temp + hieuchinh1;
          }else if(i==1){
            nhietdo2=temp + hieuchinh2;
          }
        }
      }
    }
    lcd.setCursor(0,1);               
    lcd.print(nhietdo1,1); 
    lcd.write(0);
    lcd.print("C ");
   
    lcd.setCursor(9,1);              
    lcd.print(nhietdo2,1); 
    lcd.write(0);
    lcd.print("C ");

    Blynk.virtualWrite(V1,nhietdo1);
    Blynk.virtualWrite(V2,nhietdo2);

    if (ledconnect.getValue()) {
      ledconnect.off();
    } else {
      ledconnect.on();
    }
    times=millis();
  }
}
void printAddress(DeviceAddress deviceAddress){
  for (uint8_t i = 0; i < 8; i++){
    if (deviceAddress[i] < 16) Serial.print("0");
    Serial.print(deviceAddress[i], HEX);
  }
}
BLYNK_CONNECTED() {
  Blynk.syncVirtual(V3,V4);
}
BLYNK_WRITE(V3){
  hieuchinh1 = param.asFloat();
  Serial.println("Hiệu chỉnh 1: " + String(hieuchinh1));
}
BLYNK_WRITE(V4){
  hieuchinh2 = param.asFloat();
  Serial.println("Hiệu chỉnh 2: " + String(hieuchinh2));
}
