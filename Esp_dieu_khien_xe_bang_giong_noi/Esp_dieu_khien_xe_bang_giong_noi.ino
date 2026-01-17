#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>

const char* ssid = "Sao Le";
const char* password = "77777777";
WebServer server(80);
String webPage = "OK";

int ENA = 5;
int ENB = 4;
int IN_1 = 16;
int IN_2 = 17;
int IN_3 = 18;
int IN_4 = 19;
int speedCar = 800;
void setup(void) {
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN_1, OUTPUT);
  pinMode(IN_2, OUTPUT);
  pinMode(IN_3, OUTPUT);
  pinMode(IN_4, OUTPUT);

  digitalWrite(ENA, LOW);
  digitalWrite(ENB, LOW);

  delay(1000);
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.println("");
  // Chờ đợi kết nối
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid); 
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  if (MDNS.begin("esp32")) {
    Serial.println("MDNS responder started");
  }
server.on("/", [] () {
  server.send(200, "text/html", webPage);
});

server.on("/go", [] () {
  server.send(200, "text/html", webPage);
    Serial.print("Tien len");
      digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, HIGH);
      digitalWrite(ENA, HIGH);

      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, HIGH);
      digitalWrite(ENB, HIGH);
    delay(1000);
    stopRobot();
});

server.on("/around", [] () {
  server.send(200, "text/html", webPage);
    Serial.print("quay");
    digitalWrite(IN_1, LOW);
    digitalWrite(IN_2, HIGH);
    digitalWrite(ENA, HIGH);

    digitalWrite(IN_3, HIGH);
    digitalWrite(IN_4, LOW);
    digitalWrite(ENB, HIGH);
    delay(600);
    stopRobot();
});

server.on("/gogogo", [] () {
  server.send(200, "text/html", webPage);
    Serial.print("tiến thẳng");
    digitalWrite(IN_1, LOW);
    digitalWrite(IN_2, HIGH);
    digitalWrite(ENA, HIGH);

    digitalWrite(IN_3, HIGH);
    digitalWrite(IN_4, LOW);
    digitalWrite(ENB, HIGH);
    delay(1000);
    stopRobot();
});

server.on("/back", [] () {
  server.send(200, "text/html", webPage);
    Serial.print("Đi lùi");
      digitalWrite(IN_1, HIGH);
      digitalWrite(IN_2, LOW);
      digitalWrite(ENA, HIGH);

      digitalWrite(IN_3, HIGH);
      digitalWrite(IN_4, LOW);
      digitalWrite(ENB, HIGH);
    delay(1000);
    stopRobot();
});

server.on("/right", [] () {
  server.send(200, "text/html", webPage);
    Serial.print("Tien len");
    digitalWrite(IN_1, HIGH);
    digitalWrite(IN_2, LOW);
    digitalWrite(ENA, HIGH);

    digitalWrite(IN_3, HIGH);
    digitalWrite(IN_4, LOW);
    digitalWrite(ENA, HIGH);
    delay(100);
    stopRobot();
});

server.on("/left", [] () {
  server.send(200, "text/html", webPage);
    Serial.print("Tien len");
    digitalWrite(IN_1, LOW);
    digitalWrite(IN_2, HIGH);
    digitalWrite(ENA, HIGH);

    digitalWrite(IN_3, LOW);
    digitalWrite(IN_4, HIGH);
    digitalWrite(ENA, HIGH);
    delay(100);
    stopRobot();
});
server.begin();
Serial.println("HTTP server started");
}

void loop(void) {
  server.handleClient();
}

void stopRobot() {
    digitalWrite(IN_1, LOW);
    digitalWrite(IN_2, LOW);
    digitalWrite(ENA, LOW);

    digitalWrite(IN_3, LOW);
    digitalWrite(IN_4, LOW);
    digitalWrite(ENA, LOW);
}
