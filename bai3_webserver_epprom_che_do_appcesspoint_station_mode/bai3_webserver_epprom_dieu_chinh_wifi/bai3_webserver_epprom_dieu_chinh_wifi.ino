#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
ESP8266WebServer webServer(80);
char ssid[] = "Sao Le";
char pass[] = "77777777";
const char MainPage[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
  <title>HOME PAGE</title>
</head>
  <style>
    body{text-align:center;}
    h1 {color:#003399;}
    a {text-decoration: none;color:#FFFFFF;}
    .bt_on {height:50px; width:100px; margin10px 0;background-color:#FF6600;border-radius:5px}
    .bt_off {height:50px; width:100px; margin10px 0;background-color:#00FF00;border-radius:5px}
    </style>
    <meta charset="UTF-8">
<body>
  <h1>ESP8266 Web Server</h1>
  <div id="reponsetext"></div>
  <div>Trang thai tren chan D1: <b><pan id="trangthaiD1"></pan></b></div>
  <div>
    <button class="bt_on" onclick="getdata('onD1')">ON</button>
    <button class="bt_off" onclick="getdata('offD1')">OFF</button>
  </div>
  <div>Trang thai tren chan D2: <b><pan id="trangthaiD2"></pan></b></div>
  <div>
    <button class="bt_on" onclick="getdata('onD2')">ON</button>
    <button class="bt_off" onclick="getdata('offD2')">OFF</button>
  </div>
  <div>Trang thai tren chan D3: <b><pan id="trangthaiD3"></pan></b></div>
  <div>
    <button class="bt_on" onclick="getdata('onD3')">ON</button>
    <button class="bt_off" onclick="getdata('offD3')">OFF</button>
  </div>
  <div>Trang thai tren chan D4: <b><pan id="trangthaiD4"></pan></b></div>
  <div>
    <button class="bt_on" onclick="getdata('onD4')">ON</button>
    <button class="bt_off" onclick="getdata('offD4')">OFF</button>
  </div>
  <div>Thiết lập thông tin WiFi kết nối</div>
  <div>Nhập tên Wifi</div>
  <div><input id="ssid"></div>

  <div>Password wifi:</div>
  <div><input id="pass"></div>
  <div>
    <button class="bt_write" onclick="writeEEPROM()">WRITE</button>
    <button class="bt_restart" onclick="restartESP()">RESTART</button>
    <button class="bt_clear" onclick="clearEEPROM()">CLEAR</button>
  </div>
  <div id>IP connected:<pan id="ipconnected"></pan></div>
  
  <script type="text/javascript">
  //-----TẠO ĐỐI TƯỢNG REQUEST-------
    function create_obj() {
      td = navigator.appName;
      if(td == "Microsoft Internet Explorer") {
        obj = new ActiveXObject("Microsoft.XMLHTTP");
      }else{
        obj = new XMLHttpRequest();
      }
      return obj;
    }
  var xhttp = create_obj();
  //--------THIẾT LẬP DỮ LIỆU VÀ GỬI REQUUEST------
  function getdata(url) {
    xhttp.open("GET","/"+url,true);
    xhttp.onreadystatechange = process;
    xhttp.send();
  }
  //------KIỂM TRA RESPONSE-------
  function process() {
    if(xhttp.readyState == 4 && xhttp.status == 200) {
      ketqua = xhttp.responseText;
      document.getElementById("reponsetext").innerHTML=ketqua;
    }
  }
  setInterval(function() {
      getstatus();
  }, 1000);
  function getstatus() {
    xhttp.open("GET", "getstatus", true);
    xhttp.onreadystatechange = process_json;
    xhttp.send();
  }
  function process_json() {
    if(xhttp.readyState == 4 && xhttp.status == 200) {
      var trangthai_JSON = xhttp.responseText;
      var Obj = JSON.parse(trangthai_JSON);
      document.getElementById("trangthaiD1").innerHTML = Obj.D1;
      document.getElementById("trangthaiD2").innerHTML = Obj.D2;
      document.getElementById("trangthaiD3").innerHTML = Obj.D3;
      document.getElementById("trangthaiD4").innerHTML = Obj.D4;
    }
  }
  </script>
</body>
</html>
)=====";
void mainpage(){
  String s = MainPage;
  webServer.send(200, "text/html", s);
}
void on_D1(){
  digitalWrite(D1, LOW);
  webServer.send(200, "text/html", "D1 da ON");
}
void off_D1(){
  digitalWrite(D1, HIGH);
  webServer.send(200, "text/html", "D1 da OFF");
}
void on_D2(){
  digitalWrite(D2, LOW);
  webServer.send(200, "text/html", "D2 da ON");
}
void off_D2(){
  digitalWrite(D2, HIGH);
  webServer.send(200, "text/html", "D2 da OFF");
}
void on_D3(){
  digitalWrite(D3, LOW);
  webServer.send(200, "text/html", "D3 da ON");
}
void off_D3(){
  digitalWrite(D3, HIGH);
  webServer.send(200, "text/html", "D3 da OFF");
}
void on_D4(){
  digitalWrite(D4, LOW);
  webServer.send(200, "text/html", "D4 da ON");
}
void off_D4(){
  digitalWrite(D4, HIGH);
  webServer.send(200, "text/html", "D4 da OFF");
}
void get_status() {
  String d1, d2, d3, d4;
  if(digitalRead(D1)==1) {
    d1 = "OFF";
  }else{
    d1 = "ON";
  }
  if(digitalRead(D2)==1) {
    d2 = "OFF";
  }else{
    d2 = "ON";
  }
  if(digitalRead(D3)==1) {
    d3 = "OFF";
  }else{
    d3 = "ON";
  }
  if(digitalRead(D4)==1) {
    d4 = "OFF";
  }else{
    d4 = "ON";
  }
  String s = "{\"D1\": \""+ d1 + "\", \"D2\":\""+ d2 +"\", \"D3\":\"" + d3 +"\", \"D4\":\""+ d4 +"\"}";
  webServer.send(200, "appllication/json", s);
}
void setup() {
pinMode(D1, OUTPUT);
pinMode(D2, OUTPUT);
pinMode(D3, OUTPUT);
pinMode(D4, OUTPUT);
WiFi.begin(ssid,pass);
Serial.begin(9600);
Serial.print("Connecting");
while(WiFi.status()!=WL_CONNECTED) {
  delay(500);
  Serial.print("...");
}
Serial.println(WiFi.localIP());

webServer.on("/",mainpage);
webServer.on("/getstatus", get_status);
webServer.on("/onD1",on_D1);
webServer.on("/offD1",off_D1);
webServer.on("/onD2",on_D2);
webServer.on("/offD2",off_D2);
webServer.on("/onD3",on_D3);
webServer.on("/offD3",off_D3);
webServer.on("/onD4",on_D4);
webServer.on("/offD4",off_D4);
webServer.begin();
}

void loop() {
webServer.handleClient();
}
//“==CHƯƠNG TRÌNH CON PHỤC VỤ WEBSERVER======//
void mainpage();
void on_D1();
void off_D1();
void on_D2();
void off_D2();
void on_D3();
void off_D3();
void on_D4();
void off_D4();
void get_status();
