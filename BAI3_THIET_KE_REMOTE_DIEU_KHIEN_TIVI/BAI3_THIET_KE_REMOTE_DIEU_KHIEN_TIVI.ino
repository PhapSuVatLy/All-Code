#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <WebSocketsServer.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include "setupPage.h"
IRsend irsend(14);
WebSocketsServer webSocket = WebSocketsServer(81);
ESP8266WebServer webServer(80);
char* ssid = "Dinh Thien";
char* pass = "123456789";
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
  if(payloadString == "POWER"){
    irsend.sendSony(0xA90, 12);     //ĐIỀN MÃ IR CỦA REMOTE
    webSocket.broadcastTXT("OK POWER");
  }else if(payloadString == "SOURCE"){
    irsend.sendSony(0xA50, 12);
    webSocket.broadcastTXT("OK SOURCE");
  }else if(payloadString == "ENTER"){
    irsend.sendSony(0xA70, 12);
    webSocket.broadcastTXT("OK ENTER");
  }else if(payloadString == "CH+"){
    irsend.sendSony(0x90, 12);
    webSocket.broadcastTXT("OK CH+");
  }else if(payloadString == "CH-"){
    irsend.sendSony(0x890, 12);
    webSocket.broadcastTXT("OK CH-");
  }else if(payloadString == "VOL+"){
    irsend.sendSony(0x490, 12);
    webSocket.broadcastTXT("OK VOL+");
  }else if(payloadString == "VOL-"){
    irsend.sendSony(0xC90, 12);
    webSocket.broadcastTXT("OK VOL-");
  }else if(payloadString == "UP"){
    irsend.sendSony(0x2F0, 12);
    webSocket.broadcastTXT("OK UP");
  }else if(payloadString == "DOWN"){
    irsend.sendSony(0xAF0, 12);
    webSocket.broadcastTXT("OK DOWN");
  }else if(payloadString == "RIGHT"){
    irsend.sendSony(0xCD0, 12);
    webSocket.broadcastTXT("OK RIGHT");
  }else if(payloadString == "LEFT"){
    irsend.sendSony(0x2D0, 12);
    webSocket.broadcastTXT("OK LEFT");
  }else if(payloadString == "MENU"){
    irsend.sendSony(0x70, 12);
    webSocket.broadcastTXT("OK MENU");
  }else if(payloadString == "EXIT"){
    irsend.sendSony(0x62E9, 15);
    webSocket.broadcastTXT("OK EXIT");
  }else if(payloadString == "MUTE"){
    irsend.sendSony(0x290, 12);
    webSocket.broadcastTXT("OK MUTE");
  }else if(payloadString == "NEXT"){
    irsend.sendSony(0x5EE9, 15);
    webSocket.broadcastTXT("OK NEXT");
  }else if(payloadString == "BACK"){
    irsend.sendSony(0x1EE9, 15);
    webSocket.broadcastTXT("OK BACK");
  }else if(payloadString == "PLAY"){
    irsend.sendSony(0x4CE9, 15);
    webSocket.broadcastTXT("OK PLAY");
  }
}
