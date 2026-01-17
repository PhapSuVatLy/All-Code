const char MainPage[] PROGMEM = R"=====(
<!doctype html>
  <html>
  <head>
      <title>HOME PAGE</title>
      <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0-beta3/css/all.min.css">
      <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/5.15.4/css/all.min.css">
 
      <script src="https://cdnjs.cloudflare.com/ajax/libs/Chart.js/2.9.4/Chart.bundle.min.js"></script>
      <script src="https://cdn.jsdelivr.net/npm/chartjs-gauge@0.3.0/dist/chartjs-gauge.min.js"></script>
      <script src="https://cdn.jsdelivr.net/npm/moment/min/moment.min.js"></script>
      <style>
          body,html {
            /* background-image: url('penaldo.jpg'); */
            height: 100vh;
            margin: 0;
            background-color: #EEEEEE;
            overflow: auto;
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
          .awsome-button {
            width: 60px;
            height: 60px;
            border: none;
            border-radius: 50%;
            justify-content: center;
            align-items: center;
            box-shadow: 0 6px #666, 0 6px 12px rgba(0, 0, 0, 0.2);
            cursor: pointer;
            transition: box-shadow 0.1s ease, transform 0.1s ease;
        }
        .awsome-button:hover {
            background-color: #33FF99;
        }
        .awsome-button:active {
            box-shadow: 0 3px #666, 0 3px 6px rgba(0, 0, 0, 0.2);
            transform: translateY(3px);
            background-color: #33FF33;
        }
         #User{
            background-color: #33FF33;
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
        #box3 {
            width: 95%;
            display: none;
        }
                 /* chế độ hẹn giờ */
          .chedohengio{
            margin-top: 4px;
            margin-right: 10px;
            position: relative;
            overflow: hidden;
            width: 99%;
            height: 10%;
            display: flex;
            border-radius: 10px;
            border: 2px solid black;
            background-color: #FFFFFF;
            justify-content: center; /* Căn giữa theo chiều ngang */
            align-items: center;    /* Căn giữa theo chiều dọc */
          }
          .taochedo{
            margin-top: 4px;
            margin-right: 10px;
            position: relative;
            overflow: auto;
            width: 99%;
            height: 87%;
            border-radius: 10px;
            border: 2px solid black;
            background-color: white;
        }
        #box-caidat {
            display: flex;
            flex-wrap: wrap;
        }
        .par-hgio {
            background-color: white;
            padding: 20px;
            border-radius: 10px;
            box-shadow: 0 0 10px rgba(0, 0, 0, 0.1);
            margin: 10px;
            width: 200px;
            height: 280px;
            position: relative;
        }
        #box-hgio {
            display: none;
            top: 30px;
            right: 30px;
            position: absolute;
            z-index: 10;
        }
        #toggleTimeInputBtn {
            position: absolute;
            top: 0;
            right: 0;
            width: 70px;
            height: 70px;
            background-color: #4CAF50;
            color: white;
            padding: 10px;
            border: none;
            border-radius: 50%;
            cursor: pointer;
            font-size: 20px;
            transition: background-color 0.3s;
            outline: none;
        }
        #toggleTimeInputBtn:hover {
            background-color: #45a049;
        }
        .deleteBtn {
            position: absolute;
            top: 0;
            right: 0;
            width: 40px;
            height: 40px;
            background-color: #f44336;
            color: white;
            padding: 10px;
            border: none;
            border-radius: 50%;
            cursor: pointer;
            font-size: 20px;
            transition: background-color 0.3s;
            outline: none;
        }
        .deleteBtn:hover {
            background-color: #e53935;
        }
        .timeInputSection {
          margin-right: 10px;

        }
        input[type="number"] {
            width: 60px;
            padding: 8px;
            margin: 5px;
            border: 1px solid #ccc;
            border-radius: 5px;
            text-align: center;
            font-size: 16px;
        }
        input[type="text"] {
            width: 40%;
            padding: 8px;
            margin: 5px;
            border: 1px solid #ccc;
            border-radius: 5px;
            text-align: center;
            font-size: 16px;
        }
        label {
            font-size: 16px;
            margin-right: 10px;
        }

        .submitTimeBtn {
            background-color: #4CAF50;
            color: white;
            padding: 10px 20px;
            border: none;
            border-radius: 5px;
            cursor: pointer;
            font-size: 16px;
            transition: background-color 0.3s;
            outline: none;
        }
        .submitTimeBtn:hover {
            background-color: #45a049;
        }
          .box2 {
            width: 95%;
            display: block;
          }
          header {
            margin-top: 4px;
            margin-right: 10px;
            position: relative;
            overflow: hidden;
            width: 99%;
            height: 10%;
            display: flex;
            border-radius: 10px;
            border: 2px solid black;
            justify-content: center; /* Căn giữa theo chiều ngang */
            align-items: center;    /* Căn giữa theo chiều dọc */
            background-color: #FFFFFF;
          }
          section {
            position: relative;
            margin-right: 10px;
            margin-top: 10px;
            width: 99%;
            height: 87%;
            justify-content: center; /* Căn giữa theo chiều ngang */
            align-items: center;    /* Căn giữa theo chiều dọc */
                  }
          .box-two-client {
            display: flex;
          }
          h2 {
            margin-top:10px;
            height: 10%;
          }
          .green-light {
            width: 30px;
            height: 30px;
            background: radial-gradient(circle, rgba(0,255,0,1) 40%, rgba(0,200,0,1) 70%, rgba(0,150,0,1) 100%);
            border-radius: 50%;
            box-shadow: 0 0 20px rgba(0, 255, 0, 0.8), 0 0 40px rgba(0, 255, 0, 0.6), 0 0 60px rgba(0, 255, 0, 0.4);
            margin-top: 0px;
            transition: opacity 0.5s ease-in-out;
            opacity: 1;
        }
          .gauge {
            display: flex;
            height: 35%;
            margin-top: -30px;
          }
          .gauge-container {
            width: 300px;
            height: 300px;
        }
        .temperatureGauge {
          margin-left:0px;
        }
        .humidityGauge {
          margin-right: 50px;
        }
          .nhietdoam {
            display: flex;
          }
          .nhietdo {
            font-size: 30px;
            color: #e74c3c;
            margin-left: 90px;
            margin-top: -10px;
          }
          .doam {
            font-size: 30px;
            color: #3498db;
            margin-right: 110px;
            margin-top: -10px;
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
        .box-switch {
          position: relative;
        }
        .white-box {
            background-color: #fff; /* Màu trắng cho hộp */
            padding: 20px;
            display: inline-block;
            border-radius: 8px;
            box-shadow: 0px 4px 8px rgba(0, 0, 0, 0.1); /* Hiệu ứng bóng mờ */
            text-align: center;
            margin-top:30px;
            margin-right: 80px;
            margin-left: 80px;
            width: 160px;
            height: 115px;
        }
        /* CSS cho công tắc chuyển đổi (switch) */
        .switch {
            position: relative;
            display: inline-block;
            width: 60px;
            height: 34px;
            margin-bottom: 20px;
        }
        .switch input {
            opacity: 0;
            width: 0;
            height: 0;
        }
        .slider {
            position: absolute;
            cursor: pointer;
            top: 0;
            left: 0;
            right: 0;
            bottom: 0;
            background-color: #ccc;
            transition: .4s;
            border-radius: 34px;
        }
        .slider:before {
            position: absolute;
            content: "";
            height: 26px;
            width: 26px;
            left: 4px;
            bottom: 4px;
            background-color: white;
            transition: .4s;
            border-radius: 50%;
        }
        input:checked + .slider {
            background-color: #2196F3;
        }
        input:checked + .slider:before {
            transform: translateX(26px);
        }
        /* Style cho slider tròn */
        .slider.round {
            border-radius: 34px;
        }
        .slider.round:before {
            border-radius: 50%;
        }
        /* CSS cho hiển thị trạng thái */
        .stateDisplay {
            font-size: 16px;
            font-weight: bold;
            color: #333;
            margin-top: 0;
        }
        /* CSS cho input text */
        .text-input {
            padding: 10px;
            width: 150px;
            border: 1px solid #ccc;
            border-radius: 5px;
            margin-top: 20px;
            text-align: center;
        }
        #box-client-1 {
          margin-right: 10px;
            position: absolute;
            width: 48%;
            height: 60%;
            border-radius: 10px;
            text-align: center;
            border: 2px solid black;
            background-color: white;
        }
        #box-client-2 {
            position: absolute;
            right: 0;
            width: 48%;
            height: 60%;
            border-radius: 10px;
            text-align: center;
            border: 2px solid black;
            background-color: white;
        }
        .Chart-real-time{
          position: relative;
          border: 2px solid black;
          margin-top: 400px;
          border-radius: 10px;
        }
        .clearButton {
          position: absolute;
            margin: 20px;
        }
        .DeleteChart {
            position: absolute;
            margin: 20px;
            background-color: #3498db; /* Màu xanh dương */
            border: none;
            color: white;
            padding: 15px 30px;
            text-align: center;
            text-decoration: none;
            display: inline-block;
            font-size: 16px;
            cursor: pointer;
            border-radius: 25px; /* Bo tròn các góc */
            transition: background-color 0.3s, transform 0.2s; /* Hiệu ứng chuyển màu và khi nhấn */
            box-shadow: 0 5px 15px rgba(0, 0, 0, 0.2); /* Hiệu ứng bóng đổ */
        }
        /* Hiệu ứng khi rê chuột qua nút */
        .DeleteChart:hover {
            background-color: #2980b9; /* Màu xanh đậm hơn */
        }

        /* Hiệu ứng khi nhấn nút */
        .DeleteChart:active {
            transform: translateY(2px); /* Nút bị đẩy xuống nhẹ khi nhấn */
            box-shadow: 0 3px 10px rgba(0, 0, 0, 0.2); /* Bóng đổ nhỏ hơn */
        }
          .chartrealTime {
            width: 90%;
          }
        #realtimeChart1{
            margin-top: 100px;
            position: absolute;
            overflow: auto;
            width: 50%;
        }
        #realtimeChart2 {
            overflow: auto;
            margin-top: 800px;
          }
      </style>
      <meta name="viewport" content="width=device-width,user-scalable=0" charset="UTF-8">
  </head>
  <body onload="javascript:init()">
    <div class="box1">
      <div class="icon-container">
        <button id="User" class="awsome-button" onclick="toggleDisplay2()"><i class="fas fa-users icon"></i></button>
        <button id="SetTm" class="awsome-button" onclick="toggleDisplay1()"><i class="fas fa-cube icon"></i></i></button>
      </div>
    </div>
    <div id="box3">
        <div class="chedohengio">
          <h1><p>Chế Độ Hẹn Giờ </p></h1>
        </div>
      <div class="taochedo">
        
        <button id="toggleTimeInputBtn" onclick="toggleTimeInputBtn()"><i class="fas fa-plus"></i></button>

        <div class="par-hgio" id="box-hgio">
            <div class="timeInputSection">
                <div>
                    <label for="hour">Giờ:</label>
                    <input type="number" id="hour" name="hour" min="0" max="23">
                </div>
                <div>
                    <label for="minute">Phút:</label>
                    <input type="number" id="minute" name="minute" min="0" max="59">
                </div>
                <div>
                  <label for="client">Client:</label>
                  <input type="number" id="client" name="client" min="0" max="255">
                </div>
                <div>
                  <label for="control">Control:</label>
                  <input type="text" id="control" name="control">
                </div>
                <button class="submitTimeBtn" onclick="createDiv()">Tạo</button>
              </div>
          </div>
          <div id="box-caidat"></div>
      </div>
    </div>
    <div class="box2" id="box2">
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
        <div class="box-two-client">
          <div class="khoi giamsat" id="box-client-1">
            <h2>
              <p>Client1</p>
            </h2>
            <div class="green-light" id="greenLight1"></div>
            <div class="gauge">
              <div class="gauge-container">
                <canvas id="temperatureGauge" class="temperatureGauge"></canvas>
              </div>
              <div class="gauge-container">
                <canvas id="humidityGauge" class="humidityGauge"></canvas>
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
            <div class="box-switch">
              <div class="white-box">
                <label class="switch">
                    <input type="checkbox" id="toggleSwitch1" onclick="toggleStateSwitch('toggleSwitch1', 'stateDisplay1', 'D3')">
                    <span class="slider round"></span>
                </label>
                <div id="stateDisplay1" class="stateDisplay">State D3: OFF</div>
              </div>
              <div class="white-box">
                <label class="switch">
                    <input type="checkbox" id="toggleSwitch2" onclick="toggleStateSwitch('toggleSwitch2', 'stateDisplay2', 'D4')">
                    <span class="slider round"></span>
                </label>
                <div id="stateDisplay2" class="stateDisplay">State D4: OFF</div>
              </div>
            </div>
          </div>
          <div class="khoi giamsat" id="box-client-2">
            <h2>
              <p>Client2</p>
            </h2>
            <div class="green-light" id="greenLight2"></div>
            <div class="gauge">
              <div class="gauge-container">
                <canvas id="temperatureGauge2" class="temperatureGauge"></canvas>
              </div>
              <div class="gauge-container">
                <canvas id="humidityGauge2" class="humidityGauge"></canvas>
              </div>
            </div>
            <div class="khoi nhietdoam">
              <div class="nhietdo">
                <i class="fas fa-thermometer-half icon temperature"></i>Nhiệt độ:
                  <b>
                    <pan id="nhietdo2"></pan>&deg;C
                  </b>
              </div>
              <div class="doam">
                <i class="fas fa-tint icon humidity"></i>Độ ẩm:
                  <b>
                    <pan id="doam2"></pan>%
                  </b>
              </div>
            </div>
            <div class="box-switch">
              <div class="white-box">
                <label class="switch">
                    <input type="checkbox" id="toggleSwitch3" onclick="toggleStateSwitch('toggleSwitch3', 'stateDisplay3', 'D3')">
                    <span class="slider round"></span>
                </label>
                <div id="stateDisplay3" class="stateDisplay">State D3: OFF</div>
              </div>
              <div class="white-box">
                <label class="switch">
                    <input type="checkbox" id="toggleSwitch4" onclick="toggleStateSwitch('toggleSwitch4', 'stateDisplay4', 'D4')">
                    <span class="slider round"></span>
                </label>
                <div id="stateDisplay4" class="stateDisplay">State D4: OFF</div>
              </div>
            </div>
          </div>
        </div>
        <div class="Chart-real-time">
          <div class="clearButton"><button id="clearButton" class="DeleteChart">Clear Data</button></div>
          <div class="chartrealTime"><canvas id="realtimeChart1"></canvas></div>
        </div>
      </section>
    </div>
      <script>
