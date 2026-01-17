#define TRIGGER D5
#define ECHO    D6
#define ONE_WIRE_BUS D2  

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WebSocketsClient.h> //https://github.com/Links2004/arduinoWebSockets
#include <OneWire.h>
#include <DallasTemperature.h>
// thư viện để hiển thị nhiệt độ độ ẩm lcd

#include <Wire.h>
OneWire oneWire(ONE_WIRE_BUS); // sử dụng chân D2 để giao tiếp onewire

DallasTemperature nhietdo(&oneWire); //liên kết hai thư viện và đọc giá trị cảm biến 
// thư viện để hiện thị time trên lcd
#include <TimeLib.h>
#include <BlynkSimpleEsp8266.h>
WebSocketsClient webSocket;
unsigned long timeUpdate;
unsigned int t;
const char* ssid = "Sao"; //Đổi thành wifi của bạn
const char* password = "77777777"; //Đổi pass luôn
const char* ip_host = "172.20.10.2"; //Đổi luôn IP host của PC nha
const uint16_t port = 81; //Port thích đổi thì phải đổi ở server nữa
const int Relay3 = 0;
const int Relay4 = 2;
const int HighBox = 50;
int PerCentFlow;
int temperatureGround;
void setup() {
  pinMode(TRIGGER, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(Relay3, OUTPUT);
  pinMode(Relay4, OUTPUT);

  Serial.begin(9600);
  Serial.println("ESP8266 Websocket Client");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.localIP());
  nhietdo.begin();
  webSocket.begin(ip_host, port);
  webSocket.onEvent(webSocketEvent);
}
void loop() {
  webSocket.loop();

  
  // Điều chỉnh hiển thị lcd, chế độ 1: nhiệt độ độ ẩm, chế độ 2: ngày giờ

  if(millis()-timeUpdate > 1000)
  {
    long duration, distance;
    String Data;
      digitalWrite(TRIGGER, LOW);  
      delayMicroseconds(2); 
      
      digitalWrite(TRIGGER, HIGH);
      delayMicroseconds(10); 
      
      digitalWrite(TRIGGER, LOW);
      duration = pulseIn(ECHO, HIGH);
      distance = (duration/2) / 29.1;

      Serial.println(distance);
      if(distance<HighBox)
        PerCentFlow = (HighBox - distance)*100/HighBox;

      //Do nhiet do
    nhietdo.requestTemperatures(); 
    Serial.print("Nhiet do:");
   // in giá trị cảm biến ra màn hình
   temperatureGround = nhietdo.getTempCByIndex(0);
    Serial.println(temperatureGround);
    //Gửi dữ liệu lên Server
    Data = " PercentFlow: " + String(PerCentFlow) + " " + "TemperatureGround: " + String(temperatureGround);
    Serial.println(Data);
    webSocket.sendTXT(Data);
    timeUpdate = millis();
  }
}

void webSocketEvent(WStype_t type, uint8_t * payload, size_t length) {
  String payloadString = (const char *)payload;
  Serial.print("payloadString= ");
  Serial.println(payloadString);
  if(payloadString == "onD3"){
    digitalWrite(Relay3, HIGH);
    Serial.println("ond3");
  }else if(payloadString == "offD3"){
    digitalWrite(Relay3, LOW);
    Serial.println("offd3");
  }
  if(payloadString == "onD4"){
    digitalWrite(Relay4, HIGH);
    Serial.println("ond4");
  }else if(payloadString == "offD4"){
    digitalWrite(Relay4, LOW);
    Serial.println("offd4");
  }
}
