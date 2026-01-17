#include <ESP8266WiFi.h>
#include <WiFiClient.h> 
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>

// const char* ssid = "Sao Le";
const char* ssid = "esp";
const char* password = "77777777";
ESP8266WebServer server(80);
String webPage = "OK";
long duration;
unsigned long startTime;
unsigned long echoStart;
bool measuring = false;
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
const int LedBack = 1;    // Chân điều khiển đèn 1 (TX - GPIO1)
const int Coi = 3;    // Chân điều khiển đèn 2 (RX - GPIO3)
String command;             //String to store app command state.
int speedCar = 800;         // 400 - 1023.
int speed_Coeff = 3;
bool ledState = false;
const long interval = 1000; 
unsigned long previousMillisForward = 0;  // Lưu thời điểm bắt đầu di chuyển tiến
unsigned long previousMillisBackward = 0; // Lưu thời điểm bắt đầu di chuyển lùi
unsigned long previousMillisRight = 0;
unsigned long previousMillisLeft = 0;
unsigned long previousMillisAround = 0;
unsigned long previousMillisautoStop = 0;
bool isMovingForward = false;      // Biến kiểm tra xe đang di chuyển tiến
bool isMovingBackward = false;
bool isMovingRight = false;    
bool isMovingAround = false; 
bool isMovingLeft = false;          // Biến kiểm tra xe đang di chuyển lùi
bool wasMovingForward = false;     // Biến để ghi nhớ nếu xe đang tiến trước khi lùi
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
  Serial.begin(115200);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);
  IPAddress myIP = WiFi.softAPIP();

  // Chờ đợi kết nối
  // WiFi.begin(ssid, password);
  // Serial.println("");
  // while (WiFi.status() != WL_CONNECTED) {
  //   delay(500);
  //   Serial.print(".");
  // }
  // Serial.println("");
  // Serial.print("Connected to ");
  // Serial.println(ssid); 
  // Serial.print("IP address: ");
  // Serial.println(WiFi.localIP());


 // Starting WEB-server 
     server.on ( "/", HTTP_handleRoot );
     server.onNotFound ( HTTP_handleRoot );
    //  server.begin(); 

server.on("/go", Go);
server.on("/back", Back);
server.on("/around", Around);
server.on("/left", Left);
server.on("/right", Right);
server.on("/turnonoffled", TurnOnOffLed);
server.on("/turnoncoi", TurnOnCoi);
server.on("/turnoffcoi", TurnOffCoi);
    server.begin();
}

void HTTP_handleRoot() {
  server.send ( 200, "text/html", "" );
  delay(1);
command = server.arg("State");
  if (command == "F") {
    goAhead();
  } else if (command == "B") goBack();
  else if (command == "L") goLeft();
  else if (command == "R") goRight();
  else if (command == "I") goAheadRight();
  else if (command == "G") goAheadLeft();
  else if (command == "J") goBackRight();
  else if (command == "H") goBackLeft();
  else if (command == "0") speedCar = 400;
  else if (command == "1") speedCar = 470;
  else if (command == "2") speedCar = 540;
  else if (command == "3") speedCar = 610;
  else if (command == "4") speedCar = 680;
  else if (command == "5") speedCar = 750;
  else if (command == "6") speedCar = 820;
  else if (command == "7") speedCar = 890;
  else if (command == "8") speedCar = 960;
  else if (command == "9") speedCar = 1023;
  else if (command == "S") stopRobot();
}
void stopRobot(){  

  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, LOW);
  analogWrite(ENA, speedCar);

  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, LOW);
  analogWrite(ENB, speedCar);
  isMovingForward = false;      // Biến kiểm tra xe đang di chuyển tiến
  isMovingBackward = false;
  isMovingRight = false;    
  isMovingAround = false; 
  isMovingLeft = false;          // Biến kiểm tra xe đang di chuyển lùi      
  digitalWrite(LedBack, LOW);
 }
