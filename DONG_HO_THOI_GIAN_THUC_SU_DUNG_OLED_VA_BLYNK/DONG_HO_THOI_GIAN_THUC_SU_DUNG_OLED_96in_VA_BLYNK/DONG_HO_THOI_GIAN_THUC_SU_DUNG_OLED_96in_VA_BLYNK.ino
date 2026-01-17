#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <TimeLib.h>
#include <WidgetRTC.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Fonts/FreeSerif9pt7b.h>
#include <Arduino.h>

#include "DHTesp.h"
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHTesp dht;
unsigned long timeShowOled=millis();
int chedo = 1;
BlynkTimer timer;
float temperature, humidity;

#define BLYNK_TEMPLATE_ID "TMPL6Z6dPq56K"
#define BLYNK_TEMPLATE_NAME "Button""
#define BLYNK_AUTH_TOKEN "_icAoIUWF4QlFfKB8WDkRFa-JpMA46AI"
char auth[] = "_icAoIUWF4QlFfKB8WDkRFa-JpMA46AI";
char ssid[] = "Sao Le";
char pass[] = "77777777";
const int btLcd = 14;
int btLcdState = HIGH;

WidgetRTC rtc;

BLYNK_CONNECTED() {
  rtc.begin();
}
void setup() {
  pinMode(btLcd, INPUT);
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {  
    Serial.println("SSD1306 allocation failed");
    for(;;);
  }
  delay(2000); // Pause for 2 seconds
  dht.setup(16, DHTesp::DHT11);
  Serial.begin(9600);
  delay(2000);
  display.display();
  delay(2000); 
  Blynk.begin(auth, ssid, pass);
  setSyncInterval(10 * 60);
}
void loop() {
  Blynk.run();
  timer.run();
  if(digitalRead(btLcd)==LOW){
    if(btLcdState==HIGH){
      btLcdState=LOW;
      if(chedo == 1) {chedo = -1;} else if(chedo == -1) {chedo =1 ;}
    }
  }else{
    btLcdState=HIGH;
  }

  Serial.println(chedo);
  delay(1000);
  switch (chedo) {
  case 1:
    if(millis()-timeShowOled>dht.getMinimumSamplingPeriod()){
          float t = dht.getTemperature();
          float h = dht.getHumidity();
          if(dht.getStatusString()=="OK"){
            temperature=t;
            humidity=h;
            showOled(temperature, humidity);
            String message = " Temperature: " + String(temperature) + " " + "Humidity: " + String(humidity);
            Serial.println(message);
          }
          timeShowOled=millis();
        }
    break;
  case -1:
    clockDisplay();
    break;
  default:
    break;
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
void clockDisplay(){
  char bufTime[] = "00:00:00";
  char bufDate[] = "00/00/0000";
  sprintf(bufTime,"%02i:%02i:%02i",hour(),minute(),second());
  sprintf(bufDate,"%02i/%02i/%04i",day(),month(),year());
  display.clearDisplay(); 
  display.setTextSize(1);       
  display.setCursor(0,15);             
  display.println(bufDate);
  display.setTextSize(2);
  display.setCursor(0,50);             
  display.println(bufTime);
  display.display();
}