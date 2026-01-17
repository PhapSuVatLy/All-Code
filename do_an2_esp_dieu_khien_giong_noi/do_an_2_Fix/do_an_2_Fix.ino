#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>

// const char* ssid = "Sao Le";
const char* ssid = "esp";
const char* password = "77777777";
ESP8266WebServer server(80);
long duration;
float distance = 0;
#define ENA   5          // Enable/speed motors Right        GPIO14(D1)
#define ENB   12          // Enable/speed motors Left         GPIO12(D6)
#define IN_1  4          // L298N in1 motors Right           GPIO15(D2)
#define IN_2  0          // L298N in2 motors Right           GPIO13(D3)
#define IN_3  2           // L298N in3 motors Left            GPIO2(D4)
#define IN_4  14           // L298N in4 motors Left            GPIO0(D5)
#define Led 16            //D0
#define Trig 15           //D8
#define Echo 13           //D7
#define LedBack 1          //TX
#define Coi 3             //RX

String command;             //String to store app command state.
unsigned short speedCar = 400;         // 400 - 1023.
int speed_Coeff = 3;
unsigned long previousMillisautoStop = 0;
bool isMovingForwardVoice = false;
bool isMovingForward = false;      // Biến kiểm tra xe đang di chuyển tiến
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
  pinMode(Echo, INPUT);
  pinMode(LedBack, OUTPUT);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(Coi, LOW);
  digitalWrite(LedBack, LOW);
  delay(1000);
   WiFi.softAP(ssid, password);
//khong sử dụng Serial
  // Serial.begin(115200);
 // Starting WEB-server 

server.on ( "/", HTTP_handleRoot );
server.on("/go", goAhead);
server.on("/back", goBack);
server.on("/left", goLeft);
server.on("/right", goRight);
server.on("/stop", stopRobot);
server.on("/turnonled", TurnOnLed);
server.on("/turnoffled", TurnOffLed);
server.on("/turnoncoi", TurnOnCoi);
server.on("/turnoffcoi", TurnOffCoi);
    server.begin();
}

void HTTP_handleRoot() {
  server.send ( 200, "text/html", "ok" );
  command = server.arg("State");

  if (command == "F") goAhead();
  else if (command == "B") goBack();  
  else if (command == "L") goLeft();
  else if (command == "R") goRight();
  else if (command == "I") goAheadRight();
  else if (command == "G") goAheadLeft();
  else if (command == "J") goBackRight();
  else if (command == "H") goBackLeft();
  else if (command == "M") TurnOnLed();
  else if (command == "N") TurnOffLed();
  else if (command == "P") TurnOnCoi();
  else if (command == "K") TurnOffCoi();
  else if (command == "0") 
  {
    server.send ( 200, "text/html", "100" );
    speedCar = 100;
    digitalWrite(Led, HIGH);
    delay(500);
    digitalWrite(Led, LOW);
  }
  else if (command == "1") 
  {
    server.send ( 200, "text/html", "470" );
    speedCar = 470;
    digitalWrite(Led, HIGH);
    delay(500);
    digitalWrite(Led, LOW);
  }
  else if (command == "2")
  {
    server.send ( 200, "text/html", "540" );
    speedCar = 540;
    digitalWrite(Led, HIGH);
    delay(500);
    digitalWrite(Led, LOW);
  }
  else if (command == "3")
  {
    server.send ( 200, "text/html", "610" );
    speedCar = 610;
    digitalWrite(Led, HIGH);
    delay(500);
    digitalWrite(Led, LOW);
  }
  else if (command == "4")
  {
    server.send ( 200, "text/html", "680" );
    speedCar = 680;
    digitalWrite(Led, HIGH);
    delay(500);
    digitalWrite(Led, LOW);
  }
  else if (command == "5")
  {
    server.send ( 200, "text/html", "750" );
    speedCar = 750;
    digitalWrite(Led, HIGH);
    delay(500);
    digitalWrite(Led, LOW);
  }
  else if (command == "6")
  {
    server.send ( 200, "text/html", "820" );
    speedCar = 820;
    digitalWrite(Led, HIGH);
    delay(500);
    digitalWrite(Led, LOW);
  }
  else if (command == "7")
  {
    server.send ( 200, "text/html", "890" );
    speedCar = 890;
    digitalWrite(Led, HIGH);
    delay(500);
    digitalWrite(Led, LOW);
  }
  else if (command == "8")
  {
    server.send ( 200, "text/html", "960" );
    speedCar = 960;
    digitalWrite(Led, HIGH);
    delay(500);
    digitalWrite(Led, LOW);
  }
  else if (command == "9")
  {
    server.send ( 200, "text/html", "1023" );
    speedCar = 1023;
    digitalWrite(Led, HIGH);
    delay(500);
    digitalWrite(Led, LOW);
  } 
  else if (command == "S") stopRobot();
}
void stopRobot(){  
  server.send(200, "text/html", "dừng");
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, LOW);
  analogWrite(ENA, speedCar);

  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, LOW);
  analogWrite(ENB, speedCar);
  isMovingForward = false;      // Biến kiểm tra xe đang di chuyển tiến
  isMovingForwardVoice = false;
  digitalWrite(LedBack, LOW);
 }

