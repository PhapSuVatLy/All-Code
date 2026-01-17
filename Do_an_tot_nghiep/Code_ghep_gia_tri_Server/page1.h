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
    <!-- bieu do gauge nhiet do, do am ,... -->
      <script src="https://cdn.jsdelivr.net/npm/gaugeJS/dist/gauge.min.js"></script>
      <script src="https://d3js.org/d3.v6.min.js"></script>
      <script src="https://cdn.jsdelivr.net/npm/raphael@2.3.0/raphael.min.js"></script>
      <script src="https://cdn.jsdelivr.net/npm/justgage@1.4.0/justgage.min.js"></script>
      <script src="https://d3js.org/d3.v4.min.js"></script>
      <script src="https://cdn.jsdelivr.net/gh/bernii/gauge.js/dist/gauge.min.js"></script>
      <style>
          body,html {
            background-color: #EEEEEE;
          }
          body {
            font-family: Arial, sans-serif;
            display: flex;
            flex-direction: column;
            align-items: center;
            overflow-x: hidden;
          }


        /*  BOX 3*/
        

        /*  */
          header {
            height: 80px; /* Chiều cao header */
            background-color: white;
            display: flex;
            align-items: center;
            padding: 0 20px;
            width: 80%;
            border-radius: 30px;
            box-shadow: 0px 4px 10px rgba(0, 0, 0, 0.2);
          }
          header img {
            height: 100%; /* Hình ảnh ngang bằng header */
            width: auto;
            margin-left: 0;
            border-radius: 30px;
          }
          h1 {
            margin-left: 280px;
          }

          .grid-container {
            display: grid;
            grid-template-columns: repeat(4, 1fr);
            grid-template-rows: repeat(4, 1fr);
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
            box-shadow: 0px 4px 10px rgba(0, 0, 0, 0.2);
        }
        #datetime #voltage #lux #humi #temp #tempG #perf #client1 #client2{
            margin-top: 5px;
            font-size: 20px;
        }
        .circle-button {
      width: 40px;
      height: 40px;
      border-radius: 50%;
      background-color: #4CAF50;
      border: none;
      cursor: pointer;
      box-shadow: 0 4px #2d6c32;
      transition: all 0.2s ease;
      user-select: none;
    }

    .circle-button.off {
      background-color: #f44336;
      box-shadow: 0 4px #aa2e25;
    }

    .circle-button:active {
      transform: translateY(3px);
      box-shadow: 0 1px rgba(0, 0, 0, 0.3);
    }

    .label-text {
      font-size: 18px;
      margin-bottom: 15px;
      font-weight: bold;
    }
        .GaugeClient {
          text-align: center;
          margin-top: 20px;
          width: 100%;
          height: 350px;
          background-color: white;
          border-radius: 10px;
          box-shadow: 0px 4px 10px rgba(0, 0, 0, 0.2);
        }
        .manygauge {
          display: flex;
          margin-top: -50px;
        }
        .gauge {
          width: 25%;
          height: 100%;
        }
        #humiGauge {
          margin-top: -90px;
        }
        .texthumi {
          margin-top: -10px;
        }
        #gaugelux {
          width: 350px;
          height: 250px;
          margin-top: 15px;
        }
        .water {
          margin-top: 32px;
        }
        #gaugeph {
          width: 350px;
          height: 250px;
          margin-top: 15px;
        }
        .switchbox {
          background-color: gainsboro; /* Màu trắng cho hộp */
            border-radius: 8px;
            box-shadow: 0px 4px 8px rgba(0, 0, 0, 0.1); /* Hiệu ứng bóng mờ */
            text-align: center;
            width: 160px;
            height: 115px;
            margin-top: 50px;
            margin-left: 10px;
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
            margin-top: 10px;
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
        .grid-chart {
          background-color: #EEEEEE;
      display: grid;
      grid-template-columns: 1fr 1fr; /* 2 cột bằng nhau */
      gap: 10px;
      padding: 20px;
    }

    .grid-chart {
      background-color: #EEEEEE;
      margin-top: 10px;
      padding: 20px;
      text-align: center;
      font-family: Arial, sans-serif;
    }

    .grid-chart h4 {
      margin-bottom: 10px;
      font-size: 18px;
      color: #333;
    }

    .grid-chart p {
      font-size: 22px;
      font-weight: bold;
      color: #007BFF;
    }
        .boxchartrealtime {
          margin: 10px;
          background-color: white;
          border-radius: 10px;
          height: 400px;
          width: 700px;
          box-shadow: 0px 4px 10px rgba(0, 0, 0, 0.2);
        }
        .chart-container {
            height: 500px;
            width: 600px;
            margin: auto;
            padding: 20px;
            display: flex;
        }
        h3 {
          text-align: center;
        }
      </style>
      <meta name="viewport" content="width=device-width,user-scalable=0" charset="UTF-8">
  </head>
  <body onload="javascript:init()">
    <!-- BOX3 -->

    <!--  -->
      <header>
        <img src="https://reviewedu.net/wp-content/uploads/2021/08/dai-hoc-su-pham-ky-thuat-da-nang-ute-1.jpg" alt = "Logo">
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
          <span style="font-size: 50px;">🗓️</span>
          <div><p>Thời gian đã trồng Client1: 24/30</p><p id="new1"></p></div>
        </div>
        <div class="grid-item">
          <span style="font-size: 50px;">🗓️</span>
          <div><p>Thời gian đã trồng Client2: 17/40</p><p id="new2"></p></div>
        </div>
        <div class="grid-item">
          <span style="font-size: 50px;">🧪</span>
          <div><p>Nồng độ PH:</p><p id="Phvalue"></p></div>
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
      <div class="GaugeClient">
        <h2>CLIENT1
                <div class="label-text" id="statusText1">Chế độ Auto Client1: TẮT</div>
                <button id="autoButton1" class="circle-button off" onclick="StateAuto1()"></button>
        </h2>
        <div class="manygauge">
          <div class="gauge temperature">
            <h3>Temperature (°C)</h3>
            <div>
                <canvas id="gauge"></canvas>
            </div>
            <div id="temperature-label">🌡️ Nhiệt độ: <span id="temp-value">30</span>°C</div>
          </div>
          <div class="gauge humi">
            <h3>Humidity (%)</h3>
            <div class="container">
              <div class="gauge-chart">
                  <svg id="humiGauge" width="350" height="250"></svg>
              </div>
              <div class="texthumi"> 💧<span id="humidityValueText"></span></div>
            </div>
          </div>
          <div class="gauge lux">
            <div id="gaugelux"></div>
          </div>
          <div class="gauge switchbox">
            <label for="toggleSwitch1" class="switch">
              <input type="checkbox" id="toggleSwitch1" onclick="toggleStateSwitch('toggleSwitch1', 'stateDisplay1', 'D3')">
              <span class="slider round"></span>
            </label>
            <div id="stateDisplay1" class="stateDisplay">Quạt: OFF</div>
          </div>
          <div class="gauge switchbox">
            <label for="toggleSwitch2" class="switch">
              <input type="checkbox" id="toggleSwitch2" onclick="toggleStateSwitch('toggleSwitch2', 'stateDisplay2', 'D4')">
              <span class="slider round"></span>
            </label>
            <div id="stateDisplay2" class="stateDisplay">Đèn: OFF</div>
          </div>
        </div>
      </div>
      <div class="GaugeClient">
        <h2>CLIENT2  
            <div class="label-text" id="statusText2">Chế độ Auto Client2: TẮT</div>
            <button id="autoButton2" class="circle-button off" onclick="StateAuto2()"></button>
        </h2>
        <div class="manygauge">
          <div class="gauge temperature">
            <h3>Temperature (°C)</h3>
            <div>
                <canvas id="gaugetempG"></canvas>
            </div>
            <div>🌡️ Nhiệt độ nước: <span id="tempG-value">30</span>°C</div>
          </div>
          <div class="gauge water">
            <canvas id="waterGauge" width="180" height="180"></canvas>
            <div id="waterLevelText">60%</div>
          </div>
          <div class = "gauge ph">
            <div class="gauge-container">
                <div id="gaugeph"></div>
            </div>
          </div>

          <div class="gauge switchbox">
            <label for="toggleSwitch3" class="switch">
              <input type="checkbox" id="toggleSwitch3" onclick="toggleStateSwitch('toggleSwitch3', 'stateDisplay3', 'D3')">
              <span class="slider round"></span>
            </label>
            <div id="stateDisplay3" class="stateDisplay">Bơm1: OFF</div>
          </div>
          <div class="gauge switchbox">
            <label for="toggleSwitch4" class="switch">
              <input type="checkbox" id="toggleSwitch4" onclick="toggleStateSwitch('toggleSwitch4', 'stateDisplay4', 'D4')">
              <span class="slider round"></span>
            </label>
            <div id="stateDisplay4" class="stateDisplay">Bơm2: OFF</div>
          </div>
        </div>
      </div>
      <div class="grid-chart">
        <div class="grid-chart">
          <div class="boxchartrealtime">
            <h3>Biểu đồ nhiệt độ thời gian thực</h3>
            <div class="chart-container">
              <canvas class="chartrealtime" id="tempChart"></canvas>
            </div>
          </div>
        </div>
        <div class="grid-chart">
          <div class="boxchartrealtime">
            <h3>Biểu đồ nhiệt độ thời gian thực</h3>
            <div class="chart-container">
              <canvas class="chartrealtime" id="humidityLineChart"></canvas>
            </div>
          </div>
        </div>
        <div class="grid-chart">
          <div class="boxchartrealtime">
            <h3>Biểu đồ độ ẩm thời gian thực</h3>
            <div class="chart-container">
              <canvas class="chartrealtime" id="luxChart"></canvas>
            </div>
          </div>
        </div>
        <div class="grid-chart">
          <div class="boxchartrealtime">
            <h3>Biểu đồ nhiệt độ đất thời gian thực</h3>
            <div class="chart-container">
              <canvas class="chartrealtime" id="tempGChart"></canvas>
            </div>
          </div>
        </div>
        <div class="grid-chart">
          <div class="boxchartrealtime">
            <h3>Biểu đồ lưu lượng thời gian thực</h3>
            <div class="chart-container">
              <canvas class="chartrealtime" id="timeChart"></canvas>
            </div>
          </div>
        </div>
        <div class="grid-chart">
          <div class="boxchartrealtime">
            <h3>Biểu đồ nồng độ pH</h3>
            <div class="chart-container">
                <canvas id="phChart"></canvas>
            </div>
          </div>
        </div>
      </div>
      <!-- <div class="boxchartrealtime">
        <h3>Biểu đồ nhiệt độ thời gian thực</h3>
        <div class="chart-container">
          <canvas class="chartrealtime" id="tempChart"></canvas>
        </div>
      </div>
      <div class="boxchartrealtime">
        <h3>Biểu đồ độ ẩm thời gian thực</h3>
        <div class="chart-container">
          <canvas class="chartrealtime" id="humidityLineChart"></canvas>
        </div>
      </div> -->
      <!-- <div class="boxchartrealtime">
        <h3>Biểu đồ ánh sáng thời gian thực</h3>
        <div class="chart-container">
          <canvas class="chartrealtime" id="luxChart"></canvas>
        </div>
      </div> -->
        <!-- <div class="boxchartrealtime">
          <h3>Biểu đồ nhiệt độ đất thời gian thực</h3>
          <div class="chart-container">
            <canvas class="chartrealtime" id="tempGChart"></canvas>
          </div>
        </div> -->
        <!-- <div class="boxchartrealtime">
          <h3>Biểu đồ lưu lượng thời gian thực</h3>
          <div class="chart-container">
            <canvas class="chartrealtime" id="timeChart"></canvas>
          </div>
        </div> -->
        <!-- <div class="boxchartrealtime">
          <h3>Biểu đồ nồng độ pH</h3>
          <div class="chart-container">
              <canvas id="phChart"></canvas>
          </div>
        </div> -->
      <script>
let divCount = 0;
const maxDivs = 10;
let CountId = 0;
let isEditable = true;
let setTime = [];
let isOn1 = false;
let isOn2 = false;

window.onload = function(){
  init();
}
var Socket;      //Khai báo biến Socket
function init(){
  //Khởi tạo websocket
  Socket = new WebSocket('ws://' + window.location.hostname + ':81/');
  //Nhận broadcase từ server
  Socket.onmessage = function(event){
    var temp, humi, tempG, lux, perf, client_1, client_2, isState1On, isState2On, isState3On, isState4On;
    JSONobj = JSON.parse(event.data);   //Tách dữ liệu json
if ('Temp' in JSONobj && JSONobj.Temp != null) {
    temp = JSONobj.Temp;
    document.getElementById("temp").innerHTML = JSONobj.Temp;
    updateTemperature(parseFloat(temp));
}
if ('Humi' in JSONobj && JSONobj.Humi != null) {
    humi = JSONobj.Humi;
    document.getElementById("humi").innerHTML = JSONobj.Humi;
    randomUpdate(parseFloat(humi));
}
if ('TempG' in JSONobj && JSONobj.TempG != null) {
    tempG = JSONobj.TempG;
    document.getElementById("tempG").innerHTML = JSONobj.TempG;
    updateTempGerature(parseFloat(tempG));
}
if ('Lux' in JSONobj && JSONobj.Lux != null) {
    lux = JSONobj.Lux;
    document.getElementById("lux").innerHTML = JSONobj.Lux;
    updateLux(parseInt(lux));
}
if ('Perf' in JSONobj && JSONobj.Perf != null) {
    perf = JSONobj.Perf;
    document.getElementById("perf").innerHTML = JSONobj.Perf;
    updateWaterLevel(parseInt(perf));
}
if ('ClienT1' in JSONobj && JSONobj.ClienT1 != null) {
    Client_1 = JSONobj.ClienT1;
    document.getElementById("client1").innerHTML = JSONobj.ClienT1;
}
if ('ClienT2' in JSONobj && JSONobj.ClienT2 != null) {
  Client_2 = JSONobj.ClienT2;
  document.getElementById("client2").innerHTML = JSONobj.ClienT2;
}
if ('isState1On' in JSONobj && JSONobj.isState1On != null) {
    isState1On = JSONobj.isState1On;
    const toggle = document.getElementById("toggleSwitch1");

    // Cập nhật trạng thái nếu khác
  if (toggle.checked !== isState1On) {
      toggle.checked = isState1On;
      changeSwitch("toggleSwitch1", "stateDisplay1", "D3");
    }
  }
if ('isState2On' in JSONobj && JSONobj.isState2On != null) {
    isState2On = JSONobj.isState2On;
    const toggle = document.getElementById("toggleSwitch2");

    // Cập nhật trạng thái nếu khác
  if (toggle.checked !== isState2On) {
      toggle.checked = isState2On;
      changeSwitch("toggleSwitch2", "stateDisplay2", "D4");
    }
  }
if ('isState3On' in JSONobj && JSONobj.isState3On != null) {
    isState3On = JSONobj.isState3On;
    const toggle = document.getElementById("toggleSwitch3");

    // Cập nhật trạng thái nếu khác
  if (toggle.checked !== isState3On) {
      toggle.checked = isState3On;
      changeSwitch("toggleSwitch3", "stateDisplay3", "D3");
    }
  }
if ('isState4On' in JSONobj && JSONobj.isState4On != null) {
    isState4On = JSONobj.isState4On;
    const toggle = document.getElementById("toggleSwitch4");

    // Cập nhật trạng thái nếu khác
  if (toggle.checked !== isState4On) {
      toggle.checked = isState4On;
      changeSwitch("toggleSwitch4", "stateDisplay4", "D4");
    }
  }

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

//biểu đồ nhiệt độ
var opts = {
            angle: 0, 
            lineWidth: 0.2, 
            radiusScale: 1, 
            pointer: {
                length: 0.6, 
                strokeWidth: 0.035, 
                color: '#000000' 
            },
            limitMax: false,     
            limitMin: false,     
            colorStart: '#ff0000',   
            colorStop: '#ff0000',    
            strokeColor: '#E0E0E0',  
            generateGradient: true,
            highDpiSupport: true,
            decimals: 2,
            staticZones: [
                {strokeStyle: "#6600FF", min: 0, max: 20},  
                {strokeStyle: "#00ff00", min: 20, max: 40},
                {strokeStyle: "#ffcc00", min: 40, max: 50},
                {strokeStyle: "#ff0000", min: 50, max: 100}   
            ],
        };

        var target = document.getElementById('gauge'); 
        var gauge = new Gauge(target).setOptions(opts);
        gauge.maxValue = 100; 
        gauge.setMinValue(0);  
        gauge.animationSpeed = 32; 
        gauge.set(30); 

// Biểu đồ nhiệt độ thời gian thực
var ctx = document.getElementById('tempChart').getContext('2d');
        var tempChart = new Chart(ctx, {
            type: 'line',
            data: {
                labels: [],
                datasets: [{
                    label: 'Nhiệt độ (°C)',
                    borderColor: 'red',
                    backgroundColor: 'rgba(255, 0, 0, 0.2)',
                    data: [],
                    fill: true,
                }]
            },
            options: {
                responsive: true,
                scales: {
                    x: { title: { display: true, text: 'Thời gian (HH:mm:ss)' } },
                    y: { title: { display: true, text: 'Nhiệt độ (°C)' }, min: 0, max: 50 }
                }
            }
        });

        function updateTemperature(Temp) {
            let temper = parseFloat(Temp);
            gauge.set(temper);
            document.getElementById("temp-value").innerText = temper;
            
            // Lấy thời gian hiện tại
            var currentTime = new Date();
            var hours = currentTime.getHours().toString().padStart(2, '0');
            var minutes = currentTime.getMinutes().toString().padStart(2, '0');
            var seconds = currentTime.getSeconds().toString().padStart(2, '0');
            var formattedTime = hours + ":" + minutes + ":" + seconds;

            // Cập nhật trục X với thời gian thực
            if (tempChart.data.labels.length > 20) {
                tempChart.data.labels.shift();
                tempChart.data.datasets[0].data.shift();
            }
            tempChart.data.labels.push(formattedTime);
            tempChart.data.datasets[0].data.push(temper);
            tempChart.update();
        }

  //biểu đồ độ ẩm gauge
  const width = 350, height = 250, radius = 120;
        const svg = d3.select("#humiGauge")
                      .append("g")
                      .attr("transform", `translate(${width / 2}, ${height * 0.9})`);
        
        const humidityColors = ["#ff0000", "#ff8000", "#00ff00", "#0080ff", "#8000ff"];
        const humidityRanges = [0, 20, 40, 60, 80, 100];
        
        const arc = d3.arc()
                      .innerRadius(70)
                      .outerRadius(radius)
                      .startAngle(d => d.startAngle)
                      .endAngle(d => d.endAngle);
        
        const data = humidityRanges.slice(1).map((end, i) => ({
            startAngle: (humidityRanges[i] / 100) * Math.PI - Math.PI / 2,
            endAngle: (end / 100) * Math.PI - Math.PI / 2,
            color: humidityColors[i]
        }));
        
        svg.selectAll(".arc")
            .data(data)
            .enter()
            .append("path")
            .attr("class", "arc")
            .attr("d", arc)
            .attr("fill", d => d.color);
        
        const needle = svg.append("line")
                          .attr("x1", 0)
                          .attr("y1", 0)
                          .attr("x2", 0)
                          .attr("y2", -radius + 20)
                          .attr("stroke", "black")
                          .attr("stroke-width", 3);
        
        function updateHumidityLevel(humidityValue) {
            const angle = (humidityValue / 100) * Math.PI - Math.PI / 2;
            document.getElementById("humidityValueText").innerText = "Độ Ẩm: " + humidityValue.toFixed(1) + "%";
            
            needle.transition()
                  .duration(1000)
                  .attr("transform", `rotate(${(angle * 180) / Math.PI})`);
        }

        // Khởi tạo biểu đồ thời gian thực với Chart.js
        const lineChartCtx = document.getElementById('humidityLineChart').getContext('2d');
        const humidityChart = new Chart(lineChartCtx, {
            type: 'line',
            data: {
                labels: [],
                datasets: [{
                    label: 'Độ ẩm (%)',
                    data: [],
                    borderColor: '#0080ff',
                    backgroundColor: 'rgba(0, 128, 255, 0.1)',
                    borderWidth: 2,
                    fill: true,
                    tension: 0.1
                }]
            },
            options: {
                responsive: true,
                scales: {
                    x: {
                        title: {
                            display: true,
                            text: 'Thời gian'
                        },
                        grid: {
                            color: 'rgba(0, 0, 0, 0.1)'
                        }
                    },
                    y: {
                        title: {
                            display: true,
                            text: 'Độ ẩm (%)'
                        },
                        min: 0,
                        max: 100,
                        grid: {
                            color: 'rgba(0, 0, 0, 0.1)'
                        }
                    }
                },
                animation: {
                    duration: 0
                }
            }
        });

        function updateLineChart(humidityValue) {
            const now = new Date();
            const hours = now.getHours().toString().padStart(2, '0');
            const minutes = now.getMinutes().toString().padStart(2, '0');
            const seconds = now.getSeconds().toString().padStart(2, '0');
            const formattedTime = hours + ":" + minutes + ":" + seconds;
            
            // Giới hạn số điểm trong biểu đồ (30 điểm)
            if (humidityChart.data.labels.length > 30) {
                humidityChart.data.labels.shift();
                humidityChart.data.datasets[0].data.shift();
            }
            
            humidityChart.data.labels.push(formattedTime);
            humidityChart.data.datasets[0].data.push(humidityValue);
            humidityChart.update();
        }

        function randomUpdate(Humi) {
            let Humidt = parseFloat(Humi);
            updateHumidityLevel(Humidt);
            updateLineChart(Humidt);
        }


        // biểu đồ ánh sáng
            var gaugelux = new JustGage({
                id: "gaugelux",
                value: 300,  // Giá trị ban đầu
                min: 0,
                max: 1000,  // Giới hạn Lux
                title: "Lux",
                label: "ánh sáng",
                decimals: 2,
                levelColors: ["#00ff00", "#ffcc00", "#ff0000"], // Xanh - Vàng - Đỏ
                gaugeWidthScale: 0.6
            });

 // Biểu đồ Bar
 var ctx = document.getElementById('luxChart').getContext('2d');
            var luxChart = new Chart(ctx, {
                type: 'bar',
                data: {
                    labels: [],
                    datasets: [{
                        label: 'Độ Lux',
                        backgroundColor: 'rgba(0, 0, 255, 0.5)',
                        borderColor: 'blue',
                        borderWidth: 1,
                        data: []
                    }]
                },
                options: {
                    responsive: true,
                    scales: {
                        x: { title: { display: true, text: 'Thời gian' } },
                        y: { title: { display: true, text: 'Độ Lux' }, min: 0, max: 500 }
                    }
                }
            });

            function updateLux(lux) {
                let newLux = parseFloat(lux);
                gaugelux.refresh(newLux);
                
                let currentTime = new Date().toLocaleTimeString(); // Lấy thời gian hiện tại
                
                if (luxChart.data.labels.length > 20) {
                    luxChart.data.labels.shift();
                    luxChart.data.datasets[0].data.shift();
                }
                luxChart.data.labels.push(currentTime);
                luxChart.data.datasets[0].data.push(newLux);
                luxChart.update();
            }

// biểu đồ gauge nhiệt độ đất
var opts = {
            angle: 0, 
            lineWidth: 0.2, 
            radiusScale: 1, 
            pointer: {
                length: 0.6, 
                strokeWidth: 0.035, 
                color: '#000000' 
            },
            limitMax: false,     
            limitMin: false,     
            colorStart: '#ff0000',   
            colorStop: '#ff0000',    
            strokeColor: '#E0E0E0',  
            generateGradient: true,
            highDpiSupport: true,
            decimals: 2,
            staticZones: [
                {strokeStyle: "#0099FF", min: 0, max: 15},
                {strokeStyle: "#FFCC33", min: 15, max: 18},
                {strokeStyle: "#00ff00", min: 18, max: 22},
                {strokeStyle: "#FFCC33", min: 22, max: 25},
                {strokeStyle: "#EE0000", min: 25, max: 40}
            ],
        };
               // Biểu đồ nhiệt độ thời gian thực
               var ctx = document.getElementById('tempGChart').getContext('2d');
        var tempGChart = new Chart(ctx, {
            type: 'line',
            data: {
                labels: [],
                datasets: [{
                    label: 'Nhiệt độ (°C)',
                    borderColor: 'red',
                    backgroundColor: 'rgba(255, 0, 0, 0.2)',
                    data: [],
                    fill: true,
                }]
            },
            options: {
                responsive: true,
                scales: {
                    x: { title: { display: true, text: 'Thời gian (HH:mm:ss)' } },
                    y: { title: { display: true, text: 'Nhiệt độ (°C)' }, min: 0, max: 50 }
                }
            }
        });

        var targettempG = document.getElementById('gaugetempG'); 
        var gaugetempG = new Gauge(targettempG).setOptions(opts);
        gaugetempG.maxValue = 40; 
        gaugetempG.setMinValue(0);  
        gaugetempG.animationSpeed = 32; 
        gaugetempG.set(30); 
        function updateTempGerature(tempgr) {
            let newTempG = parseFloat(tempgr);
            gauge.set(newTempG);
            document.getElementById("tempG-value").innerText = newTempG;
            
            // Lấy thời gian hiện tại
            var currentTime = new Date();
            var hours = currentTime.getHours().toString().padStart(2, '0');
            var minutes = currentTime.getMinutes().toString().padStart(2, '0');
            var seconds = currentTime.getSeconds().toString().padStart(2, '0');
            var formattedTime = hours + ":" + minutes + ":" + seconds;

            // Cập nhật trục X với thời gian thực
            if (tempGChart.data.labels.length > 20) {
                tempGChart.data.labels.shift();
                tempGChart.data.datasets[0].data.shift();
            }
            tempGChart.data.labels.push(formattedTime);
            tempGChart.data.datasets[0].data.push(newTempG);
            tempGChart.update();
        }


        // biểu đồ mực nước gauge
            var opts = {
                angle: 0.15,
                lineWidth: 0.3,
                radiusScale: 1,
                decimals: 2,
                pointer: {
                    length: 0.5,
                    strokeWidth: 0.035,
                    color: '#000000'
                },
                limitMax: false,
                limitMin: false,
                colorStart: '#0077ff',
                colorStop: '#0077ff',
                strokeColor: '#E0E0E0',
                generateGradient: true,
                highDpiSupport: true,
            };
            var target = document.getElementById('waterGauge');
            var gauge = new Gauge(target).setOptions(opts);
            gauge.maxValue = 100;
            gauge.setMinValue(0);
            gauge.animationSpeed = 32;
            var ctx = document.getElementById('timeChart').getContext('2d');
            // biểu đồ thời gian thực
        var timeChart = new Chart(ctx, {
            type: 'bar',
            data: {
                labels: [],
                datasets: [{
                    label: 'Mực nước (%)',
                    data: [],
                    backgroundColor: 'rgba(0, 119, 255, 0.5)',
                    borderColor: '#0077ff',
                    borderWidth: 1
                }]
            },
            options: {
                responsive: true,
                scales: {
                    x: {
                        title: {
                            display: true,
                            text: 'Thời gian'
                        },
                        grid: {
                            color: 'rgba(0, 0, 0, 0.1)'
                        }
                    },
                    y: {
                        title: {
                            display: true,
                            text: 'Mực nước (%)'
                        },
                        min: 0,
                        max: 100,
                        grid: {
                            color: 'rgba(0, 0, 0, 0.1)'
                        }
                    }
                },
                animation: {
                    duration: 0
                }
            }
        });
            function updateWaterLevel(perf) {
                var waterLevel = Math.floor(perf); // Tạo số ngẫu nhiên từ 0 đến 100
                gauge.set(waterLevel);
                document.getElementById("waterLevelText").innerText = "🚰 Lưu lượng:" +waterLevel + "%";
                var currentTime = new Date().toLocaleTimeString();
            
            if (timeChart.data.labels.length > 20) {
                timeChart.data.labels.shift();
                timeChart.data.datasets[0].data.shift();
            }
            timeChart.data.labels.push(currentTime);
            timeChart.data.datasets[0].data.push(waterLevel);
            timeChart.update();
            }
            var gaugeph = new JustGage({
                id: "gaugeph",
                value: 7,  // Giá trị pH trung tính ban đầu
                min: 0,
                max: 14,  // Thang pH chuẩn
                title: "pH",
                label: "nồng độ",
                decimals: 2,
                customSectors: [
        { color: "#ff0000", lo: 0, hi: 3 },     // Đỏ
        { color: "#ffaa00", lo: 3, hi: 6 },     // Vàng cam
        { color: "#00cc00", lo: 6, hi: 8 },     // Xanh lá (trung tính đến kiềm yếu)
        { color: "#0099ff", lo: 8, hi: 11 },    // Xanh lam
        { color: "#9900cc", lo: 11, hi: 14 }    // Tím
    ], // Đỏ (acid) - Vàng (trung tính) - Xanh (kiềm)
                gaugeWidthScale: 0.6
            });

            // Biểu đồ Bar
            var ctx = document.getElementById('phChart').getContext('2d');
            var phChart = new Chart(ctx, {
                type: 'bar',
                data: {
                    labels: [],
                    datasets: [{
                        label: 'pH',
                        backgroundColor: 'rgba(0, 200, 100, 0.5)',
                        borderColor: 'green',
                        borderWidth: 1,
                        data: []
                    }]
                },
                options: {
                    responsive: true,
                    scales: {
                        x: { title: { display: true, text: 'Thời gian' } },
                        y: { title: { display: true, text: 'Nồng độ pH' }, min: 0, max: 14 }
                    }
                }
            });

            function updatePH() {
              let newPH = parseFloat((Math.random() * 2 + 5).toFixed(2));// Số thực có 2 chữ số
                document.getElementById("Phvalue").innerHTML = newPH;
                gaugeph.refresh(newPH);

                let currentTime = new Date().toLocaleTimeString();

                if (phChart.data.labels.length > 20) {
                    phChart.data.labels.shift();
                    phChart.data.datasets[0].data.shift();
                }

                phChart.data.labels.push(currentTime);
                phChart.data.datasets[0].data.push(newPH);
                phChart.update();
            }

            setInterval(updatePH, 2000);
// gửi dữ liệu lên biểu đồ gauge


// Cập nhật biểu đồ mỗi giây
function StateAuto1() {
      const btn = document.getElementById('autoButton1');
      const txt = document.getElementById('statusText1');

      isOn1 = !isOn1;
      if (isOn1) {
        btn.classList.remove('off');
        txt.textContent = 'Chế độ Auto Client1: BẬT';
        const StateAuto =  'StateAuto1: On';
        sendData(StateAuto);
      } else {
        btn.classList.add('off');
        txt.textContent = 'Chế độ Auto Client1: TẮT';
        const StateAuto =  'StateAuto1: Off';
        sendData(StateAuto);
      }

    }

    function StateAuto2() {
      const btn = document.getElementById('autoButton2');
      const txt = document.getElementById('statusText2');
      isOn2 = !isOn2;
      if (isOn2) {
        btn.classList.remove('off');
        txt.textContent = 'Chế độ Auto Client2: BẬT';
        const StateAuto =  'StateAuto2: On';
        sendData(StateAuto);
      } else {
        btn.classList.add('off');
        txt.textContent = 'Chế độ Auto Client2: TẮT';
        const StateAuto =  'StateAuto2: Off';
        sendData(StateAuto);
      }

    }

function toggleStateSwitch(toggleSwitchId, stateDisplayId, GPIO) { 
  const toggleSwitch = document.getElementById(toggleSwitchId);
  const stateDisplay = document.getElementById(stateDisplayId);
  const toggleSwitchIdStr = String(toggleSwitchId);
  const gpio = String(GPIO);

  // Đặt tên thiết bị tương ứng với GPIO
  let deviceName = "";
  if (toggleSwitchIdStr === "toggleSwitch1") deviceName = "Quạt";
  else if (toggleSwitchIdStr === "toggleSwitch2") deviceName = "Đèn";
  else if (toggleSwitchIdStr === "toggleSwitch3") deviceName = "Bơm1";
  else if (toggleSwitchIdStr === "toggleSwitch4") deviceName = "Bơm2";
  // Bạn có thể thêm nhiều thiết bị khác ở đây nếu cần

  // Cập nhật trạng thái hiển thị
  if (toggleSwitch.checked) {
      stateDisplay.innerHTML = `${deviceName}: ON`;
      const Control_switch =  toggleSwitchIdStr + ` ${gpio}: On`;
      sendData(Control_switch);
  } else {
      stateDisplay.innerHTML = `${deviceName}: OFF`;
      const Control_switch =  toggleSwitchIdStr + ` ${gpio}: Off`;
      sendData(Control_switch);
  }
}
function changeSwitch(toggleSwitchId, stateDisplayId, GPIO)
{ 
  const toggleSwitch = document.getElementById(toggleSwitchId);
  const stateDisplay = document.getElementById(stateDisplayId);
  const toggleSwitchIdStr = String(toggleSwitchId);
  const gpio = String(GPIO);

  // Đặt tên thiết bị tương ứng với GPIO
  let deviceName = "";
  if (toggleSwitchIdStr === "toggleSwitch1") deviceName = "Quạt";
  else if (toggleSwitchIdStr === "toggleSwitch2") deviceName = "Đèn";
  else if (toggleSwitchIdStr === "toggleSwitch3") deviceName = "Bơm1";
  else if (toggleSwitchIdStr === "toggleSwitch4") deviceName = "Bơm2";
  // Bạn có thể thêm nhiều thiết bị khác ở đây nếu cần

  // Cập nhật trạng thái hiển thị
  if (toggleSwitch.checked) {
      stateDisplay.innerHTML = `${deviceName}: ON`;
      const Control_switch =  toggleSwitchIdStr + ` ${gpio}: On`;
  } else {
      stateDisplay.innerHTML = `${deviceName}: OFF`;
      const Control_switch =  toggleSwitchIdStr + ` ${gpio}: Off`;
  }
}
</script>
</body>
</html>
)=====";