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
          #remotetivi {
            display: block;
          }
          /* phần giao diện remote tivi */
          #khoi1 {
            border: black solid 2px;   
            width:330px; 
            border-radius:10px;
            margin: 0 auto;
            background-color: white;            
          }
          .button{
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

        .first-row{
          display: flex;
        }
          .awsome-button {
            margin: 15px 15px 20px 27px;
            width: 60px;
            height: 60px;
            background-color: red;
            border: none;
            border-radius: 50%;
            justify-content: center;
            align-items: center;
            box-shadow: 0 6px #666, 0 6px 12px rgba(0, 0, 0, 0.2);
            cursor: pointer;
            transition: box-shadow 0.1s ease, transform 0.1s ease;
        }
        .awsome-button:active {
            box-shadow: 0 3px #666, 0 3px 6px rgba(0, 0, 0, 0.2);
            transform: translateY(3px);
        }

        .power-button i {
            font-size: 24px;
            color: white;
        }

        .mutesource {
          margin:10px;
        }
        .source {
          margin-left: 9px;
        }
        .tuychinh {
          display: flex;
        }
        .awsome-dir-button {
          width: 60px;
            height: 60px;
            background-color: #007BFF;
            border: none;
            border-radius: 50%;
            justify-content: center;
            align-items: center;
            box-shadow: 0 6px #666, 0 6px 12px rgba(0, 0, 0, 0.2);
            cursor: pointer;
            position: relative;
            transition: box-shadow 0.1s ease, transform 0.1s ease;
            margin: 9.3px;
        }
        .awsome-dir-button i {
            font-size: 24px;
            color: white;
        }

        .awsome-dir-button:active {
            box-shadow: 0 3px #666, 0 3px 6px rgba(0, 0, 0, 0.2);
            transform: translateY(3px);
        }

        /* phần css của giao diện remote */
        #remotedaikin {
            display: none;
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
    <button class="button" onclick="toggleDisplay()"><i class="fa-solid fa-atom"></i></button>
    <!-- giao diện phần remote tivi -->
    <div id="remotetivi">
      <h1>Remote Tivi</h1>
      <div id="khoi1">
           <div class="first-row">
              <button class="awsome-button" onclick="sendData('POWER')">
                <i class="fas fa-power-off"></i>
              </button>
              <div class="mutesource">
                <button class="button mute" onclick="sendData('MUTE')">MUTE</button>
                <button class="button source" onclick="sendData('SOURCE')">SOURCE</button>
              </div>
          </div>
          <div class="tuychinh">
            <div>
              <button class="button" onclick="sendData('VOL+')">VOL+</button>
              <button class="button" onclick="sendData('VOL-')">VOL-</button>
            </div>
            <div>
              <button class="button" onclick="sendData('CH+')">CH+</button>
              <button class="button" onclick="sendData('CH-')">CH-</button>
            </div>
            <div>
              <button class="button" onclick="sendData('MENU')">MENU</button>
              <button class="button" onclick="sendData('EXIT')">EXIT</button>
            </div>
          </div>
          <div>
            <button class="awsome-dir-button" onclick="sendData('UP')">
              <i class="fas fa-caret-up"></i>
            </button>
          </div>
          <div>
                <button class="awsome-dir-button" onclick="sendData('LEFT')">
                <i class="fas fa-caret-left"></i>
                </button>
                <button class="button" onclick="sendData('ENTER')">ENTER</button>
                <button class="awsome-dir-button" onclick="sendData('RIGHT')">
                <i class="fas fa-caret-right"></i>
                </button>
            </div>
          <div>
            <button class="awsome-dir-button" onclick="sendData('DOWN')">
              <i class="fas fa-caret-down"></i>
            </button>
          </div>
          <div style="margin-bottom:10px">
            <button class="button" onclick="sendData('PLAY')">PLAY</button>
            <button class="button" onclick="sendData('BACK')">BACK</button>
            <button class="button" onclick="sendData('NEXT')">NEXT</button>
          </div>
          <div id="responseText"></div>
      </div>
    </div>

    <!-- giao diện phần remote daikin -->
    <div id="remotedaikin">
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
            // bật tắt dao diện
            function toggleDisplay() {
            var remotetivi = document.getElementById('remotetivi');
            var remotedaikin = document.getElementById('remotedaikin');

            if (remotetivi.style.display === 'block') {
                remotetivi.style.display = 'none';
                remotedaikin.style.display = 'block';
            } else {
                remotetivi.style.display = 'block';
                remotedaikin.style.display = 'none';
            }
        }
      </script>
   </body> 
  </html>
)=====";