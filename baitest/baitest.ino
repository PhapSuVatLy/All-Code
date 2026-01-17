const int ledPin1 = 1;    // Chân điều khiển đèn 1 (TX - GPIO1)
const int ledPin2 = 3;    // Chân điều khiển đèn 2 (RX - GPIO3)
const int buttonPin = D2; // Chân nút nhấn (GPIO4)
int buttonPressCount = 0; // Biến đếm số lần nhấn

void setup() {
  pinMode(ledPin1, OUTPUT);         // Thiết lập chân đèn 1 là đầu ra (TX)
  pinMode(ledPin2, OUTPUT);         // Thiết lập chân đèn 2 là đầu ra (RX)
  pinMode(buttonPin, INPUT_PULLUP); // Thiết lập chân nút nhấn với điện trở kéo lên

  digitalWrite(ledPin1, LOW);  // Tắt đèn lúc đầu
  digitalWrite(ledPin2, LOW);  // Tắt đèn lúc đầu
}

void loop() {
  // Kiểm tra trạng thái nút nhấn
  if (digitalRead(buttonPin) == LOW) {
    delay(50); // Chống dội nút nhấn
    while (digitalRead(buttonPin) == LOW); // Chờ nhả nút

    // Tăng biến đếm mỗi lần nhấn
    buttonPressCount++;

    // Kiểm tra số lần nhấn để quyết định bật/tắt đèn
    if (buttonPressCount % 2 == 1) {
      digitalWrite(ledPin1, HIGH); // Bật đèn (TX)
      digitalWrite(ledPin2, HIGH); // Bật đèn (RX)
    } else {
      digitalWrite(ledPin1, LOW);  // Tắt đèn (TX)
      digitalWrite(ledPin2, LOW);  // Tắt đèn (RX)
    }
  }
}
