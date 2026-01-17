#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WebSocketsClient.h> //https://github.com/Links2004/arduinoWebSockets
// thư viện để hiển thị nhiệt độ độ ẩm lcd
#include "DHTesp.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// thư viện để hiện thị time trên lcd
#include <TimeLib.h>
#include <BlynkSimpleEsp8266.h>
WebSocketsClient webSocket;

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHTesp dht;
unsigned long timeShowOled=millis();
float temperature, humidity;
BlynkTimer timer_update;

const char* ssid = "Sao Le"; //Đổi thành wifi của bạn
const char* password = "77777777"; //Đổi pass luôn
const char* ip_host = "192.168.2.94"; //Đổi luôn IP host của PC nha
const uint16_t port = 81; //Port thích đổi thì phải đổi ở server nữa
const int LED = 16;

const int led3 = 0;
const int led4 = 2;



void setup() {
  pinMode(LED, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
  Serial.begin(9600);
  Serial.println("ESP8266 Websocket Client");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  webSocket.begin(ip_host, port);
  webSocket.onEvent(webSocketEvent);
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  display.display();
  timer_update.setInterval(1000L, updateStateD);
  delay(2000); // Pause for 2 seconds
  dht.setup(16, DHTesp::DHT11);
}
void loop() {
  webSocket.loop();
  timer_update.run();
  // Điều chỉnh hiển thị lcd, chế độ 1: nhiệt độ độ ẩm, chế độ 2: ngày giờ
  if(millis()-timeShowOled>dht.getMinimumSamplingPeriod()){
          float t = dht.getTemperature();
          float h = dht.getHumidity();
          if(dht.getStatusString()=="OK"){
            temperature=t;
            humidity=h;
            String message = " Temperature: " + String(temperature) + " " + "Humidity: " + String(humidity);
            showOled(temperature, humidity);
            webSocket.sendTXT(message);
            Serial.println(message);
          }
          timeShowOled=millis();
        }

}

void showOled(float t, float h){
  display.clearDisplay();
  display.setTextSize(2);                     // Normal 1:2 pixel scale
  display.setTextColor(SSD1306_WHITE);        // Draw white text
  display.setCursor(0,0);                     // Start at top-left corner
  display.print("T: ");
  display.print(t,1);
  display.print((char)247);
  display.println("C");
  display.print("H: ");
  display.print(h,0);
  display.println("%");
  display.display();
}
void webSocketEvent(WStype_t type, uint8_t * payload, size_t length) {
  String payloadString = (const char *)payload;
  Serial.print("payloadString= ");
  Serial.println(payloadString);
  if(payloadString == "onD3"){
    digitalWrite(led3, HIGH);
    Serial.println("ond3");
  }else if(payloadString == "offD3"){
    digitalWrite(led3, LOW);
    Serial.println("offd3");
  }
  if(payloadString == "onD4"){
    digitalWrite(led4, HIGH);
  }else if(payloadString == "offD4"){
    digitalWrite(led4, LOW);
  }
}

ICACHE_RAM_ATTR void updateStateD(){
  String d3 = "";
  String d4 = "";
  if(digitalRead(led3) == LOW){
    d3 = "OFF";
  }else{
    d3 = "ON";
  }
  if(digitalRead(led4) == LOW){
    d4 = "OFF";
  }else{
    d4 = "ON"; 
  }
  String JSONtxt = "{\"D3\":\""+d3+"\",\"D4\":\""+d4+"\"}";
  // String JSONdata = "{\"Temp\":\""+temperature+"\",\"Humi\":\""+humidity+"\"}";
  webSocket.sendTXT(JSONtxt);
  // webSocket.broadcastTXT(JSONdata);
  Serial.println(JSONtxt);
}