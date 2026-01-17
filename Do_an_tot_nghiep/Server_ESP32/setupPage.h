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
            background-color: #EEEEEE;
          }
          body {
            font-family: Arial, sans-serif;
            display: flex;
            flex-direction: column;
            align-items: center;
          }


        /*  BOX 3*/
        

        /*  */
          header {
            height: 80px; /* Chiều cao header */
            background-color: white;
            display: flex;
            align-items: center;
            padding: 0 20px;
            width: 100%;
            border-radius: 30px;
          }
          header img {
            height: 100%; /* Hình ảnh ngang bằng header */
            width: auto;
            margin-left: 0;
            border-radius: 30px;
          }
          h1 {
            margin-left: 460px;
          }
          .grid-container {
            display: grid;
            grid-template-columns: repeat(3, 1fr);
            grid-template-rows: repeat(3, 1fr);
            gap: 10px;
            width: 100%;
            height: 300px;
            margin-top: 20px;
        }
        .grid-item {
            background-color: white;
            display: flex;
            font-size: 15px;
            border-radius: 5px;
        }
        #datetime #voltage #lux #humi #temp #tempG #perf #client1 #client2{
            margin-top: 5px;
            font-size: 20px;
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
          /* width: 500px;
          height: 500px; */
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
      </style>
      <meta name="viewport" content="width=device-width,user-scalable=0" charset="UTF-8">
  </head>
  <body onload="javascript:init()">
    <!-- BOX3 -->

    <!--  -->
      <header>
        <img src="ute.jpg" alt="Logo">
        <h1>
          <p>MÔ HÌNH THỦY CANH NHÀ KÍNH</p>
        </h1>
      </header>
      <div class="grid-container">
        <div class="grid-item">
          <span style="font-size: 50px;">🌡️</span>
          <div><p>Nhiệt độ không khí:</p><p id="temp"></p></div>
        </div>
        <div class="grid-item">
          <span style="font-size: 50px;">💧</span>
          <div><p>Độ ẩm không khí:</p><p id="humi"></p></div>
        </div>
        <div class="grid-item">
          <span style="font-size: 50px;">🔆</span>
          <div><p>Ánh sáng:</p><p id="lux"></p></div>
        </div>
        <div class="grid-item">
          <span style="font-size: 50px;">🌡️</span>
          <div><p>Nhiệt độ nước:</p><p id="tempG"></p></div>
        </div>
        <div class="grid-item">
          <span style="font-size: 50px;">🚰</span>
          <div><p>Lưu lượng nước:</p><p id="perf"></p></div>
        </div>
        <div class="grid-item">
          <span style="font-size: 50px;">⚡</span>
          <div><p>Điện áp:</p><p id="voltage"></p></div>
        </div>
        <div class="grid-item">
          <span style="font-size: 50px;">🛜</span>
          <div><p>Trạng thái Client1:</p><p id="client1"></p></div>
        </div>
        <div class="grid-item">
          <span style="font-size: 50px;">🛜</span>
          <div><p>Trạng thái Client2:</p><p id="client2"></p></div>
        </div>
        <div class="grid-item">
          <span style="font-size: 50px;">🕒</span>
          <div><p>Thời gian hiện tại:</p><p id="datetime"></p></div>
        </div>
      </div>
      <section>
      
        <div class="box-two-client">
          <div class="khoi giamsat" id="box-client-1">
            <h2>
              <p>Client1</p>
            </h2>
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
                  <label for="toggleSwitch1" class="switch">
                    <input type="checkbox" id="toggleSwitch1" onclick="toggleStateSwitch('toggleSwitch1', 'stateDisplay1', 'D3')">
                    <span class="slider round"></span>
                  </label>              
                  <div id="stateDisplay1" class="stateDisplay">State D3: OFF</div>
                </div>
                <div class="white-box">
                  <label for="toggleSwitch2" class="switch">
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
                  <label for="toggleSwitch3" class="switch">
                    <input type="checkbox" id="toggleSwitch3" onclick="toggleStateSwitch('toggleSwitch3', 'stateDisplay3', 'D3')">
                    <span class="slider round"></span>
                  </label>
                  <div id="stateDisplay3" class="stateDisplay">State D3: OFF</div>
                </div>
                <div class="white-box">
                  <label for="toggleSwitch4" class="switch">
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
    var temp, humi, tempG, lux, perf;
    JSONobj = JSON.parse(event.data);   //Tách dữ liệu json
    temp = JSONobj.Temp;
    humi = JSONobj.Humi;
    tempG = JSONobj.TempG;
    lux = JSONobj.Lux;
    perf = JSONobj.Perf;
    document.getElementById("temp").innerHTML = JSON.Temp;
    document.getElementById("humi").innerHTML = JSON.Humi;
    document.getElementById("tempG").innerHTML = JSON.TempG;
    document.getElementById("lux").innerHTML = JSON.Lux;
    document.getElementById("perf").innerHTML = JSON.Perf;
    document.getElementById("nhietdo").innerHTML = JSONobj.Temp;
    document.getElementById("doam").innerHTML = JSONobj.Humi;
    document.getElementById("nhietdo2").innerHTML = JSONobj.Temp;
    document.getElementById("doam2").innerHTML = JSONobj.Humi;
    updateChart(temp, humi)
  }
}
//-----------Gửi dữ liệu lên Server-------------------
function sendData(data){
  Socket.send(data);
}