let divCount = 0;
const maxDivs = 10;
let CountId = 0;
let isEditable = true;
let setTime = [];


window.onload = function(){
  init();
}
var Socket;      //Khai báo biến Socket
function init(){
  //Khởi tạo websocket
  Socket = new WebSocket('ws://' + window.location.hostname + ':81/');
  //Nhận broadcase từ server
  Socket.onmessage = function(event){
    var temp, humi, clientled1, clientled2;
    JSONobj = JSON.parse(event.data);   //Tách dữ liệu json
    clientled1 = JSONobj.num0;
    clientled2 = JSONobj.num1;
    temp = JSONobj.Temp;
    humi = JSONobj.Humi;
    document.getElementById("nhietdo").innerHTML = JSONobj.Temp;
    document.getElementById("doam").innerHTML = JSONobj.Humi;
    document.getElementById("nhietdo2").innerHTML = JSONobj.Temp;
    document.getElementById("doam2").innerHTML = JSONobj.Humi;
    updateChart(temp, humi);
    client_connect_led1(clientled1);
    client_connect_led2(clientled2);
  }
}
//-----------Gửi dữ liệu lên Server-------------------
function sendData(data){
  Socket.send(data);
}
// gửi dữ liệu lên biểu đồ gauge
var temperatureGauge, humidityGauge, temperatureGauge2, humidityGauge2;