void TurnOnLed() {
  server.send(200, "text/html", "bat den");
  digitalWrite(Led, HIGH);
}
void TurnOffLed()
{
  server.send(200, "text/html", "tat den");
  digitalWrite(Led, LOW);
}
void TurnOnCoi() {
  server.send(200, "text/html", "bật còi");
  digitalWrite(Coi, HIGH);
}
void TurnOffCoi() {
  server.send(200, "text/html", "tắt còi");
  digitalWrite(Coi, LOW);
}
// Điều khiển bằng bảng điều khiển

void goAhead(){ 
  server.send(200, "text/html", "tiến");
  isMovingForward = true;
  isMovingForwardVoice = true;
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  analogWrite(ENA, speedCar);

  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);
  analogWrite(ENB, speedCar);
}

void goBack(){ 
  server.send(200, "text/html", "lùi");
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, HIGH);
  analogWrite(ENA, speedCar);

  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, HIGH);
  analogWrite(ENB, speedCar);
  digitalWrite(LedBack, HIGH);
  }

void goRight(){ 
  server.send(200, "text/html", "quay phải");
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, HIGH);
  analogWrite(ENA, speedCar);

  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);
  analogWrite(ENB, speedCar);
  }

void goLeft(){
  server.send(200, "text/html", "quay trái");
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  analogWrite(ENA, speedCar);

  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, HIGH);
  analogWrite(ENB, speedCar);
  }

void goAheadRight(){
      
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  analogWrite(ENA, speedCar/speed_Coeff);

  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);
  analogWrite(ENB, speedCar);
  isMovingForward = true;
   }

void goAheadLeft(){
      
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  analogWrite(ENA, speedCar);

  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);
  analogWrite(ENB, speedCar/speed_Coeff);
  isMovingForward = true;
}

void goBackRight(){ 

  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, HIGH);
  analogWrite(ENA, speedCar/speed_Coeff);

  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, HIGH);
  analogWrite(ENB, speedCar);
  digitalWrite(LedBack, HIGH);
}
void goBackLeft(){ 
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, HIGH);
  analogWrite(ENA, speedCar);
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, HIGH);
  analogWrite(ENB, speedCar/speed_Coeff);
  digitalWrite(LedBack, HIGH);
}

void autoStop() {
  // Đo khoảng cách
  digitalWrite(Trig, LOW);  
  delayMicroseconds(2); 

  digitalWrite(Trig, HIGH);
  delayMicroseconds(10); 

  digitalWrite(Trig, LOW);
  duration = pulseIn(Echo, HIGH);
  distance = (duration / 2) / 29.1;
  // Serial.println(distance);
}
void loop() {
  server.handleClient();
  unsigned long current = millis();
  if (current - previousMillisautoStop >= 500) {
    previousMillisautoStop = millis();  // Cập nhật thời gian đo
    autoStop();           // Gọi hàm đo khoảng cách
  }
  if (distance < 50 && (isMovingForward == true || isMovingForwardVoice == true)) {
      stopRobot();
      digitalWrite(LedBack, HIGH);  // Bật đèn Led
      digitalWrite(Coi, HIGH);
      delay(300);
      digitalWrite(Coi, LOW);
      delay(300);
      digitalWrite(Coi, HIGH);
      delay(300);
      digitalWrite(Coi, LOW);
      delay(300);
      digitalWrite(Coi, HIGH);
      delay(300);
      digitalWrite(Coi, LOW);
    }
}
