#include <SoftwareSerial.h>

SoftwareSerial Bluetooth(2, 3); // kết nối TX Bluetooth với chân RX 2 của Arduino, kết nối RX Bluetooth với chân TX 3 của Arduino
int ledPin1 = 4; // kết nối đèn với chân 4 của Arduino
int ledPin2 = 5;
int relay = 6;


void setup() {
  Serial.begin(9600);
  Bluetooth.begin(9600);
  pinMode(ledPin1, OUTPUT); // thiết lập chân 4 là đầu ra
  pinMode(ledPin2, OUTPUT);
  pinMode(relay, OUTPUT);
}

void loop()
{
  String voice = "";
  if (Bluetooth.available())
  {
    voice = "";
    voice = Bluetooth.readStringUntil('\n');
    Bluetooth.println(voice);
  }

  if (voice == "mở đèn 1")
  {
    digitalWrite(ledPin1, HIGH);
  }
  else if (voice == "Tắt Đèn 1")
  {
    digitalWrite(ledPin1, LOW);
  }
  else if (voice == "mở đèn 2")
  {
    digitalWrite(ledPin2, HIGH);
  }
  else if (voice == "tắt đèn 2")
  {
    digitalWrite(ledPin2, LOW);
  }
  else if (voice == "mở đèn 3")
  {
    digitalWrite(relay, HIGH);
  }
  else if (voice == "tắt đèn 3")
  {
    digitalWrite(relay, LOW);
  }
  else if (voice == "mở hết đèn")
  {
    digitalWrite(ledPin1, HIGH);
    digitalWrite(ledPin2, HIGH);
    digitalWrite(relay, HIGH);

  }
  else if (voice == "tắt hết đèn")
  {
    digitalWrite(ledPin1, LOW);
    digitalWrite(ledPin2, LOW);
    digitalWrite(relay, LOW);
  }
}
