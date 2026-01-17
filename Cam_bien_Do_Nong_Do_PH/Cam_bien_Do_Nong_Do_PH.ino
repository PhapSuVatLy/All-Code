#include <Wire.h>

float calibration_value = 20.24 - 0.7; // Giá trị hiệu chuẩn pH
int buffer_arr[10], temp;
float ph_act;

void setup() {
  Serial.begin(9600);
}

void loop() {
  // Đọc 10 giá trị từ cảm biến pH (GPIO 35)
  for (int i = 0; i < 10; i++) {
    buffer_arr[i] = analogRead(35);
    delay(30);
  }

  // Sắp xếp giá trị theo thứ tự tăng dần (Bubble Sort)
  for (int i = 0; i < 9; i++) {
    for (int j = i + 1; j < 10; j++) {
      if (buffer_arr[i] > buffer_arr[j]) {
        temp = buffer_arr[i];
        buffer_arr[i] = buffer_arr[j];
        buffer_arr[j] = temp;
      }
    }
  }

  // Tính trung bình giá trị từ phần giữa của mảng (bỏ 2 giá trị nhỏ nhất & lớn nhất)
  unsigned long avgval = 0;
  for (int i = 2; i < 8; i++) {
    avgval += buffer_arr[i];
  }

  // Chuyển đổi giá trị ADC thành điện áp
  float volt = (float)avgval * 3.3 / 4096.0 / 6;

  // Tính giá trị pH
  ph_act = -5.70 * volt + calibration_value;

  // Hiển thị giá trị pH lên Serial Monitor
  Serial.print("pH Value: ");
  Serial.println(ph_act);

  delay(1000); // Chờ 1 giây trước khi đo tiếp
}
