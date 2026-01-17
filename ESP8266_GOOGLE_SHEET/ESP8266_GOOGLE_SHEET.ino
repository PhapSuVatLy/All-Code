#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
const char* host = "script.google.com";
const int httpsPort = 443;
String GAS_ID = "AKfycbyNWiLhJYcXVlzmFWGoWqPcOtA1pohSx_4s_XTbSVXMpcbxHK0WTQeW-Gk9zL-wcRB38g";
WiFiClientSecure client;
const char* ssid = "DTM E-SMART";     //Tên wifi
const char* password = "0919890938";  //Mật khẩu
#include <Wire.h>                 //Thư viện giao tiếp I2C
#include <LiquidCrystal_I2C.h>    //Thư viện giao tiếp LCD theo chuẩn I2C
LiquidCrystal_I2C lcd(0x27,16,2); //Khai báo địa chỉ và thông tin LCD
#include "DHTesp.h"
DHTesp dht;
int dhtPin=16;
float temp;
float humi;
unsigned long currentTime=millis();
unsigned long currentTime2=millis();

void setup() {
  Serial.begin(115200);
  Serial.println();
  dht.setup(dhtPin, DHTesp::DHT11);
  Wire.begin();      
  lcd.init();                //Khởi tạo LCD
  lcd.clear();               //Xóa màn hình
  lcd.backlight();           //Bật đèn nền cho LCD
  lcd.setCursor(4,0);        
  lcd.print("Welcome!");
  Serial.print("Connecting to wifi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  client.setInsecure();

  lcd.clear();
  lcd.setCursor(0,0);        
  lcd.print("T:");    
  lcd.setCursor(10,0);        
  lcd.print("H:");
}

void loop() {
  if(millis()-currentTime>1000){
    float h = dht.getHumidity();
    float t = dht.getTemperature();
    Serial.print(dht.getStatusString());
    Serial.print("\t");
    Serial.print(h, 1);
    Serial.print("\t\t");
    Serial.print(t, 1);
    if(dht.getStatusString()=="OK"){
      temp = t;
      humi = h;
      lcd.setCursor(2,0);        
      lcd.print(dataForm(t, 4, 1));
      lcd.print((char)223);
      lcd.print("C");
      lcd.setCursor(12,0);
      lcd.print(dataForm(h, 3, 0));
      lcd.print("%");
    }
    currentTime=millis();
  }
  if(millis()-currentTime2>10000){
    upData();
    currentTime2=millis();
  }
}
void upData(){
  Serial.print("connecting to ");
  Serial.println(host);

  if (!client.connect(host, httpsPort)) {
    Serial.println("connection failed");
    return;
  }
  // Create a URL for sending or writing data to Google Sheets.
  String Send_Data_URL = "sts=write";
  Send_Data_URL += "&temp=" + String(temp);
  Send_Data_URL += "&humi=" + String(humi);

  String url = "/macros/s/" + GAS_ID + "/exec?"+Send_Data_URL;
  Serial.println(url);

  client.print(String("GET ") + url + " HTTP/1.1\r\n" +
               "Host: " + host + "\r\n" +
               "User-Agent: BuildFailureDetectorESP8266\r\n" +
               "Connection: close\r\n\r\n");
 Serial.println("OK");
}
String dataForm(float value, int leng, int decimal){
  String str = String(value,decimal);
  if(str.length()<leng){
    int space = leng-str.length();
    for(int i=0;i<space;++i){
      str = " "+str;
    }
  }
  return str;
}