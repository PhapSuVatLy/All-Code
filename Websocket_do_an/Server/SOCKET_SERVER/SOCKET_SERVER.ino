#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <BlynkSimpleEsp8266.h>
#include <ESP8266mDNS.h>  //Thư viện mDNS
#include <WebSocketsServer.h>
#include "DHTesp.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "setupPage2.h"
WebSocketsServer webSocket = WebSocketsServer(81);
ESP8266WebServer webServer(80);
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHTesp dht;
unsigned long timeShowOled=millis();
float temperature, humidity;

int const bt3 = 0;
int const bt4 = 2;
int bt4State, bt3State;
int x3 = 1;
int x4 = 1;
String d3 = "";
String d4 = "";
String strnum0 = "";
String strnum1 = "";
String strnum2 = "";
String strnum3 = "";

BlynkTimer timer_update;
char* ssid = "Sao Le";
char* pass = "77777777";
//============Biến chứa mã HTLM Website==========================================//

//========================================================//
void setup() {
  //===============Thiết lập chân IO======================//
  pinMode(bt3,INPUT);
  pinMode(bt4,INPUT);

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
  delay(2000); // Pause for 2 seconds
  dht.setup(16, DHTesp::DHT11);
}
void loop() {
  MDNS.update();  //mDNS
  webServer.handleClient();
  webSocket.loop();
  timer_update.run();
  // Lệnh cập nhập nhiệt độ và độ ẩm
  if(millis()-timeShowOled>dht.getMinimumSamplingPeriod()){
    if(dht.getStatusString()=="OK"){
      showOled(temperature, humidity);
    }
    timeShowOled=millis();
  }
  if(digitalRead(bt3)==LOW){
    if(bt3State==HIGH){
      bt3State=LOW;
      if(x3 == 1) {
        webSocket.sendTXT(0, "offD3");
        x3 = 0;
      }
      else if(x3 == 0) {
        webSocket.sendTXT(0, "onD3");
        x3 = 1;
      }
    }
  }else{
    bt3State=HIGH;
  }
  if(digitalRead(bt4)==LOW){
    if(bt4State==HIGH){
      bt4State=LOW;
      if(x4 == 1) {
        webSocket.sendTXT(0, "offD4");
        x4 = 0;
      }
      else if(x4 == 0) {
        webSocket.sendTXT(0, "onD4");
        x4 = 1;
      }
    }
  }else{
    bt4State=HIGH;
  }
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
  if(num == 0) {
    strnum0 = String(num);
  }
  if(num == 1) {
    strnum1 = String(num);
  }
  if(num == 2) {
    strnum2 = String(num);
  }
  if(num == 3) {
    strnum3 = String(num);;
  }
  int index1 = payloadString.indexOf("Temperature");
  int index2 = payloadString.indexOf("Humidity");

  if(payloadString == "onD3"){
    webSocket.sendTXT(0, "onD3");
    d3 = "ON";
  }else if(payloadString == "offD3"){
    webSocket.sendTXT(0, "offD3");
    d3 = "OFF";
  }
  if(payloadString == "onD4"){
    webSocket.sendTXT(0, "onD4");
    d4 = "ON";
  }else if(payloadString == "offD4"){
    webSocket.sendTXT(0, "offD4");
    d4 = "OFF";
  }
  // nếu index1 khác -1 (giá trị nếu khong tìm thấy) và True thì thực hiện
  if(index1 != -1){
    Serial.println(index1);
    // Lấy giá trị nhiệt độ từ 4 số
    String temp = payloadString.substring(index1+13,index1+17);
    Serial.println(temp);
    temperature = temp.toFloat();
  }
  if(index2 != -1){
    Serial.println(index2);
    // Lấy giá trị độ ẩm từ 4 số
    String humi = payloadString.substring(index2+10);
    Serial.println(humi);
    humidity = humi.toFloat();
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
ICACHE_RAM_ATTR void updateStateD(){
  String temp = String(temperature);
  String humi = String(humidity);
  String JSONtxt = "{\"D3\":\""+d3+"\",\"D4\":\""+d4+"\",\"Temp\":\""+temp+"\",\"Humi\":\""+humi+"\", \"num0\":\""+strnum0+"\", \"num1\":\""+strnum1+"\", \"num2\":\""+strnum2+"\", \"num3\":\""+strnum3+"\"}";
  webSocket.broadcastTXT(JSONtxt);
  Serial.println(JSONtxt);
}
