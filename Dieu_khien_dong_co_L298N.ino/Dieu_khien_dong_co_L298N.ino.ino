// Khai báo các chân kết nối đến module L298N
const int IN1 = 5;   // Chân IN1 của L298N kết nối đến chân D1 của ESP8266
const int IN2 = 4;   // Chân IN2 của L298N kết nối đến chân D2 của ESP8266
const int ENA = 14;  // Chân ENABLE của L298N kết nối đến chân D5 của ESP8266 (chân PWM)

// Thiết lập tốc độ PWM (0-1023)
const int PWM_VALUE = 800; // Tốc độ động cơ (0-1023)

void setup() {
  // Thiết lập các chân là OUTPUT
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  // Bắt đầu Serial Monitor để debug (nếu cần)
  Serial.begin(115200);
}

void loop() {
  // Điều khiển động cơ theo chiều kim đồng hồ
  analogWrite(ENA, PWM_VALUE);  // Thiết lập tốc độ động cơ

  // Đổi chiều động cơ
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  Serial.println("Chay nguoc chieu kim dong ho");
  delay(5000); // Đợi 5 giây
}
