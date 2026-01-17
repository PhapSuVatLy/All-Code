#include <WiFi.h>
#include <WebServer.h>
#include <BlynkSimpleEsp32.h>
#include <ESPmDNS.h>
#include <WebSocketsServer.h>
#include "DHTesp.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "page1.h"


WebSocketsServer webSocket = WebSocketsServer(81);
WebServer webServer(80);
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHTesp dht;
unsigned long timeShowOled=millis();
float temperature, humidity,temperatureGround, Lux, PercentFlow;
String d3_client1 = "", d3_client2 = "", d4_client1 = "", d4_client2 = "";
String Client1, Client2;

BlynkTimer timer_update;
char* ssid = "Sao";
char* pass = "77777777";
//============Biến chứa mã HTLM Website==========================================//

//========================================================//
void setup() {


  //===============Thiết lập kết nối WiFi=================//
//   WiFi.begin(ssid,pass);
  Serial.begin(9600);

  WiFi.disconnect();
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pass);
  Serial.print("Connecting to WiFi..");
  while(WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(1000);
  }
  Serial.println(WiFi.localIP());
  //======Khởi tạo mDNS cấp phát Tên miền E-SMART HOME====//
  if (!MDNS.begin("E-SMART HOME")) {
    Serial.println("Error setting up MDNS responder!");
    while (1) {
      delay(1000);
    }
  }
  Serial.println("mDNS responder started");
  MDNS.addService("http","tcp",80);
  //=================Khởi tạo Web Server=================//    
  webServerStart();
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  timer_update.setInterval(1000L, updateStateD);
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
}
void loop() {
  webServer.handleClient();
  webSocket.loop();
  timer_update.run();
  // Lệnh cập nhập nhiệt độ và độ ẩm
  
}
//===================Chương trình con====================//
void webServerStart(){
  webServer.on("/",mainpage);
  webServer.begin();
}
void mainpage(){
  String s = FPSTR(MainPage);
  webServer.send(200,"text/html",s);
}
void webSocketEvent(uint8_t num, WStype_t type,
                    uint8_t * payload,
                    size_t length)
{
  switch (type) {
    case WStype_CONNECTED: {
    IPAddress ip = webSocket.remoteIP(num);
    if (ip == IPAddress(172, 20, 10, 4)) {
      Client1 = "On";
    } else if (ip == IPAddress(172, 20, 10, 5)) {
      Client2 = "On";
    }
      break;
    }
    case WStype_DISCONNECTED:
  {
    IPAddress ip = webSocket.remoteIP(num);
    if (ip == IPAddress(172, 20, 10, 4))
    {
      Client1 = "Off";
    } else if (ip == IPAddress(172, 20, 10, 5)) 
    {
      Client2 = "Off";
    }
      break;
  }
    case WStype_TEXT:
{
  String payloadString = (const char *)payload;
  Serial.print("payloadString= ");
  Serial.println(payloadString);

  int index1 = payloadString.indexOf("Temperature: ");
  int index2 = payloadString.indexOf("Humidity: ");
  int index3 = payloadString.indexOf("TemperatureGround: ");
  int index4 = payloadString.indexOf("Lux: ");
  int index5 = payloadString.indexOf("PercentFlow: ");
 // Điều khiển Switch
 if(payloadString.indexOf("toggleSwitch1") != -1) {
  if(payloadString.indexOf("On") != -1) {
    webSocket.sendTXT(0, "onD3");
    Serial.println("hello");
    d3_client1 = "ON";
  } else {
    webSocket.sendTXT(0, "offD3");
    Serial.println("hello2");
    d3_client1 = "OFF";
  }
 } else if (payloadString.indexOf("toggleSwitch2") != -1) {
  if(payloadString.indexOf("On") != -1) {
    webSocket.sendTXT(0, "onD4");
    d4_client1 = "ON";
  } else {
    webSocket.sendTXT(0, "offD4");
    d4_client1 = "OFF";
  }
 } else if(payloadString.indexOf("toggleSwitch3") != -1) {
  if(payloadString.indexOf("On") != -1) {
    webSocket.sendTXT(1, "onD3");
    d3_client2 = "ON";
  } else {
    webSocket.sendTXT(1, "offD3");
    d3_client2 = "OFF";
  }
 } else if(payloadString.indexOf("toggleSwitch4") != -1) {
  if(payloadString.indexOf("On") != -1) {
    webSocket.sendTXT(1, "onD4");
    d4_client2 = "ON";
  } else {
    webSocket.sendTXT(1, "offD4");
    d4_client2 = "OFF";
  }
 }
  // nếu index1 khác -1 (giá trị nếu khong tìm thấy) và True thì thực hiện
  if(index1 != -1){
    // Lấy giá trị nhiệt độ từ 4 số
    String temp = payloadString.substring(index1+13,index1+17);
    Serial.println(temp);
    temperature = temp.toFloat();
  }
  if(index2 != -1){
    // Lấy giá trị độ ẩm từ 4 số
    String humi = payloadString.substring(index2+10, index2+14);
    Serial.println(humi);
    humidity = humi.toFloat();
  }
  if(index3 != -1){
    // Lấy giá trị nhiệt độ từ 4 số
    String tempG = payloadString.substring(index3+19,index3+23);
    Serial.println(tempG);
    temperatureGround = tempG.toFloat();
  }
  if(index4 != -1){
    // Lấy giá trị độ ẩm từ 4 số
    String lux = payloadString.substring(index4+5, index4+8);
    Serial.println(lux);
    Lux = lux.toFloat();
  }
    if(index5 != -1){
    // Lấy giá trị nhiệt độ từ 4 số
    String perf = payloadString.substring(index5+13,index5+15);
    Serial.println(perf);
    PercentFlow = perf.toFloat();
  }
}
  }
}

ICACHE_RAM_ATTR void updateStateD(){
  String temp = String(temperature);
  String humi = String(humidity);
  String tempG = String(temperatureGround);
  String lux = String(Lux);
  String perf = String(PercentFlow);
  String JSONtxt = "{\"Temp\":\""+temp+"\",\"Humi\":\""+humi+"\",\"TempG\":\""+tempG+"\",\"Lux\":\""+lux+"\",\"Perf\":\""+perf+"\", \"ClienT1\":\""+Client1+"\", \"ClienT2\":\""+Client2+"\"}";
  webSocket.broadcastTXT(JSONtxt);
  Serial.println(JSONtxt);
}