document.addEventListener('DOMContentLoaded', function () {
var ctx1 = document.getElementById('temperatureGauge').getContext('2d');
var ctx2 = document.getElementById('humidityGauge').getContext('2d');
var ctx3 = document.getElementById('temperatureGauge2').getContext('2d');
var ctx4 = document.getElementById('humidityGauge2').getContext('2d');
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
  temperatureGauge2 = new Chart(ctx3, {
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
humidityGauge2 = new Chart(ctx4, {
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
 // Thiết lập biểu đồ ctx
const ctxclient1 = document.getElementById('realtimeChart1').getContext('2d');
const realtimeChart1 = new Chart(ctxclient1, {
    type: 'bar', // Dùng bar vì cần cột cho độ ẩm
    data: {
        labels: [], // Nhãn thời gian
        datasets: [
            {
                label: 'Temperature (°C)',
                type: 'line',
                borderColor: 'rgba(255, 99, 132, 1)', // Đỏ
                backgroundColor: 'rgba(255, 99, 132, 0.2)',
                fill: false,
                yAxisID: 'y-axis-temp',
                data: []
            },
            {
                label: 'Humidity (%)',
                type: 'bar',
                backgroundColor: 'rgba(54, 162, 235, 0.5)', // Xanh dương
                yAxisID: 'y-axis-humidity',
                data: []
            }
        ]
    },
    options: {
        scales: {
            x: {
                type: 'time',
                time: {
                    unit: 'second',
                    tooltipFormat: 'HH:mm:ss',
                    displayFormats: {
                        second: 'HH:mm:ss'
                    }
                }
            },
            yAxes: [
                {
                    id: 'y-axis-temp',
                    position: 'left',
                    ticks: {
                        beginAtZero: true,
                        suggestedMax: 100,
                        color: 'rgba(255, 99, 132, 1)' // Đỏ
                    },
                    grid: {
                        color: 'rgba(255, 99, 132, 0.2)' // Màu lưới nhẹ nhàng
                    }
                },
                {
                    id: 'y-axis-humidity',
                    position: 'right',
                    ticks: {
                        beginAtZero: true,
                        suggestedMax: 100,
                        color: 'rgba(54, 162, 235, 1)' // Xanh dương
                    },
                    grid: {
                        drawOnChartArea: false, // Không vẽ lưới trên khu vực biểu đồ
                        color: 'rgba(54, 162, 235, 0.2)' // Màu lưới nhẹ nhàng
                    }
                }
            ]
        },
        plugins: {
            title: {
                display: true,
                text: 'Real-time Temperature and Humidity Monitoring' // Tiêu đề của biểu đồ
            }
        }
    }
});


function loadData() {
            const savedData = localStorage.getItem('realtimeChartData1');
            if (savedData) {
                const parsedData1 = JSON.parse(savedData);
                realtimeChart1.data.labels = parsedData1.labels;
                realtimeChart1.data.datasets[0].data = parsedData1.temperatureData;
                realtimeChart1.data.datasets[1].data = parsedData1.humidityData;
                realtimeChart1.update();
            }
}

// Hàm lưu dữ liệu vào localStorage
function saveData() {
    const data = {
        labels: realtimeChart1.data.labels,
        temperatureData: realtimeChart1.data.datasets[0].data,
        humidityData: realtimeChart1.data.datasets[1].data
    };
    localStorage.setItem('realtimeChartData1', JSON.stringify(data));
    localStorage.setItem('realtimeChartData2', JSON.stringify(data));
}
// Hàm truyền biến dữ liệu cho gauge, biểu đồ
function updateChart(temp, humi) {
    // Gía trị ngẫu nhiên cho biểu đồ
    // const newTemperature = Math.random() * 10 + 20; // Giá trị nhiệt độ ngẫu nhiên từ 20 đến 30
    // const newHumidity = Math.random() * 10 + 60; // Giá trị độ ẩm ngẫu nhiên từ 60 đến 70
    const newTemperature = parseFloat(temp); // Giá trị nhiệt độ ngẫu nhiên từ 20 đến 30
    const newHumidity = parseFloat(humi); // Giá trị độ ẩm ngẫu nhiên từ 60 đến 70
    const currentTime = moment().format('HH:mm:ss');

  // Biểu đồ gauge
    temperatureGauge.data.datasets[0].value = newTemperature;
    temperatureGauge2.data.datasets[0].value = newTemperature;
    humidityGauge.data.datasets[0].value = newHumidity;
    humidityGauge2.data.datasets[0].value = newHumidity;
    temperatureGauge.update();
    temperatureGauge2.update();
    humidityGauge.update();
    humidityGauge2.update();
    // Thêm dữ liệu mới vào biểu đồ
    if (realtimeChart1.data.labels.length >= 20) {
      realtimeChart1.data.labels.shift();
      realtimeChart1.data.datasets[0].data.shift();
      realtimeChart1.data.datasets[1].data.shift();
    }

    realtimeChart1.data.labels.push(currentTime);
    realtimeChart1.data.datasets[0].data.push(newTemperature);
    realtimeChart1.data.datasets[1].data.push(newHumidity);

    realtimeChart1.update();
    saveData();
}
    // Xóa dữ liệu
    function clearData() {
    localStorage.removeItem('realtimeChartData1');
    realtimeChart1.data.labels = [];
    realtimeChart1.data.datasets[0].data = [];
    realtimeChart1.data.datasets[1].data = [];
    realtimeChart1.update();

}

// Lắng nghe sự kiện click của nút clearButton
document.getElementById('clearButton').addEventListener('click', clearData);

// Cập nhật biểu đồ mỗi giây
loadData();


// bật tắt dao diện giữa người dùng và hẹn giờ
function toggleDisplay1() {
  var remotetivi = document.getElementById('box2');
  var remotedaikin = document.getElementById('box3');
  remotetivi.style.display = 'none';
  remotedaikin.style.display = 'block';
  document.getElementById("SetTm").style.background = '#33FF33';
  document.getElementById("User").style.background = 'white';
}
function toggleDisplay2() {
  var remotetivi = document.getElementById('box2');
  var remotedaikin = document.getElementById('box3');
  remotetivi.style.display = 'block';
  remotedaikin.style.display = 'none';
  document.getElementById("SetTm").style.background = 'white';
  document.getElementById("User").style.background = '#33FF33';
}

function toggleTimeInputBtn() {
  var timeInputSection = document.getElementById("box-hgio");
  var toggleBtn = document.getElementById("toggleTimeInputBtn");
  if (timeInputSection.style.display === "none" || timeInputSection.style.display === "") {
      timeInputSection.style.display = "block";
      toggleBtn.innerHTML = '<i class="fas fa-minus"></i>';
  } else {
      timeInputSection.style.display = "none";
      toggleBtn.innerHTML = '<i class="fas fa-plus"></i>';
  }
};

let intervalId1 = null;
let intervalId2 = null;
function toggleLight(element) {
    element.style.opacity = element.style.opacity === '1' ? '0' : '1';
}

function client_connect_led1(clientLed1) {
    const valueled1 = parseInt(clientLed1);
    const greenLight1 = document.getElementById('greenLight1');
    if (valueled1 === 0) {
        if (!intervalId1) {
            intervalId1 = setInterval(() => {
                toggleLight(greenLight1);
            }, 1000);
        }
    } else {
        clearInterval(intervalId1);
        intervalId1 = null;
        greenLight1.style.opacity = '1'; 
    }
}
function client_connect_led2(clientLed2) {
    const valueled2 = parseInt(clientLed2);
    const greenLight2 = document.getElementById('greenLight2');
    if (valueled2 === 1) {
        if (!intervalId2) {
            intervalId2 = setInterval(() => {
                toggleLight(greenLight2);
            }, 1000);
        }
    } else {
        clearInterval(intervalId2);
        intervalId2 = null;
        greenLight2.style.opacity = '1'; 
    }
}


// function client_Led1(clientLed1) {
//     if (clientLed1 === '0') {
//         if (!intervalId1) { 
//             intervalId1 = setInterval(() => {
//                 toggleLight(greenLight1);
//             }, 1000);
//         }
//     } else {
//         clearInterval(intervalId1);
//         intervalId1 = null;
//         greenLight1.style.opacity = '1'; 
//     }
// };
// function client_Led2(ClientLed2) {
//     if (ClientLed2 === '1') {
//         if (!intervalId2) { 
//             intervalId2 = setInterval(() => {
//                 toggleLight(greenLight2);
//             }, 1000);
//         }
//     } else {
//         clearInterval(intervalId2);
//         intervalId2 = null;
//         greenLight2.style.opacity = '1'; 
//     }
// };
// function toggleLight(light) {
//     if (light.style.opacity === '1') {
//         light.style.opacity = '0';
//     } else {
//         light.style.opacity = '1';
//     }
// }


function toggleStateSwitch(toggleSwitchId, stateDisplayId, GPIO) {
  const toggleSwitch = document.getElementById(toggleSwitchId);
  const stateDisplay = document.getElementById(stateDisplayId);
  // Cập nhật trạng thái dựa trên trạng thái hiện tại của switch
  if (GPIO === "D3") {
    if (toggleSwitch.checked) {
      stateDisplay.innerHTML = 'State D3: ON';
      const Control_switch =  toggleSwitch + "D3 On";
      sendData(Control_switch);
    } else {
        stateDisplay.innerHTML = 'State D3: OFF';
        const Control_switch =  toggleSwitch + "D3 Off";
        sendData(Control_switch);
    }
  } else if (GPIO === "D4") {
    if (toggleSwitch.checked) {
      stateDisplay.innerHTML = 'State D4: ON';
      const Control_switch =  toggleSwitch + "D4 On";
      sendData(Control_switch);
    } else {
        stateDisplay.innerHTML = 'State D4: OFF';
        const Control_switch =  toggleSwitch + "D4 Off";
        sendData(Control_switch);
    }
  }
}
function handleInput(d1, d2, d3, d4, d5, d6) {
  const toggleSwitch1 = document.getElementById('toggleSwitch1');
  const toggleSwitch2 = document.getElementById('toggleSwitch1');
  const toggleSwitch3 = document.getElementById('toggleSwitch1');
  const toggleSwitch4 = document.getElementById('toggleSwitch1');
  const toggleSwitch5 = document.getElementById('toggleSwitch1');
  const toggleSwitch6 = document.getElementById('toggleSwitch1');
  const stateInput1 = d1;
  const stateInput2 = d2;
  const stateInput3 = d3;
  const stateInput4 = d4;
  const stateInput5 = d5;
  const stateInput6 = d6;

  // Điều khiển switch dựa trên giá trị nhập vào
  if (stateInput1 === 'ON') {
      toggleSwitch.checked = true;
  } else if (stateInput1 === 'OFF') {
      toggleSwitch.checked = false;
  }

  // Cập nhật trạng thái hiển thị
  toggleState();
}


function Send_Data_Time(uniqueId, hourId, minuteId, clientId, controlId) {
  // Lấy dữ liệu từ các thẻ dựa trên ID truyền vào
  var hour = document.getElementById(hourId).value;
  var minute = document.getElementById(minuteId).value;
  var client = document.getElementById(clientId).value;
  var control = document.getElementById(controlId).value;
  // Kiểm tra nếu giờ hoặc phút rỗng, sẽ cảnh báo người dùng
  if (hour === "" || minute === "" || client === "" || control === "") {
      alert("Vui lòng nhập cả giờ, phút, client và control .");
      return;
  }
  
  // Định dạng giờ phút với hai chữ số (01, 02,...)
  hour = ("0" + hour).slice(-2);
  minute = ("0" + minute).slice(-2);
  setTime.push({id: uniqueId, hour: hour, minute: minute, client: client, control: control});
  console.log(setTime);
  sendData(JSON.stringify(setTime));
}
function deleteTime(id) {
  // Tìm và xóa phần tử có id tương ứng khỏi mảng setTime
  setTime = setTime.filter(function(entry) {
      return entry.id !== id;
});

  // Hiển thị mảng setTime sau khi xóa
  console.log("Mảng setTime sau khi xóa:", setTime);
}



    // Tạo thẻ div mới 

function createDiv() {
    var hour = document.getElementById("hour").value;
    var minute = document.getElementById("minute").value;
    var client = document.getElementById("client").value;
    var control = document.getElementById("control").value;   
    if (hour === "" || minute === "" || client === "" || control === "") {
                alert("Vui lòng nhập cả giờ, phút, client và control .");
                return;
            }
    if (divCount >= maxDivs) {
        alert("Đã đạt đến giới hạn tối đa 10 thẻ.");
        return;
    }


    // ID duy nhất cho mỗi div
    const uniqueId = 'par-hgio-' + CountId;
    const hourId = 'hour-' + CountId;
    const minuteId = 'minute-' + CountId;
    const clientId = 'client-' + CountId;
    const controlId = 'control-' + CountId;
// Tạo thẻ div với id duy nhất
const boxHgio = document.createElement('div');
boxHgio.id = uniqueId;
boxHgio.className = 'par-hgio';
// Tạo thẻ div với id 'timeInputSection' và thêm vào 'boxHgio'
const timeInputSection = document.createElement('div');
timeInputSection.className = 'timeInputSection';
boxHgio.appendChild(timeInputSection);

// Tạo nút xóa và gán sự kiện xóa
const deleteButton = document.createElement('button');
deleteButton.className = 'deleteBtn';
deleteButton.innerText = 'X';
deleteButton.onclick = function () {
    deleteTime(uniqueId);
    console.log("id:", uniqueId);
    document.getElementById('box-caidat').removeChild(boxHgio);
    divCount--;
};
boxHgio.appendChild(deleteButton);

// Tạo phần tử div cho giờ
const hourDiv = document.createElement('div');
const hourLabel = document.createElement('label');
hourLabel.setAttribute('for', 'hour');
hourLabel.innerText = 'Giờ:';
const hourInput = document.createElement('input');
hourInput.type = 'number';
hourInput.id = hourId;
hourInput.name = 'hour';
hourInput.min = '0';
hourInput.max = '23';
hourInput.value = hour;
hourInput.readOnly = true;
hourDiv.appendChild(hourLabel);
hourDiv.appendChild(hourInput);

// Tạo phần tử div cho phút
const minuteDiv = document.createElement('div');
const minuteLabel = document.createElement('label');
minuteLabel.setAttribute('for', 'minute');
minuteLabel.innerText = 'Phút:';
const minuteInput = document.createElement('input');
minuteInput.type = 'number';
minuteInput.id = minuteId;
minuteInput.name = 'minute';
minuteInput.min = '0';
minuteInput.max = '59';
minuteInput.value = minute;
minuteInput.readOnly = true;
minuteDiv.appendChild(minuteLabel);
minuteDiv.appendChild(minuteInput);

// Tạo phần tử div cho client
const clientDiv = document.createElement('div');
const clientLabel = document.createElement('label');
clientLabel.setAttribute('for', 'client');
clientLabel.innerText = 'Client:';
const clientInput = document.createElement('input');
clientInput.type = 'number';
clientInput.id = clientId;
clientInput.name = 'client';
clientInput.min = '0';
clientInput.max = '255';
clientInput.value = client;
clientInput.readOnly = true;
clientDiv.appendChild(clientLabel);
clientDiv.appendChild(clientInput);

// Tạo phần tử div cho control
const controlDiv = document.createElement('div');
const controlLabel = document.createElement('label');
controlLabel.setAttribute('for', 'control');
controlLabel.innerText = 'Control:';
const controlInput = document.createElement('input');
controlInput.type = 'text';
controlInput.id = controlId;
controlInput.name = 'control';
controlInput.value = control
controlInput.readOnly = true;
controlDiv.appendChild(controlLabel);
controlDiv.appendChild(controlInput);

// Tạo nút submit và gán sự kiện chỉnh sửa/lưu
const submitButton = document.createElement('button');
submitButton.id = 'submitTimeBtn-' + CountId;
submitButton.className = 'submitTimeBtn';
submitButton.innerText = 'Chỉnh sửa';

   // Lưu trữ ID của các thẻ input trong thuộc tính `data-*` của nút
submitButton.dataset.uniqueId = uniqueId;
submitButton.dataset.hourId = hourId;
submitButton.dataset.minuteId = minuteId;
submitButton.dataset.clientId = clientId;
submitButton.dataset.controlId = controlId;
submitButton.onclick = function () {

    if (isEditable) {
        // Cho phép chỉnh sửa các input
        hourInput.readOnly = false;
        minuteInput.readOnly = false;
        clientInput.readOnly = false;
        controlInput.readOnly = false;
        submitButton.innerText = 'Lưu'; // Đổi text của nút thành "Lưu"
        isEditable = false; // Chuyển trạng thái
    } else {
        // Khóa chỉnh sửa các input
        hourInput.readOnly = true;
        minuteInput.readOnly = true;
        clientInput.readOnly = true;
        controlInput.readOnly = true;
        submitButton.innerText = 'Chỉnh sửa'; // Đổi text của nút thành "Chỉnh sửa"
        isEditable = true; // Chuyển trạng thái
        const uniqueId = submitButton.dataset.uniqueId;
        const hourId = submitButton.dataset.hourId;
        const minuteId = submitButton.dataset.minuteId;
        const clientId = submitButton.dataset.clientId;
        const controlId = submitButton.dataset.controlId;
        // Xóa dữ liệu
        deleteTime(uniqueId);
        // Gửi dữ liệu đến hàm Send_Data_Time
        Send_Data_Time(uniqueId, hourId, minuteId, clientId, controlId);
    }
};

// Thêm tất cả các phần tử con vào 'timeInputSection'
timeInputSection.appendChild(hourDiv);
timeInputSection.appendChild(minuteDiv);
timeInputSection.appendChild(clientDiv);
timeInputSection.appendChild(controlDiv);
timeInputSection.appendChild(submitButton);

// Thêm 'box-hgio' vào container
document.getElementById('box-caidat').appendChild(boxHgio);
divCount++; // Tăng bộ đếm thẻ để tạo ID duy nhất
CountId++;
toggleTimeInputBtn();
Send_Data_Time(uniqueId, "hour", "minute", "client", "control");
}

  var toggleBtn = document.getElementById("toggleTimeInputBtn");
  var timeInputSection = document.getElementById("box-hgio");

  toggleBtn.addEventListener("click", function(event) {
      // Ngăn chặn sự kiện click này lan đến document
      event.stopPropagation();
      
  });

  // Đóng phần hiển thị khi nhấn vào bất kỳ đâu ngoài nút và phần hiển thị
  document.addEventListener("click", function(event) {
      if (!timeInputSection.contains(event.target) && !toggleBtn.contains(event.target)) {
          timeInputSection.style.display = "none";
          toggleBtn.innerHTML = '<i class="fas fa-plus"></i>';
      }
  });

  // Ngăn chặn việc đóng khi nhấn vào phần hiển thị
  timeInputSection.addEventListener("click", function(event) {
      event.stopPropagation();
  });
      </script>
</body>
</html>
)=====";