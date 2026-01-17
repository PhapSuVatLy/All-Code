#include <NTPClient.h>
#include <WiFiUdp.h>
#include <ESP8266WiFi.h>
#include "setupPage2.h"


#include <ESP8266WebServer.h>
#include <BlynkSimpleEsp8266.h>
#include <ESP8266mDNS.h>  //Thư viện mDNS
#include <WebSocketsServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

WebSocketsServer webSocket = WebSocketsServer(81);
ESP8266WebServer webServer(80);
const char *ssid     = "Sao Le";       // Thay bằng SSID Wi-Fi của bạn
const char *password = "77777777";   // Thay bằng mật khẩu Wi-Fi của bạn
BlynkTimer timer_update;
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "time.google.com", 7 * 3600, 60000); // Múi giờ GMT+7, cập nhật mỗi 60 giây

const int ledPin = 2; // Chân nối LED, thường là chân D4 trên ESP8266

// Mảng thời gian muốn tắt LED, định dạng {giờ, phút}
int offTimes[][2] = {
  {10, 6},  // Tắt lúc 10:02
  {22, 0},  // Tắt lúc 22:00
  {23, 30}, // Tắt lúc 23:30
  {6, 15}   // Tắt lúc 06:15
};

int numOffTimes = sizeof(offTimes) / sizeof(offTimes[0]); // Số lượng thời điểm tắt LED

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT); // Thiết lập chân LED là OUTPUT
  digitalWrite(ledPin, HIGH); // Bật đèn LED

  // Kết nối Wi-Fi
  WiFi.disconnect();
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while(WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(1000);
  }
  Serial.println("Đã kết nối WiFi");
  Serial.println(WiFi.localIP());
  if (!MDNS.begin("E-SMART HOME")) {
    Serial.println("Error setting up MDNS responder!");
    while (1) {
      delay(1000);
    }
  }
   Serial.println("mDNS responder started");
  MDNS.addService("http","tcp",80);
  //=================Khởi tạo Web Server=================//    
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  // Bắt đầu NTP client
  timeClient.begin();
  timer_update.setInterval(1000L, updateStateD);
}

void loop() {
  MDNS.update();  //mDNS
  webSocket.loop();
  timer_update.run();

}

void webSocketEvent(uint8_t num, WStype_t type,
                    uint8_t * payload,
                    size_t length)
{
  String payloadString = (const char *)payload;
  Serial.print("payloadString= ");
  Serial.println(payloadString);
}
ICACHE_RAM_ATTR void updateStateD(){

}