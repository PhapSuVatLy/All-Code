#define buzzer D1 // Chân được kết nối với còi là GPIO5 (D1 trên NodeMCU)

void setup() {
  pinMode(buzzer, OUTPUT); // Chân D1 được khai báo là đầu ra
}

void loop() {
  tone(buzzer, 1000); // Gửi tín hiệu 1Khz tới còi
  delay(1000);
  noTone(buzzer);     // Dừng còi
  delay(1000);        // Chờ một giây rồi lặp lại
}
