#include <IRrecv.h>
#include <IRremoteESP8266.h>
#include <IRutils.h>

const int RECV_PIN = D5;

IRrecv irrecv(RECV_PIN);
decode_results results;

void setup() {
  Serial.begin(115200);
  irrecv.enableIRIn();  // Bắt đầu thu tín hiệu IR
}

void loop() {
  if (irrecv.decode(&results)) {
    Serial.println(resultToHexidecimal(&results));  // Hiển thị mã IR dưới dạng hex
    irrecv.resume();  // Chuẩn bị nhận mã tiếp theo
  }
}
