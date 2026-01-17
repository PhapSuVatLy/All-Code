const char MainPage[] PROGMEM = R"=====(
<!doctype html>
  <html>
  <head>
      <title>HOME PAGE</title>
      <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0-beta3/css/all.min.css">
      <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/5.15.4/css/all.min.css">
      <script type="text/javascript" src="https://www.gstatic.com/charts/loader.js"></script>
      <script src="https://cdnjs.cloudflare.com/ajax/libs/Chart.js/2.9.4/Chart.bundle.min.js"></script>
      <script src="https://cdn.jsdelivr.net/npm/chartjs-gauge@0.3.0/dist/chartjs-gauge.min.js"></script>
      
      <style>
          body,html {
            /* background-image: url('penaldo.jpg'); */
            margin: 0;
            padding: 0;
            height: 100vh;
            background-color: #EEEEEE;
          }
          body {
            display: flex;
          }
          *{
            padding: 0;
            margin: 0 auto;
            box-sizing: border-box;
          }
          .box1{
            width: 5%;
            height: 100%;
            display: flex;
            flex-direction: column;
          }
          .icon-container {
            margin-top: 15px;
            display: flex;
            flex-direction: column;
            align-items: center;
            gap: 20px;
        }
        .icon {
            font-size: 40px; /* Kích thước icon */
            color: #333;     /* Màu sắc icon */
        }
        .icon:hover {
          cursor: pointer;
        }
          .box2 {
            width: 95%;
          }

          header {
            position: relative;
            overflow: hidden;
            width: 100%;
            height: 10%;
            display: flex;
            border-radius: 10px;
            border: 2px solid black;
            justify-content: center; /* Căn giữa theo chiều ngang */
            align-items: center;    /* Căn giữa theo chiều dọc */
            background-color: #FFFFFF;
          }
          header::after {
            content: '';
            position: absolute;
            top: 4px; /* Độ dày của phần màu xanh */
            left: 4px; /* Độ dày của phần màu xanh */
            width: calc(100% - 8px); /* Trừ độ dày của phần màu xanh */
            height: calc(100% - 8px); /* Trừ độ dày của phần màu xanh */
            background-color: white;
            border-radius: inherit;
            z-index: -1;
        }
          h1 p{
            margin:0;
          }

          section {
            position: relative;
            overflow: hidden;
          
            margin-top: 10px;
            width: 100%;
            height: 87%;
            justify-content: center; /* Căn giữa theo chiều ngang */
            align-items: center;    /* Căn giữa theo chiều dọc */
                  }
            

          .giamsat {
            margin-left: 50px;
            width: 48%;
            height:100%;
            margin: 0;
            border-radius: 10px;
            text-align: center;
            border: 1px solid black;
            background-color: white;
          }

          .giamsat::after {
            content: '';
            position: absolute;
            top: 4px; /* Độ dày của phần màu xanh */
            left: 4px; /* Độ dày của phần màu xanh */
            width: calc(100% - 8px); /* Trừ độ dày của phần màu xanh */
            height: calc(100% - 8px); /* Trừ độ dày của phần màu xanh */
            background-color: white;
            border-radius: inherit;
            z-index: -1;
        }
          h2 {
            margin-top:10px;
            height: 10%;
          }
          .gauge {
            display: flex;
            height: 35%;
          }

          .gauge-container {
            width: 300px;
            height: 300px;
        }
        #temperatureGauge {
          margin-left:30px;
        }
        #humidityGauge {
          margin-right: 50px;
        }

          .nhietdoam {
            display: flex;
          }

          .nhietdo {
            font-size: 30px;
            color: #e74c3c;
            margin-left: 80px;
            margin-top: 0;
          }
          .doam {
            font-size: 30px;
            color: #3498db;
            margin-right: 140px;
            margin-top: 0;
          }
          .icon {
            font-size: 30px;

        }
        .temperature {
            color: #e74c3c; /* Red color for temperature */
        }
        .humidity {
            color: #3498db; /* Blue color for humidity */
        }

          .dieukhien {
            position: absolute; /* khối sẽ dính bên phải */
            top: 0;
            right: 0;
            width: 48%;
            height:100%;
            border-radius: 10px;
            text-align: center;
            border: 1px solid black;
            background-color: white;
          }
          .dieukhien::after {
            content: '';
            position: absolute;
            top: 4px; /* Độ dày của phần màu xanh */
            left: 4px; /* Độ dày của phần màu xanh */
            width: calc(100% - 8px); /* Trừ độ dày của phần màu xanh */
            height: calc(100% - 8px); /* Trừ độ dày của phần màu xanh */
            background-color: white;
            border-radius: inherit;
            z-index: -1;
        }

          .nutnhan {
            display: flex;
            height: 90%;
          }
          a {text-decoration: none;color:#FFFFFF;}
          .button {
            height:50px; 
            width:100px; 
            margin:10px 0;
            border-radius:5px;
            background: linear-gradient(45deg, #f39c12, #f1c40f);
            box-shadow: 0 4px 6px rgba(0, 0, 0, 0.2);
          }
          .button:hover {
            cursor: pointer;
            background: linear-gradient(45deg, #f1c40f, #f39c12);
            box-shadow: 0 6px 8px rgba(0, 0, 0, 0.3);
            transform: translateY(-2px);
          }

      </style>
      <meta name="viewport" content="width=device-width,user-scalable=0" charset="UTF-8">
  </head>
  <body onload="javascript:init()">
    <div class="box1">
      <div class="icon-container">
        <i class="fas fa-tools icon"></i>
        <i class="fas fa-cube icon"></i>
        <i class="fas fa-sun icon"></i>
        <i class="fas fa-users icon"></i>
        <i class="fas fa-building icon"></i>
        <i class="fas fa-map-marker-alt icon"></i>
      </div>
    </div>
    <div class="box2">
      <header>
        <div class="container">
          <div class="content">
            <h1>
              <p>HỆ THỐNG GIÁM SÁT NHIỆT ĐỘ ẨM</p>
            </h1>
          </div>
        </div>
      </header>
      <section>
        <div class="khoi giamsat">
          <h2>
            <p>Giám sát nhiệt độ</p>
          </h2>
          <div class="gauge">
            <div class="gauge-container">
              <canvas id="temperatureGauge"></canvas>
            </div>
            <div class="gauge-container">
              <canvas id="humidityGauge"></canvas>
            </div>
          </div>
          <div class="khoi nhietdoam">
            <div class="nhietdo">
              <i class="fas fa-thermometer-half icon temperature"></i>Nhiệt độ:
                <b>
                  <pan id="nhietdo"></pan>&deg;C
                </b>
            </div>
            <div class="doam">
              <i class="fas fa-tint icon humidity"></i>Độ ẩm:
                <b>
                  <pan id="doam"></pan>%
                </b>
            </div>
          </div>  
        </div>
        <div class="khoi dieukhien">
          <h2>
            <p>Điều khiển hệ thống</p>
          </h2>
          <div class="nutnhan">
            <div class="d3">
              <div>Trạng thái trên chân D3: 
                <b>
                  <pan id="trangthaiD3"><pan>
                </b>
              </div>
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
          </div>
        </div>
      </section>
    </div>
      <script>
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
            // gửi dữ liệu lên biểu đồ gauge
            var temperatureGauge, humidityGauge;

        document.addEventListener('DOMContentLoaded', function () {
            var ctx1 = document.getElementById('temperatureGauge').getContext('2d');
            var ctx2 = document.getElementById('humidityGauge').getContext('2d');

            temperatureGauge = new Chart(ctx1, {
                type: 'gauge',
                data: {
                    datasets: [{
                        data: [100.0],
                        value: 30.0,
                        minValue: 0,
                        backgroundColor: ["#ff0000", "#ffff00", "#00ff00"],
                        borderWidth: 2
                    }]
                },
                options: {
                    needle: {
                        radiusPercentage: 2,
                        widthPercentage: 3.2,
                        lengthPercentage: 80,
                        color: 'rgba(0, 0, 0, 1)'
                    },
                    valueLabel: {
                        formatter: function (value, context) {
                            return value.toFixed(1) + ' °C'; // Hiển thị số thập phân
                        }
                    },
                    plugins: {
                        datalabels: {
                            display: false
                        }
                    },
                    title: {
                        display: true,
                        text: 'Temperature (°C)'
                    },
                    layout: {
                        padding: {
                            bottom: 30
                        }
                    }
                }
            });

            humidityGauge = new Chart(ctx2, {
                type: 'gauge',
                data: {
                    datasets: [{
                        data: [100.0],
                        value: 70.0,
                        minValue: 0,
                        backgroundColor: ["#0000ff", "#00ffff", "#00ff00"],
                        borderWidth: 2
                    }]
                },
                options: {
                    needle: {
                        radiusPercentage: 2,
                        widthPercentage: 3.2,
                        lengthPercentage: 80,
                        color: 'rgba(0, 0, 0, 1)'
                    },
                    valueLabel: {
                        formatter: function (value, context) {
                            return value.toFixed(1) + ' %'; // Hiển thị số thập phân
                        }
                    },
                    plugins: {
                        datalabels: {
                            display: false
                        }
                    },
                    title: {
                        display: true,
                        text: 'Humidity (%)'
                    },
                    layout: {
                        padding: {
                            bottom: 30
                        }
                    }
                }
            });
        });

        function updateTemperature(newValue) {
            temperatureGauge.data.datasets[0].value = parseFloat(newValue);
            temperatureGauge.update();
        }

        function updateHumidity(newValue) {
            humidityGauge.data.datasets[0].value = parseFloat(newValue);
            humidityGauge.update();
        }
      </script>
</body>
</html>
)=====";