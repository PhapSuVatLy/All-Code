#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <WebSocketsServer.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include "RemoteDaikin.h"
const uint16_t kIrLed = 4;
IRsend irsend(kIrLed);
const uint8_t daikinPowerOn[] = {0x11, 0xDA, 0x24, 0x00, 0xF0, 0x0A};//0x11DA2400F00A
const uint8_t daikinOFF[] = {0x11, 0xDA, 0x20, 0x00, 0xF0, 0x0A};    //0x11DA2000F00A;
const uint8_t daikinFan[] = {0x11, 0xDA, 0x2C, 0x00, 0xF0, 0x0A}; //0x11DA2C00F00A
WebSocketsServer webSocket = WebSocketsServer(81);
ESP8266WebServer webServer(80);
char* ssid = "Sao Le";
char* pass = "77777777";
//=========Biến chứa mã HTLM Website==//

//=========================================//
void setup() {
  WiFi.begin(ssid,pass);
  Serial.begin(9600);
  Serial.print("Connecting");
  while(WiFi.status()!=WL_CONNECTED){
    delay(500);
    Serial.print("...");
  }
  Serial.println(WiFi.localIP());

  webServer.on("/",[]{
    String s = MainPage;
    webServer.send(200,"text/html",s);
  });
  webServer.begin();
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  irsend.begin();
}

void loop() {
  webServer.handleClient();
  webSocket.loop();
}

