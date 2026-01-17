const char MainPage[] PROGMEM = R"=====(
<!doctype html>
  <html>
  <head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Time Input Example</title>
</head>
<body>
    <h2>Nhập thời gian:</h2>
    
    <label for="hours">Giờ:</label>
    <input type="number" id="hours" name="hours" min="0" max="23" placeholder="HH" required>
    <br><br>
    
    <label for="minutes">Phút:</label>
    <input type="number" id="minutes" name="minutes" min="0" max="59" placeholder="MM" required>
    <br><br>
    
    <button onclick="getTime()">Lấy thời gian</button>
    
    <h3>Thời gian bạn đã nhập:</h3>
    <p id="displayTime"></p>
    <div>
    <button class="button on" onclick="sendData('onD3')">ON</button>
    <button class="button off" onclick="sendData('offD3')">OFF</button>
  </div>
</div>
<div class="d4">
  <div>Trạng thái trên chân D4: <b><pan id="trangthaiD4"><pan></b></div>
  <div>
    <button class="button on" onclick="sendData('onD4')">ON</button>
    <button class="button off" onclick="sendData('offD4')">OFF</button>
  </div>
</div>
    <script>
        function getTime() {
            var hours = document.getElementById("hours").value;
            var minutes = document.getElementById("minutes").value;
            let setTime = [];
            // Kiểm tra nếu giờ hoặc phút rỗng, sẽ cảnh báo người dùng
            if (hours === "" || minutes === "") {
                alert("Vui lòng nhập cả giờ và phút.");
                return;
            }
            
            // Định dạng giờ phút với hai chữ số (01, 02,...)
            hours = ("0" + hours).slice(-2);
            minutes = ("0" + minutes).slice(-2);
            setTime.push({ hour: hours, minute: minutes});
            console.log(setTime);
            sendData(setTime);
        }
        var Socket;      //Khai báo biến Socket
            function init(){
              //Khởi tạo websocket
              Socket = new WebSocket('ws://' + window.location.hostname + ':81/');
              //Nhận broadcase từ server
              Socket.onmessage = function(event){   
                var temp, humi;
                JSONobj = JSON.parse(event.data);   //Tách dữ liệu json
                document.getElementById("trangthaiD3").innerHTML = JSONobj.D3;
                document.getElementById("trangthaiD4").innerHTML = JSONobj.D4;
                temp = JSONobj.Temp;
                humi = JSONobj.Humi;
                document.getElementById("nhietdo").innerHTML = JSONobj.Temp;
                document.getElementById("doam").innerHTML = JSONobj.Humi;
                updateTemperature(temp);
                updateHumidity(humi);
              }
            }
            //-----------Gửi dữ liệu lên Server-------------------
            function sendData(data){
              Socket.send(data);
            }
    </script>
</body>
</html>
