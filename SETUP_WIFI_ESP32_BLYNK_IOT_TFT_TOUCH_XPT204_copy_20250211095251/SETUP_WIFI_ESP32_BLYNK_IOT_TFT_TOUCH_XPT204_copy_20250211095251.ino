#define BLYNK_TEMPLATE_ID "TMPL6VAS2g1i2"
#define BLYNK_TEMPLATE_NAME "DIEU KHIEN THIET BI"
#define BLYNK_AUTH_TOKEN "xVEt-abYJSMXmqq0Ld-1TDlRFg4ecLya"
#include "wifiConfig.h"
#include <BlynkSimpleEsp32.h>
#include <TFT_eSPI.h>

// Định nghĩa chân LED
const int led1 = 14, led2 = 27, led3 = 26, led4 = 25;

// Khởi tạo màn hình
TFT_eSPI tft = TFT_eSPI();
TFT_eSPI_Button button1, button2, button3, button4;

// Tọa độ và kích thước của switch
int switchWidth = 100, switchHeight = 100;
int switch1X = 50, switch1Y = 50;
int switch2X = 180, switch2Y = 50;
int switch3X = 50, switch3Y = 180;
int switch4X = 180, switch4Y = 180;

// Trạng thái bật/tắt của đèn
bool isLed1On = false, isLed2On = false, isLed3On = false, isLed4On = false;

// Hàm vẽ switch
void drawSwitch(int x, int y, bool state, const char* label) {
    tft.fillRoundRect(x, y, switchWidth, switchHeight, 10, state ? TFT_GREEN : TFT_RED);
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(x + 30, y + 40);
    tft.print(label);
}

BLYNK_CONNECTED() {
    Blynk.syncVirtual(V1, V2, V3, V4);
}

void updateLED(int pin, bool &state, int x, int y, const char* label, int virtualPin) {
    state = !state;
    digitalWrite(pin, state ? HIGH : LOW);
    drawSwitch(x, y, state, label);
    Blynk.virtualWrite(virtualPin, state);
}

void setup() {
    Serial.begin(115200);
    wifiConfig.begin();
    pinMode(led1, OUTPUT);
    pinMode(led2, OUTPUT);
    pinMode(led3, OUTPUT);
    pinMode(led4, OUTPUT);
    Blynk.config(BLYNK_AUTH_TOKEN, "blynk.cloud", 80);
    
    tft.begin();
    tft.setRotation(1);
    tft.fillScreen(TFT_BLACK);
    
    tft.setTextColor(TFT_YELLOW);
    tft.setTextSize(2);
    tft.setCursor(140, 10);
    tft.println("DTM E-SMART");
    
    drawSwitch(switch1X, switch1Y, isLed1On, "LED1");
    drawSwitch(switch2X, switch2Y, isLed2On, "LED2");
    drawSwitch(switch3X, switch3Y, isLed3On, "LED3");
    drawSwitch(switch4X, switch4Y, isLed4On, "LED4");
}

void loop() {
    wifiConfig.run();
    if (WiFi.status() == WL_CONNECTED) {
        if (!Blynk.connected()) {
            Serial.println("Connecting to Blynk...");
            Blynk.connect();
        }
        Blynk.run();
    }
    
    uint16_t x, y;
    if (tft.getTouch(&x, &y)) {
        Serial.print("Touch X: "); Serial.print(x);
        Serial.print(" Y: "); Serial.print(y);
        tft.setTextColor(TFT_CYAN, TFT_BLACK);
        tft.setCursor(10, 300);
        tft.printf("X: %d Y: %d  ", x, y);
        
        if (x > switch1X && x < (switch1X + switchWidth) && y > switch1Y && y < (switch1Y + switchHeight)) {
            updateLED(led1, isLed1On, switch1X, switch1Y, "LED1", V1);
        }
        if (x > switch2X && x < (switch2X + switchWidth) && y > switch2Y && y < (switch2Y + switchHeight)) {
            updateLED(led2, isLed2On, switch2X, switch2Y, "LED2", V2);
        }
        if (x > switch3X && x < (switch3X + switchWidth) && y > switch3Y && y < (switch3Y + switchHeight)) {
            updateLED(led3, isLed3On, switch3X, switch3Y, "LED3", V3);
        }
        if (x > switch4X && x < (switch4X + switchWidth) && y > switch4Y && y < (switch4Y + switchHeight)) {
            updateLED(led4, isLed4On, switch4X, switch4Y, "LED4", V4);
        }
        delay(200);
    }
}
