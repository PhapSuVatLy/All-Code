#include <WiFi.h>
#include <WebServer.h>
#include <BlynkSimpleEsp32.h>
#include <ESPmDNS.h>
#include <WebSocketsServer.h>
#include "DHTesp.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "webrealtimechart.h"
#include <ArduinoJson.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

WebSocketsServer webSocket = WebSocketsServer(81);
WebServer webServer(80);
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
unsigned long timeShowOled=millis();
float temperature, humidity;

int const led3 = 0;
int const led4 = 2;
int bt4State, bt3State;
int x3 = 1;
int x4 = 1;
String d3_client1 = "", d3_client2 = "", d4_client1 = "", d4_client2 = "";
String strnum0 = "";
String strnum1 = "";

BlynkTimer timer_update;
char* ssid = "Sao Le";
char* pass = "77777777";
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "time.google.com", 7 * 3600, 60000);

struct Time {
  String id;
  int hour;
  int minute;
  int client_control;
  String control;
};
Time times[10];
bool scheduleProcessed[10] = {false, false, false, false, false, false, false, false,false, false}; 
//========================================================//
void setup() {
  //===============Thiết lập chân IO======================//
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
  digitalWrite(led4, LOW);
  digitalWrite(led3, LOW);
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
  display.display();
  timeClient.begin();
}
void loop() {
  webServer.handleClient();
  webSocket.loop();
  timer_update.run();
  updateTime();

  // Kiểm tra nếu thời gian hiện tại bằng với thời gian tắt LED
  check_time_control();
 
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
  String payloadString = (const char *)payload;
  Serial.print("payloadString= ");
  Serial.println(payloadString);
 // Xử lí thời gian
  if(payloadString.indexOf("hour") != -1) {
  const char* json = payloadString.c_str();
     // Tạo một bộ nhớ động cho Document
  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, payload);

    // Kiểm tra lỗi phân tích
  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.f_str());
    return;
  }
  // Truy xuất mảng JSON
  JsonArray arr = doc.as<JsonArray>();

  // Đếm số lượng phần tử trong mảng JSON
  size_t count = arr.size();

  // Trích xuất giá trị từ JSON và gán vào mảng struct
  for(int i = 0; i < count; i++) {
    times[i].id = doc[i]["id"].as<String>();
    times[i].hour = doc[i]["hour"].as<int>();
    times[i].minute = doc[i]["minute"].as<int>();
    times[i].client_control = doc[i]["client"].as<int>();
    times[i].control = doc[i]["control"].as<String>();
  }
  // In ra giá trị từ mảng struct
  for(int j = 0; j < count; j++) {
    Serial.print("Id: ");
    Serial.println(times[j].id);
    Serial.print("Hour: ");
    Serial.println(times[j].hour);
    Serial.print("Minute: ");
    Serial.println(times[j].minute);
    Serial.print("Clinet: ");
    Serial.println(times[j].client_control);
    Serial.print("Control: ");
    Serial.println(times[j].control);
  }
}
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



  if(num == 0) {
    strnum0 = String(num);
  }
  if(num == 1) {
    strnum1 = String(num);
  }
  int index1 = payloadString.indexOf("Temperature");
  int index2 = payloadString.indexOf("Humidity");
  // nếu index1 khác -1 (giá trị nếu khong tìm thấy) và True thì thực hiện
  if(index1 != -1){
    // Lấy giá trị nhiệt độ từ 4 số
    String temp = payloadString.substring(index1+13,index1+17);
    temperature = temp.toFloat();
  }
  if(index2 != -1){
    // Lấy giá trị độ ẩm từ 4 số
    String humi = payloadString.substring(index2+10);
    humidity = humi.toFloat();
  }
}

ICACHE_RAM_ATTR void updateStateD(){
  String temp = String(temperature);
  String humi = String(humidity);
  String JSONtxt = "{\"D3_Client1\":\""+d3_client1+"\", \"D4_Client1\":\""+d4_client1+"\", \"D3_Client2\":\""+d3_client2+"\", \"D4_Client2\":\""+d4_client2+"\", \"Temp\":\""+temp+"\",\"Humi\":\""+humi+"\", \"num0\":\""+strnum0+"\", \"num1\":\""+strnum1+"\"}";
  webSocket.broadcastTXT(JSONtxt);
  Serial.println(JSONtxt);
}
void updateTime() {
  timeClient.update(); // Cập nhật thời gian từ NTP

  int currentHour = timeClient.getHours();
  int currentMinute = timeClient.getMinutes();

  // In thời gian hiện tại ra Serial Monitor
  Serial.print("Current time: ");
  Serial.print(currentHour);
  Serial.print(":");
  Serial.println(currentMinute);
}
void check_time_control() {
  // Lấy giờ và phút hiện tại
  size_t arraySize = sizeof(times) / sizeof(times[0]);
  int currentHour = timeClient.getHours();
  int currentMinute = timeClient.getMinutes();

  // Duyệt qua các lịch trình và kiểm tra thời gian hiện tại
  for (int i = 0; i < arraySize; i++) {
    if (currentHour == times[i].hour && currentMinute == times[i].minute && !scheduleProcessed[i]) {
      if (times[i].control.equals("d3 on")) {
        webSocket.sendTXT(times[i].client_control, "onD3");
      } else if (times[i].control.equals("d3 off")) {
        webSocket.sendTXT(times[i].client_control, "offD3");
      } else if (times[i].control.equals("d4 on")) {
        webSocket.sendTXT(times[i].client_control, "onD4");
      } else if (times[i].control.equals("d4 off")) {
        webSocket.sendTXT(times[i].client_control, "offD4");
      }
      
      scheduleProcessed[i] = true; // Đánh dấu lịch trình đã được xử lý
    }

    // Đặt lại cờ nếu phút đã thay đổi
    if (currentMinute != times[i].minute) {
      scheduleProcessed[i] = false;
    }
  }
}
