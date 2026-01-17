#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WebSocketsClient.h> //https://github.com/Links2004/arduinoWebSockets
// thư viện để hiển thị nhiệt độ độ ẩm lcd
#include "DHTesp.h"
#include <Wire.h>
#include <BH1750.h>
// thư viện để hiện thị time trên lcd
#include <Adafruit_NeoPixel.h>

#include <TimeLib.h>
#include <BlynkSimpleEsp8266.h>
WebSocketsClient webSocket;

#define LED        D4       // GPIO4
#define NUM_LEDS   8          // Số lượng LED trong dải

DHTesp dht;
unsigned long timeUpdate=millis(), timeAuto = millis(), present;
float temperature, humidity, lux;
BH1750 lightMeter;
const char* ssid = "Sao"; //Đổi thành wifi của bạn
const char* password = "77777777"; //Đổi pass luôn
const char* ip_host = "172.20.10.2"; //Đổi luôn IP host của PC nha
const uint16_t port = 81; //Port thích đổi thì phải đổi ở server nữa
bool StateAutoMode = false, Statelux1 = true, Statelux2 = true, Statetemp1 = true, Statetemp2 = true;
const int ReLay3 = 0;
Adafruit_NeoPixel strip(NUM_LEDS, LED, NEO_GRB + NEO_KHZ800);
void setup() {
  strip.begin();
  strip.show();              // Tắt tất cả LED lúc bắt đầu
  strip.setBrightness(150);   // Đặt độ sáng
  pinMode(ReLay3, OUTPUT);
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
  present = millis();
  if((StateAutoMode) && (present - timeAuto > 1000))
  {
    Automatic_mode();
    timeAuto = millis();
  }

  // Điều chỉnh hiển thị lcd, chế độ 1: nhiệt độ độ ẩm, chế độ 2: ngày giờ
  if(present - timeUpdate > 1000)
  {
    String Data;
    temperature = dht.getTemperature();
    humidity = dht.getHumidity();
    lux = lightMeter.readLightLevel();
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
    Statetemp2 = true;
  }else if(payloadString == "offD3"){
    digitalWrite(ReLay3, LOW);
    Statetemp1 = true;
  } else if(payloadString == "onD4"){
    for (int i = 0; i < NUM_LEDS; i++) {
    strip.setPixelColor(i, strip.Color(255, 150, 0)); // Vàng nhạt
  }
  
  strip.show();
  Statelux2 = true;
  } else if(payloadString == "offD4"){
    for (int i = 0; i < NUM_LEDS; i++) {
    strip.setPixelColor(i, strip.Color(0, 0, 0)); // TẮT
  }
  strip.show();
    Statelux1 = true;
  } else if(payloadString == "onAuto")
  {
    StateAutoMode = true;
  } else if(payloadString == "offAuto")
    StateAutoMode = false;
}
void Automatic_mode()
{
  String State;
  if(temperature < 20 || temperature > 28 || humidity < 50 ||  humidity > 75)
  {
    if(Statetemp1)
    {
      Statetemp1 = false;
      State = "toggleSwitch1: On";
      webSocket.sendTXT(State);
    }
  } else
  {
    if(Statetemp2)
    {
      Statetemp2 = false;
      State = "toggleSwitch1: Off";
      webSocket.sendTXT(State);
    }
  }
  if(lux < 20)
  {
    // biến Statelux1 có chức năng gửi dữ liệu chỉ 1 lần
    if(Statelux1)
    {
      Statelux1 = false;
      State = "toggleSwitch2: On";
      webSocket.sendTXT(State);
    }
  } else
  {
    if(Statelux2)
    {
      Statelux2 = false;
      State = "toggleSwitch2: Off";
      webSocket.sendTXT(State);
    }
  }
}