// điều khiển bằng giọng nói
void Go() { 
  isMovingForward = true;            // Đặt cờ xe đang tiến
  server.send(200, "text/html", webPage);
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  // digitalWrite(ENA, HIGH);
  analogWrite(ENA, speedCar);
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, HIGH);
  // digitalWrite(ENB, HIGH);
  analogWrite(ENB, speedCar);        // Đặt cờ xe đang tiến
  previousMillisForward = millis();         // Lưu lại thời điểm bắt đầu
  
}
void Around() {
  server.send(200, "text/html", webPage);
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, HIGH);
  // digitalWrite(ENA, HIGH);
  analogWrite(ENA, speedCar);
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, HIGH);
  // digitalWrite(ENB, HIGH);
  analogWrite(ENB, speedCar);
  isMovingAround = true;            // Đặt cờ xe đang tiến
  previousMillisAround = millis();         // Lưu lại thời điểm bắt đầu
}
void Back() { 

  server.send(200, "text/html", webPage);
  if (isMovingForward) {
    wasMovingForward = true;
  }

  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, HIGH);
  analogWrite(ENA, speedCar);

  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);
  analogWrite(ENB, speedCar);   

  isMovingBackward = true;
  previousMillisBackward = millis();  // Lưu lại thời điểm bắt đầu
  isMovingForward = false;  // Tạm thời ngắt lệnh tiến
  digitalWrite(LedBack, HIGH);
}

void Left(){

  server.send(200, "text/html", webPage);

  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, HIGH);
  analogWrite(ENA, speedCar);

  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, HIGH);
  analogWrite(ENB, speedCar);
  // delay(100);
  // stopRobot();
  isMovingLeft = true;            // Đặt cờ xe đang tiến
  previousMillisLeft = millis();         // Lưu lại thời điểm bắt đầu
  isMovingForward = false;  // Tạm thời ngắt lệnh tiến    
  }

void Right(){ 
  server.send(200, "text/html", webPage);
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  analogWrite(ENA, speedCar);

  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);
  analogWrite(ENB, speedCar);    
  // delay(100);
  // stopRobot();
  isMovingRight = true;            // Đặt cờ xe đang tiến
  previousMillisRight = millis();         // Lưu lại thời điểm bắt đầu   
  isMovingForward = false;  // Tạm thời ngắt lệnh tiến 
}

void TurnOnOffLed() {
  server.send(200, "text/html", webPage);
  ledState = !ledState;
  digitalWrite(Led, ledState ? HIGH : LOW);
}
void TurnOnCoi() {
  server.send(200, "text/html", webPage);
  digitalWrite(Coi, HIGH);
}
void TurnOffCoi() {
  server.send(200, "text/html", webPage);
  digitalWrite(Coi, LOW);
}
// Điều khiển bằng bảng điều khiển

void goAhead(){ 
  isMovingForward = true;
      digitalWrite(IN_1, HIGH);
      digitalWrite(IN_2, LOW);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, HIGH);
      analogWrite(ENB, speedCar);
}

void goBack(){ 

      digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, HIGH);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, HIGH);
      digitalWrite(IN_4, LOW);
      analogWrite(ENB, speedCar);
      digitalWrite(LedBack, HIGH);
  }

void goRight(){ 

      digitalWrite(IN_1, HIGH);
      digitalWrite(IN_2, LOW);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, HIGH);
      digitalWrite(IN_4, LOW);
      analogWrite(ENB, speedCar);
  }

void goLeft(){

      digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, HIGH);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, HIGH);
      analogWrite(ENB, speedCar);
  }

void goAheadRight(){
      
      digitalWrite(IN_1, HIGH);
      digitalWrite(IN_2, LOW);
      analogWrite(ENA, speedCar);
 
      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, HIGH);
      analogWrite(ENB, speedCar/speed_Coeff);
      isMovingForward = true;
   }

