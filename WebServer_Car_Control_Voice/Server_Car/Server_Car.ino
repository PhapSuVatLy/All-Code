#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "esp";
const char* password = "77777777";

ESP8266WebServer server(80);  // Khởi tạo server ở cổng 80

void setup() {
  Serial.begin(115200);

  // Thiết lập ESP8266 ở chế độ Access Point
  WiFi.softAP(ssid, password);
  Serial.println("Access Point Started");
  
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP Address: ");
  Serial.println(IP);

  // Xử lý yêu cầu GET từ client
  server.on("/", handleClientRequest);

  // Bắt đầu server
  server.begin();
  Serial.println("HTTP server started");
}

void handleClientRequest() {
  // Kiểm tra xem URL có chứa tham số 'State' hay không
  if (server.hasArg("State")) {
    String state = server.arg("State");  // Lấy giá trị của tham số 'State'
    Serial.println("Received State: " + state);

    // Phản hồi lại client
    String response = "State received: " + state;
    server.send(200, "text/plain", response);

    // Xử lý theo giá trị của state nếu cần
    if (state == "F") {
      Serial.println("Moving Forward");
    } else if (state == "B") {
      Serial.println("Moving Backward");
    } else if (state == "L") {
      Serial.println("Turning Left");
    } else if (state == "R") {
      Serial.println("Turning Right");
    } else if (state == "S") {
      Serial.println("Stopped");
    }
  } else {
    // Nếu không có tham số 'State', phản hồi lỗi
    server.send(400, "text/plain", "Bad Request: Missing 'State' parameter");
  }
}

void loop() {
  server.handleClient();  // Xử lý yêu cầu từ client
}
