const char MainPage[] PROGMEM = R"=====(
<!DOCTYPE html> 
  <html>
   <head> 
       <title>E-SMART HOME</title> 
       <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0-beta3/css/all.min.css">
       <style>
          body,html {
            text-align:center;
            background-color: #EEEEEE;
            height: 100%;
            margin: 0;
          }
          #khoi {
            border: black solid 2px;   
            width:330px;
            height: 80%;
            border-radius:10px;
            margin: 0 auto;
            background-color: white; 
          }
          .button {
            background: #66FFCC;
            width: 90px;
            height: 60px;
            margin:5px 5px;
            color:white;
            font-weight: bold; 
            border-radius: 10px;

            text-align: center; /* Căn giữa chữ */
            text-decoration: none; /* Loại bỏ gạch chân */
            display: inline-block; /* Hiển thị dưới dạng khối */
            font-size: 16px; /* Kích thước chữ */
            cursor: pointer; /* Con trỏ chuột */
            box-shadow: 0 5px #666; /* Bóng đổ để tạo hiệu ứng lồi */
            border-radius: 12px; /* Bo tròn góc */
          }
          .button:hover {
            background-color: #66FF99; /* Thay đổi màu khi di chuột */
        }

        .button:active {
            box-shadow: 0 5px #666; /* Giảm bóng đổ khi nhấn */
            transform: translateY(5px); /* Dịch chuyển nút xuống khi nhấn */
        }
          .khoibattat {
            margin: 10px;
          }
          .cooloff {
            display: flex;
            margin: 20px;
            justify-content: center;
            align-items: center;
          }
          .dryfan {
            margin:20px;
            display: flex;
            justify-content: center;
            align-items: center;
          }
          .khoidieuchinh {
            margin-top: 40px;
            display: flex;
            justify-content: center;
            align-items: center;
          }

          .khoihengio {
            margin-top: 40px;
          }
          .chedo {
            display: flex;
            justify-content: center;
            align-items: center;
          }
          .hengio {
            margin-top: 40px;
            display: flex;
            justify-content: center;
            align-items: center;
          }

       </style>
       <meta name="viewport" content="width=device-width,user-scalable=0" charset="UTF-8">
   </head>
   <body>
    <div class="remotedaikin">
      <h1>REMOTE DAIKIN</h1>
      <div id="khoi">
          <div class="khoibattat">
              <div class="cooloff">
                  <button class="button cool" onclick="sendData('COOL')">COOL</button>
                  <button class="button off" onclick="sendData('OFF')">OFF</button>
              </div>
              <div class="dryfan">
                  <button class="button" onclick="sendData('DRY')">DRY</button>
                  <button class="button" onclick="sendData('FAN ONLY')">FAN ONLY</button>
              </div>
          </div>
          <div class="khoidieuchinh">
              <div>
                  <button class="button" onclick="sendData('UP')">
                      <i class="fas fa-caret-up"></i>
                  </button>
                  <button class="button" onclick="sendData('DOWN')">
                      <i class="fas fa-caret-down"></i>
                  </button>
              </div>
              <div>
                  <button class="button" onclick="sendData('FAN')">FAN</button>
                  <button class="button" onclick="sendData('ECONO')">ECONO</button>
              </div>
          </div>
          <div class="khoihengio">
              <div class="chedo">
                      <button class="button" onclick="sendData('COMFORT')">COMF</button>
                      <button class="button" onclick="sendData('POWERFUL')">POWER</button>
                      <button class="button" onclick="sendData('SWING')">SWING</button>
              </div>
              <div class="hengio">
                      <button class="button" onclick="sendData('ON')">ON</button>
                      <button class="button" onclick="sendData('OFF')">OFF</button>
                      <button class="button" onclick="sendData('CANCEL')">CANCEL</button>
              </div>
          </div>
      </div>
   </div>
      <script>
            window.onload = function(){
              init();
            }
            var Socket;      //Khai báo biến Socket
            function init(){
              //Khởi tạo websocket
              Socket = new WebSocket('ws://' + window.location.hostname + ':81/');
              //Nhận broadcase từ server
              Socket.onmessage = function(event){
                document.getElementById("responseText").innerHTML = event.data;
              }
            }
            //-----------Gửi dữ liệu lên Server-------------------
            function sendData(data){
              Socket.send(data);
            }
      </script>
   </body> 
  </html>
  )=====";