void goAheadLeft(){
      
      digitalWrite(IN_1, HIGH);
      digitalWrite(IN_2, LOW);
      analogWrite(ENA, speedCar/speed_Coeff);

      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, HIGH);
      analogWrite(ENB, speedCar);
      isMovingForward = true;
  }

void goBackRight(){ 

      digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, HIGH);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, HIGH);
      digitalWrite(IN_4, LOW);
      analogWrite(ENB, speedCar/speed_Coeff);
      digitalWrite(LedBack, HIGH);
  }
void goBackLeft(){ 
      digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, HIGH);
      analogWrite(ENA, speedCar/speed_Coeff);
      digitalWrite(IN_3, HIGH);
      digitalWrite(IN_4, LOW);
      analogWrite(ENB, speedCar);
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
Serial.println(distance);
    // In giá trị khoảng cách lên Serial Monitor
  Serial.println(isMovingForward);
    // Kiểm tra nếu khoảng cách nhỏ hơn 50 và xe đang di chuyển
}
void loop() {
  server.handleClient();
  // digitalWrite(Trig, LOW);  
  // delayMicroseconds(2); 
  
  // digitalWrite(Trig, HIGH);
  // delayMicroseconds(10); 
  
  // digitalWrite(Trig, LOW);
  // duration = pulseIn(Echo, HIGH);
  // distance = (duration/2) / 29.1;
  // Serial.println(distance);
  // code ngang đoạn ghi dữ liệu khoảng cách tiếp theo định thay đổi hàm delay thành millis() và code dừng xe ở những đoạn cần thiết xem xét đấu nối thiết bị
  // if (distance < 50 && isMovingForward == true) {
  //   stopRobot();
  //   digitalWrite(Led, HIGH);
  // }
  unsigned long currentAutoStop = millis();
  if (currentAutoStop - previousMillisautoStop >= 1000) {
    previousMillisautoStop = millis();  // Cập nhật thời gian đo
    autoStop();           // Gọi hàm đo khoảng cách
  }
  if (distance < 50 && isMovingForward == true) {
      stopRobot();
      Serial.println("dung lai");
      digitalWrite(LedBack, HIGH);  // Bật đèn Led
    }
  // unsigned long currentMillisForward = millis();  // Lấy thời gian hiện tại
  // unsigned long currentMillisBackward = millis(); 
  // unsigned long currentMillisRight = millis(); 
  // unsigned long currentMillisLeft = millis(); 
  // unsigned long currentMillisAround = millis(); 
  // // Nếu xe đang tiến và 1 giây đã trôi qua
  // if (isMovingForward && (currentMillisForward - previousMillisForward >= 1000)) {
  //   stopRobot();  // Dừng xe sau khi di chuyển tiến 1 giây
  // }

  // // Nếu xe đang lùi và 1 giây đã trôi qua
  // if (isMovingBackward && (currentMillisBackward - previousMillisBackward >= 500)) {
  //   stopRobot();  // Dừng xe sau khi di chuyển lùi 1 giây

  //   // Nếu xe đã từng tiến trước khi lùi, khôi phục lệnh tiến
  //   if (wasMovingForward) {
  //     Go();  // Khôi phục lệnh tiến
  //     wasMovingForward = false;  // Đặt lại biến ghi nhớ
  //   }
  // }
  // if (isMovingLeft && (currentMillisLeft - previousMillisLeft >= 100)) {
  //   stopRobot();
  //   if (wasMovingForward) {
  //     Go();
  //     wasMovingForward = false;
  //   }
  // }
  // if (isMovingRight && (currentMillisRight - previousMillisRight >= 100)) {
  // stopRobot();
  // if (wasMovingForward) {
  //   Go();
  //   wasMovingForward = false;
  //   }
  // }
  // if (isMovingAround && (currentMillisAround - previousMillisAround >= 1000)) {
  // stopRobot();
  // if (wasMovingForward) {
  //   Go();
  //   wasMovingForward = false;
  //   }
  // }
}
