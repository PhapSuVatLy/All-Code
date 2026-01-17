#define BLYNK PRINT Serial
#include <ESP826WiFi.h>
#include <BlynkSimpleEsp8266.h>
#define ENA   5          // Enable/speed motors Right        GPIO14(D1)
#define ENB   12          // Enable/speed motors Left         GPIO12(D6)
#define IN_1  4          // L298N in1 motors Right           GPIO15(D2)
#define IN_2  0          // L298N in2 motors Right           GPIO13(D3)
#define IN_3  2           // L298N in3 motors Left            GPIO2(D4)
#define IN_4  14           // L298N in4 motors Left            GPIO0(D5)
#define Led 16 //D0
#define Coi 3 // RX
#define Trig 15 //D8
#define Echo 13 //D7
#define LedBack 1 //tx

char auth[] = "sjdflkajsdlfajsd";
char ssid[] = "Sao Le";
char pass[] = "77777777";
BlynkTimer timer;
int pinValue;
int minRange = 312;
int maxRange = 717;
int tocdoxe = 255;
long thoigian;
int khangcach;
int x, y;
void tien() {
        digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, HIGH);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, HIGH);
      analogWrite(ENB, speedCar);
}
void lui()
{
        digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, HIGH);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, HIGH);
      analogWrite(ENB, speedCar);
}
void dung()
{
        digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, HIGH);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, HIGH);
      analogWrite(ENB, speedCar);
}
void retrai()
{
        digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, HIGH);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, HIGH);
      analogWrite(ENB, speedCar);
}
void rephai()
{
        digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, HIGH);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, HIGH);
      analogWrite(ENB, speedCar);
}
BLYNK_WRITE(V0) {
{// min 312, max 712
  x = param[0].asInt();
  y = param[1].asInt();
  if (y < maxRange && y > minRange && x < maxRange && x > minRange) {
    dung(); digitalWrite(Ledlui, LOW);
  }
  else if (y >= maxRange && x >= minRange && x <= maxRange) {
    tien(); if(khoangcach < 50) {dung();}
  } else if (x >= maxRange && y >= minRange && y <=maxRange) {
    rephai();
  } else if (x <=minRange && y >= minRange && y <=maxRange) {
    retrai();
  } else if (y <=minRange && x >= minRange && x <= maxRange) {
    lui(); digitalWrite(Ledlui, HIGH);
  }
}
}
BLYNK_WRITE(V1) {
  int pinValue = param.asInt();
  if (pinValue == 1)
}
BLYNK_WRITE(V1) {
  int pinValue = param.asInt();
  if (pinValue == 1) {
    digitalWrite(Led, HIGH);
  } else {
    digitalWrite(Led, LOW);
  }
}
BLYNK_WRITE(V2) {
  int pinValue = param.asInt();
  if (pinValue == 1) {
    digitalWrite(coi, HIGH);
  } else {
    digitalWrite(Coi, LOW);
  }
}
BLYNK_WRITE(V3) {
  int pinValue = param.asInt();
}
void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN_1, OUTPUT);
  pinMode(IN_2, OUTPUT);
  pinMode(IN_3, OUTPUT);
  pinMode(IN_4, OUTPUT);
  pinMode(Led, OUTPUT);
  pinMode(Coi, OUTPUT);
  pinMode(Trig, OUTPUT);
  pinMode(Echo, OUTPUT);
  pinMode(LedBack, OUTPUT);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  Blynk.begin(auth, ssid, pass, "blynk.htpro.vn", 8080);
}

void loop() {
  {
    if(pinValue == 1)
    {
      digitalWrite(Trig, LOW);  
      delayMicroseconds(2); 
      
      digitalWrite(Trig, HIGH);
      delayMicroseconds(10); 
      
      digitalWrite(Trig, LOW);
      thoigian = pulseIn(Echo, HIGH);
      khoangcach = (duration/2) / 29.1;
    } else {
      khoangcach = 100;
    }
    if (khoangcach < 5 && (y >=maxRange && x >= minRange && x <=maxRange))
    {
      dung();
      digitalWrite(Led, HIGH);
    }
    Blynk.virtualWrite(V4, khoangcach);
  }
  Blynk.run();
  timer.run();

}