//=======CHUONG TRINH CON===============//
void webSocketEvent(uint8_t num, WStype_t type,
                    uint8_t * payload,
                    size_t length)
{
  String payloadString = (const char *)payload;
  Serial.print("payloadString= ");
  Serial.println(payloadString);
  // mã hex của remote tivi
  if(payloadString == "POWER"){
    irsend.sendNEC(0x10EFEB14, 32);     //ĐIỀN MÃ IR CỦA REMOTE
    webSocket.broadcastTXT("OK POWER");
  }else if(payloadString == "SOURCE"){
    irsend.sendNEC(0x10EFC33C, 32);
    webSocket.broadcastTXT("OK SOURCE");
  }else if(payloadString == "ENTER"){
    irsend.sendNEC(0x10EFD926, 32);
    webSocket.broadcastTXT("OK ENTER");
  }else if(payloadString == "CH+"){
    irsend.sendNEC(0xFFE21D, 32);
    webSocket.broadcastTXT("OK CH+");
  }else if(payloadString == "CH-"){
    irsend.sendNEC(0xFFA25D, 32);
    webSocket.broadcastTXT("OK CH-");
  }else if(payloadString == "VOL+"){
    irsend.sendNEC(0xFFA857, 24);
    webSocket.broadcastTXT("OK VOL+");
    Serial.println("+");
  }else if(payloadString == "VOL-"){
    irsend.sendNEC(0xFFE01F, 24);
    webSocket.broadcastTXT("OK VOL-");
    Serial.println("-");
  }else if(payloadString == "UP"){
    irsend.sendNEC(0x10EF49B6, 32);
    webSocket.broadcastTXT("OK UP");
  }else if(payloadString == "DOWN"){
    irsend.sendNEC(0x10EF1BE4, 32);
    webSocket.broadcastTXT("OK DOWN");
  }else if(payloadString == "RIGHT"){
    irsend.sendNEC(0x10EFF906, 32);
    webSocket.broadcastTXT("OK RIGHT");
  }else if(payloadString == "LEFT"){
    irsend.sendNEC(0x10EFE916, 32);
    webSocket.broadcastTXT("OK LEFT");
  }else if(payloadString == "MENU"){
    irsend.sendNEC(0x10EF2BD4, 32);
    webSocket.broadcastTXT("OK MENU");
  }else if(payloadString == "EXIT"){
    irsend.sendNEC(0x10EF3BC4, 32);
    webSocket.broadcastTXT("OK EXIT");
  }else if(payloadString == "MUTE"){
    irsend.sendNEC(0x10EFFB04, 32);
    webSocket.broadcastTXT("OK MUTE");
  }else if(payloadString == "NEXT"){
    irsend.sendNEC(0x10EF53AC, 32);
    webSocket.broadcastTXT("OK NEXT");
  }else if(payloadString == "BACK"){
    irsend.sendNEC(0x10EFD32C, 32);
    webSocket.broadcastTXT("OK BACK");
  }else if(payloadString == "PLAY"){
    irsend.sendNEC(0x10EFE31C, 32);
    webSocket.broadcastTXT("OK PLAY");
  }
  // mã hex remote daikin
  if(payloadString == "COOL"){
    irsend.sendDaikin(daikinPowerOn, sizeof(daikinPowerOn) / sizeof(daikinPowerOn[0]) * 8);
     //ĐIỀN MÃ IR CỦA REMOTE
    webSocket.broadcastTXT("OK COOL");
  }else if(payloadString == "OFF"){
    irsend.sendDaikin(daikinOFF, sizeof(daikinOFF) / sizeof(daikinOFF[0]) * 8);
    webSocket.broadcastTXT("OK OFF");
  }else if(payloadString == "DRY"){
    irsend.sendNEC(0xB3E2CB06, 32);
    irsend.sendNEC(0xEC6D4A98, 32);
    irsend.sendNEC(0xCEED802, 32);    // CHÚ Ý
    webSocket.broadcastTXT("OK DRY");
  }else if(payloadString == "ONLY FAN"){
    irsend.sendDaikin(daikinFan, sizeof(daikinFan) / sizeof(daikinFan[0]) * 8);
    webSocket.broadcastTXT("OK ONLY FAN");
  }else if(payloadString == "UP"){
    irsend.sendNEC(0xB3E2CB06, 32);
    irsend.sendNEC(0xF994BD3E, 32);
    irsend.sendNEC(0x9EC1EAD5, 32);
    webSocket.broadcastTXT("OK UP");
  }else if(payloadString == "DOWN"){
    irsend.sendNEC(0xB3E2CB06, 32);
    irsend.sendNEC(0xE7DAD0D4, 32);
    irsend.sendNEC(0x31B1BAA1, 32);
    webSocket.broadcastTXT("OK DOWN");
  }else if(payloadString == "FAN"){
    irsend.sendNEC(0xB3E2CB06, 32);
    irsend.sendNEC(0xEC89AB82, 32);
    irsend.sendNEC(0xB3D267C, 32);   /// CHÚ Ý
    webSocket.broadcastTXT("OK FAN");
  }else if(payloadString == "ECONO"){
    irsend.sendNEC(0xB3E2CB06, 32);
    irsend.sendNEC(0x7AB7F0DF, 32);
    irsend.sendNEC(0x175AA56F, 32);
    webSocket.broadcastTXT("OK ECONO");
  }else if(payloadString == "COMFORT"){
    irsend.sendNEC(0xB4E2CC9A, 32);  /// CHÚ Ý
    irsend.sendNEC(0xF1757A25, 32);
    irsend.sendNEC(0x50A3DDAB, 32);
    webSocket.broadcastTXT("OK COMFORT");
  }else if(payloadString == "POWERFUL"){
    irsend.sendNEC(0xB3E2CB06, 32);
    irsend.sendNEC(0x92330BCE, 32);
    irsend.sendNEC(0xCAC07223, 32);
    webSocket.broadcastTXT("OK POWERFUL");
  }else if(payloadString == "SWING"){
    irsend.sendNEC(0xB3E2CB06, 32);
    irsend.sendNEC(0xACA9D9E6, 32);
    irsend.sendNEC(0xB0F3F325, 32);
    webSocket.broadcastTXT("OK SWING");
  }else if(payloadString == "ON"){
    irsend.sendNEC(0xB3E2CB06, 32);
    irsend.sendNEC(0xC8EE5F82, 32);
    irsend.sendNEC(0x106422ED, 32);
    webSocket.broadcastTXT("OK ON");
  }else if(payloadString == "OFF"){
    irsend.sendNEC(0xB3E2CB06, 32);
    irsend.sendNEC(0xCAC04FAA, 32);
    irsend.sendNEC(0x45A1FDA1, 32);
    webSocket.broadcastTXT("OK OFF");
  }else if(payloadString == "CANCEL"){
    irsend.sendNEC(0xB3E2CB06, 32);
    irsend.sendNEC(0x26588382, 32);       //CHÚ Ý
    irsend.sendNEC(0x801C88CB, 32);
    webSocket.broadcastTXT("OK CANCEL");
  }
}
