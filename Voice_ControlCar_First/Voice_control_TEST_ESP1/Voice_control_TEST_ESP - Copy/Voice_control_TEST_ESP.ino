#include <SoftwareSerial.h>
#include "VoiceRecognitionV3.h"

/**
  Kết nối
  NodeMCU    VoiceRecognitionModule
   D1   ------->     TX
   D2   ------->     RX
*/

VR myVR(D2, D1); // D2:RX, D1:TX

/* Định nghĩa chân điều khiển động cơ L298N */
int RightMotorForward = D5;   // IN1
int RightMotorBackward = D6;  // IN2
int LeftMotorForward = D7;    // IN3
int LeftMotorBackward = D8;   // IN4

#define tien    (0)
#define lui    (1)
#define trai  (2)
#define phai (3)
#define dung    (4)
#define batden    (5)
#define tatden    (6)
#define batcoi  (7)
#define tatcoi (8)

uint8_t records[7]; // Lưu trữ bản ghi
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
  /** Khởi tạo */
  myVR.begin(9600);
  Serial.begin(115200);
  Serial.println("Voice Control car");

  /* Cài đặt chân điều khiển động cơ làm OUTPUT */
  pinMode(LeftMotorForward, OUTPUT);
  pinMode(RightMotorForward, OUTPUT);
  pinMode(LeftMotorBackward, OUTPUT);
  pinMode(RightMotorBackward, OUTPUT);

  if (myVR.clear() == 0) {
    Serial.println("Recognizer cleared.");
  } else {
    Serial.println("Không tìm thấy VoiceRecognitionModule.");
    while (1);
  }

  if (myVR.load((uint8_t)tien) >= 0) Serial.println("hello loaded");
  if (myVR.load((uint8_t)lui) >= 0) Serial.println("right loaded");
  if (myVR.load((uint8_t)trai) >= 0) Serial.println("forword loaded");
  if (myVR.load((uint8_t)phai) >= 0) Serial.println("backword loaded");
  if (myVR.load((uint8_t)dung) >= 0) Serial.println("stopp loaded");
  if (myVR.load((uint8_t)batden) >= 0) Serial.println("bat den loaded");
  if (myVR.load((uint8_t)tatden) >= 0) Serial.println("tat den loaded");
  if (myVR.load((uint8_t)batcoi) >= 0) Serial.println("bat coi loaded");
  if (myVR.load((uint8_t)tatcoi) >= 0) Serial.println("tat coi loaded");;
}

void loop() {
  int ret = myVR.recognize(buf, 50);
  if (ret > 0) {
    switch (buf[1]) {
      case tien:
        Serial.println("Hello command detected");
        TurnLeft();
        delay(500);
        MotorStop();
        break;

      case lui:
        TurnRight();
        delay(500);
        MotorStop();
        break;

      case trai:
        MotorForward();
        delay(500);
        MotorStop();
        break;
      case phai:
        MotorBackward();
        delay(500);
        MotorStop();
        break;

      default:
        Serial.println("Lệnh không được định nghĩa");
        break;
    }
    printVR(buf);
  }
}

/* Tiến */
void MotorForward() {
  digitalWrite(RightMotorForward, HIGH);
  digitalWrite(RightMotorBackward, LOW);
  digitalWrite(LeftMotorForward, HIGH);
  digitalWrite(LeftMotorBackward, LOW);
}

/* Lùi */
void MotorBackward() {
  digitalWrite(RightMotorForward, LOW);
  digitalWrite(RightMotorBackward, HIGH);
  digitalWrite(LeftMotorForward, LOW);
  digitalWrite(LeftMotorBackward, HIGH);
}

/* Rẽ phải */
void TurnRight() {
  digitalWrite(RightMotorForward, LOW);
  digitalWrite(RightMotorBackward, HIGH);
  digitalWrite(LeftMotorForward, HIGH);
  digitalWrite(LeftMotorBackward, LOW);
}

/* Rẽ trái */
void TurnLeft() {
  digitalWrite(RightMotorForward, HIGH);
  digitalWrite(RightMotorBackward, LOW);
  digitalWrite(LeftMotorForward, LOW);
  digitalWrite(LeftMotorBackward, HIGH);
}

/* Dừng */
void MotorStop() {
  digitalWrite(LeftMotorBackward, LOW);
  digitalWrite(RightMotorBackward, LOW);
  digitalWrite(LeftMotorForward, LOW);
  digitalWrite(RightMotorForward, LOW);
}
