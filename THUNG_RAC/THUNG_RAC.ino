#include "Adafruit_VL53L0X.h"
Adafruit_VL53L0X lox = Adafruit_VL53L0X();
#include <SoftwareSerial.h>
#include <JQ6500_Serial.h>
SoftwareSerial jq6500(D6, D7);
JQ6500_Serial mp3(jq6500);
#include "SRF05.h"
const int trigger = D0;
const int echo    = D5;
SRF05 SRF(trigger, echo);
#include <Servo.h>
Servo myservo;
#define servoPin D8
bool openState=false;
unsigned long timeReadSensor=millis();
unsigned long timeWaitOpen=millis();
int dis;
int dis2;


void setup() {
  Serial.begin(115200);

  Serial.print("SRF05_LIB_VERSION: ");
  SRF.setCorrectionFactor(1.035);

  openLid();
  delay(2000);
  closeLid();

  Serial.println("Adafruit VL53L0X test");
  if (!lox.begin()) {
    Serial.println(F("Failed to boot VL53L0X"));
    //while(1);
  }
  jq6500.begin(9600);
  mp3.reset();
  mp3.setVolume(100);
  mp3.setLoopMode(MP3_LOOP_NONE);
  if(mp3.getStatus() != MP3_STATUS_PLAYING){
    mp3.playFileByIndexNumber(1);  
  }
}

void loop() {
  VL53L0X_RangingMeasurementData_t measure;
  lox.rangingTest(&measure, false);
  if(millis()-timeReadSensor>500){
    dis = SRF.getCentimeter();
    Serial.println("SRF05: "+String(dis));
    if (measure.RangeStatus != 4) {  // phase failures have incorrect data
      Serial.print("Distance (mm): "); 
      dis2=measure.RangeMilliMeter/10;
      Serial.println(dis2);
    } else {
      Serial.println(" out of range ");
    }
    timeReadSensor=millis();
  }
  
  if(dis<10){
    if(dis2>10){
      if(openState==false){
        openLid();
        openState=true;
        if(mp3.getStatus() != MP3_STATUS_PLAYING){
          mp3.playFileByIndexNumber(2);  
        }
      }
    }else{
      if(mp3.getStatus() != MP3_STATUS_PLAYING){
        mp3.playFileByIndexNumber(6);  
      }
    }
    timeWaitOpen=millis();
  }else{
    if(openState==true && millis()-timeWaitOpen>3000){
      int num[] = {3, 4, 5}; // Khai báo mảng num
      int randomIndex = random(0, 3); // Lấy ngẫu nhiên một chỉ số từ 0 đến 3
      int randomValue = num[randomIndex]; // Lấy giá trị tương ứng từ mảng

      if(mp3.getStatus() != MP3_STATUS_PLAYING){
        mp3.playFileByIndexNumber(randomValue);  
      }
      closeLid();
      openState=false;
    }
  }
}
void openLid(){
  Serial.println("Open lid!");
  myservo.attach(servoPin,544,2450);
  delay(200);
  for(int i=130;i>0;i-=5){
    myservo.write(i);
    delay(5);
  }
  myservo.write(0);
  myservo.detach();
}
void closeLid(){
  Serial.println("Close lid!");
  myservo.attach(servoPin,544,2450);
  delay(200);
  for(int i=0;i<130;i+=5){
    myservo.write(i);
    delay(5);
  }
  myservo.write(130);
  myservo.detach();
}