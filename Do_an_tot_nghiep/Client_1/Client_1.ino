#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WebSocketsClient.h> //https://github.com/Links2004/arduinoWebSockets
// thư viện để hiển thị nhiệt độ độ ẩm lcd
#include "DHTesp.h"
#include <Wire.h>
#include <BH1750.h>
// thư viện để hiện thị time trên lcd
#include <TimeLib.h>
#include <BlynkSimpleEsp8266.h>
WebSocketsClient webSocket;


DHTesp dht;
unsigned long timeUpdate=millis();
float temperature, humidity;
BlynkTimer timer_update;
BH1750 lightMeter;
const char* ssid = "Sao"; //Đổi thành wifi của bạn
const char* password = "77777777"; //Đổi pass luôn
const char* ip_host = "172.20.10.2"; //Đổi luôn IP host của PC nha
const uint16_t port = 81; //Port thích đổi thì phải đổi ở server nữa

const int ReLay3 = 0;
const int ReLay4 = 2;
String Data;
void setup() {
  pinMode(ReLay3, OUTPUT);
  pinMode(ReLay4, OUTPUT);
  Serial.begin(9600);
  Serial.println("ESP8266 Websocket Client");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.localIP());
  webSocket.begin(ip_host, port);
  webSocket.onEvent(webSocketEvent);
  Wire.begin();
  lightMeter.begin();
  Serial.println(F("BH1750 Test begin"));
  dht.setup(16, DHTesp::DHT11);
}
void loop() {
  webSocket.loop();
  timer_update.run();
  // Điều chỉnh hiển thị lcd, chế độ 1: nhiệt độ độ ẩm, chế độ 2: ngày giờ
  if(millis()-timeUpdate > 1000)
  {
    temperature = dht.getTemperature();
    humidity = dht.getHumidity();
    float lux = lightMeter.readLightLevel();
    Serial.print("Light: ");
    Serial.print(lux);
    Serial.println(" lx");
    Data = "Temperature: " + String(temperature) + " " + "Humidity: " + String(humidity) + " " + "Lux: " + String(lux);
    webSocket.sendTXT(Data);
    Serial.println(Data);
    timeUpdate=millis();
  }
}

void webSocketEvent(WStype_t type, uint8_t * payload, size_t length) {
  String payloadString = (const char *)payload;
  Serial.print("payloadString= ");
  Serial.println(payloadString);
  if(payloadString == "onD3"){
    digitalWrite(ReLay3, HIGH);
    Serial.println("ond3");
  }else if(payloadString == "offD3"){
    digitalWrite(ReLay3, LOW);
    Serial.println("offd3");
  }
  if(payloadString == "onD4"){
    digitalWrite(ReLay4, HIGH);
  }else if(payloadString == "offD4"){
    digitalWrite(ReLay4, LOW);
  }
}
