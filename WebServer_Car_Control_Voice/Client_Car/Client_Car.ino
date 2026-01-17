#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <SoftwareSerial.h>
#include "VoiceRecognitionV3.h"

const char* ssid = "esp";
const char* password = "77777777";

VR myVR(D8, D7); // D2:RX, D1:TX
const int buttonAhead = D1;  // Chân nối nút nhấn tiến
const int buttonBack = D2;   // Chân nối nút nhấn lùi
const int buttonRight = D4;  // Chân nối nút nhấn phải
const int buttonLeft = D3;   // Chân nối nút nhấn trái
const int buttonLed = D5;   // Chân nối nút nhấn trái
const int buttonCoi = D6;   // Chân nối nút nhấn trái
const int ledPin = D0;
bool state = false;

#define tien    (0)
#define lui    (1)
#define trai  (2)
#define phai (3)
#define dung    (4)
#define batden    (5)
#define tatden    (6)
#define batcoi  (7)
#define tatcoi (8)

WiFiClient client;


uint8_t buf[64];

void printSignature(uint8_t *buf, int len) {
  for (int i = 0; i < len; i++) {
    if (buf[i] > 0x19 && buf[i] < 0x7F) {
      Serial.write(buf[i]);
    } else {
      Serial.print("[");
      Serial.print(buf[i], HEX);
      Serial.print("]");
    }
  }
}

void printVR(uint8_t *buf) {
  Serial.println("VR Index\tGroup\tRecordNum\tSignature");

  Serial.print(buf[2], DEC);
  Serial.print("\t\t");

  if (buf[0] == 0xFF) {
    Serial.print("NONE");
  } else if (buf[0] & 0x80) {
    Serial.print("UG ");
    Serial.print(buf[0] & (~0x80), DEC);
  } else {
    Serial.print("SG ");
    Serial.print(buf[0], DEC);
  }
  Serial.print("\t");

  Serial.print(buf[1], DEC);
  Serial.print("\t\t");
  if (buf[3] > 0) {
    printSignature(buf + 4, buf[3]);
  } else {
    Serial.print("NONE");
  }
  Serial.println("\r\n");
}

void setup() {
  myVR.begin(9600);
  Serial.begin(115200);
  Serial.println("Voice Control car");
  // Cấu hình các chân nút nhấn là INPUT_PULLUP
  pinMode(buttonAhead, INPUT_PULLUP);
  pinMode(buttonBack, INPUT_PULLUP);
  pinMode(buttonRight, INPUT_PULLUP);
  pinMode(buttonLeft, INPUT_PULLUP);
  pinMode(buttonLed, INPUT_PULLUP);
  pinMode(buttonCoi, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  // Kết nối với AP của server
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print(".");
  }
  Serial.println("Connected to AP");
  if (myVR.clear() == 0) {
    Serial.println("Recognizer cleared.");
  } else {
    Serial.println("Không tìm thấy VoiceRecognitionModule.");
    while (1);
  }
  if (myVR.load((uint8_t)tien) >= 0) Serial.println("tien loaded");
  if (myVR.load((uint8_t)lui) >= 0) Serial.println("lui loaded");
  if (myVR.load((uint8_t)trai) >= 0) Serial.println("trai loaded");
  if (myVR.load((uint8_t)phai) >= 0) Serial.println("phai loaded");
  if (myVR.load((uint8_t)dung) >= 0) Serial.println("dung loaded");
  if (myVR.load((uint8_t)batden) >= 0) Serial.println("bat den loaded");
  if (myVR.load((uint8_t)tatden) >= 0) Serial.println("tat den loaded");
  if (myVR.load((uint8_t)batcoi) >= 0) Serial.println("bat coi loaded");
  if (myVR.load((uint8_t)tatcoi) >= 0) Serial.println("tat coi loaded");
}

void sendDataToServer(String state) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    // Tạo URL với dữ liệu trong chuỗi truy vấn
    String url = state;
    
    // Sử dụng WiFiClient trong hàm http.begin()
    http.begin(client, url);
    
    int httpCode = http.GET();

    if (httpCode > 0) {
      String payload = http.getString();
      Serial.println("Response: " + payload);
    } else {
      Serial.println("Error on HTTP request");
    }
    http.end();
  }
}


void loop() {
  if(WiFi.status() != WL_CONNECTED)
  {
    digitalWrite(ledPin, HIGH);
    delay(500);
    digitalWrite(ledPin, LOW);
    delay(500);
    state = false;
  } else if(WiFi.status() == WL_CONNECTED && !state)
  {
    digitalWrite(ledPin, HIGH);
    state = true;
  }

  int ret = myVR.recognize(buf, 50);
    if (ret > 0) {
    switch (buf[1]) {
      case tien:
        sendDataToServer("http://192.168.4.1/?State=F");
        break;
      case dung:
        sendDataToServer("http://192.168.4.1/?State=S");
        break;
      case lui:
        sendDataToServer("http://192.168.4.1/?State=B");
        break;

      case trai:
        sendDataToServer("http://192.168.4.1/?State=L");
        break;

      case phai:
        sendDataToServer("http://192.168.4.1/?State=R");
        break;

      case batden:
        sendDataToServer("http://192.168.4.1/?State=M");
        break;

      case tatden:
        sendDataToServer("http://192.168.4.1/?State=N");
        break;

      case batcoi:
        sendDataToServer("http://192.168.4.1/?State=P");
        break;

      case tatcoi:
        sendDataToServer("http://192.168.4.1/?State=K");
        break;
      default:
        Serial.println("Lệnh không được định nghĩa");
        break;
    }
    printVR(buf);
  }

  
  if (!digitalRead(buttonAhead)) {
    sendDataToServer("http://192.168.4.1/?State=F");
    while (!digitalRead(buttonAhead));  // Chờ đến khi nút được nhả
    sendDataToServer("http://192.168.4.1/?State=S"); // Gửi lệnh dừng
  }
  if (!digitalRead(buttonBack)) {
    sendDataToServer("http://192.168.4.1/?State=B");
    while (!digitalRead(buttonBack));  // Chờ đến khi nút được nhả
    sendDataToServer("http://192.168.4.1/?State=S");
  }
  if (!digitalRead(buttonLeft)) {
    sendDataToServer("http://192.168.4.1/?State=L");
    while (!digitalRead(buttonLeft));  // Chờ đến khi nút được nhả
    sendDataToServer("http://192.168.4.1/?State=S");
  }
  if (!digitalRead(buttonRight)) {
    sendDataToServer("http://192.168.4.1/?State=R");
    while (!digitalRead(buttonRight));  // Chờ đến khi nút được nhả
    sendDataToServer("http://192.168.4.1/?State=S");
  }
    if (!digitalRead(buttonLed)) {
    sendDataToServer("http://192.168.4.1/turnonled");
    while (!digitalRead(buttonLed));  // Chờ đến khi nút được nhả
    sendDataToServer("http://192.168.4.1/turnoffled");
  }
    if (!digitalRead(buttonCoi)) {
    sendDataToServer("http://192.168.4.1/turnoncoi");
    while (!digitalRead(buttonCoi));  // Chờ đến khi nút được nhả
    sendDataToServer("http://192.168.4.1/turnoffcoi");
  }
}
