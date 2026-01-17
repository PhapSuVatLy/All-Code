#include <Servo.h>
Servo serv;
void setup() {
  Serial.begin(115200);
  serv.attach(D4);

}

void loop() {
  serv.write(0);
  Serial.print("goc hien tai:");
  Serial.println(serv.read());
  delay(1000);
  serv.write(90);
  Serial.print("goc hien tai:");
  Serial.println(serv.read());
  delay(1000);
  serv.write(180);
  Serial.print("goc hien tai:");
  Serial.println(serv.read());
  delay(1000);
  serv.write(90);
  Serial.print("goc hien tai:");
  Serial.println(serv.read());
  delay(1000);
}