function updateTime() {
  const now = new Date();
  const hours = now.getHours().toString().padStart(2, '0');
  const minutes = now.getMinutes().toString().padStart(2, '0');
  const seconds = now.getSeconds().toString().padStart(2, '0');
  
  const day = now.getDate().toString().padStart(2, '0');
  const month = (now.getMonth() + 1).toString().padStart(2, '0');
  const year = now.getFullYear();
  
  document.getElementById('datetime').textContent = `${hours}:${minutes}:${seconds} - ${day}/${month}/${year}`;
}
function updateVoltage() {
  const voltage = (Math.random() * (5.3 - 4.7) + 4.7).toFixed(2);
  document.getElementById('voltage').textContent = `${voltage} V`;
}
        setInterval(updateTime, 1000);
        setInterval(updateVoltage, 3000);
        updateTime();
        updateVoltage();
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
            data: [100.00],
            value: 30.00,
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
}
// Hàm truyền biến dữ liệu cho gauge, biểu đồ
function updateChart(temp, humi) {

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


function toggleStateSwitch(toggleSwitchId, stateDisplayId, GPIO) {
  const toggleSwitch = document.getElementById(toggleSwitchId);
  const stateDisplay = document.getElementById(stateDisplayId);
  const toggleSwitchIdStr = String(toggleSwitchId);
  const gpio = String(GPIO);
  // Cập nhật trạng thái dựa trên trạng thái hiện tại của switch
    if (toggleSwitch.checked) {
        stateDisplay.innerHTML = `State ${gpio}: ON`;
      const Control_switch =  toggleSwitchIdStr + ` ${gpio}: On`;
      sendData(Control_switch);
    } else {
        stateDisplay.innerHTML = `State ${gpio}: OFF`;
        const Control_switch =  toggleSwitchIdStr + ` ${gpio}: Off`;
        sendData(Control_switch);
    }
//     if (toggleSwitch.checked) {
//       stateDisplay.innerHTML = 'State D4: ON';
//       const Control_switch =  toggleSwitch + "D4 On";
//       sendData(Control_switch);
//     } else {
//         stateDisplay.innerHTML = 'State D4: OFF';
//         const Control_switch =  toggleSwitch + "D4 Off";
//         sendData(Control_switch);
//     }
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
  toggleStateSwitch();
}



      </script>
</body>
</html>
)=====";