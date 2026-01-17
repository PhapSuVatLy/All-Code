#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>


TFT_eSPI tft = TFT_eSPI();
XPT2046_Touchscreen ts(TOUCH_CS);

void setup() {
    Serial.begin(115200);
    tft.init(); // Khởi động màn hình
    tft.setRotation(1); // Xoay màn hình
    ts.begin(); // Khởi động cảm ứng
    ts.setRotation(1);
    
    tft.fillScreen(TFT_WHITE); // Khởi tạo màn hình với nền trắng
}

void loop() {
    if (ts.touched()) {
        TS_Point p = ts.getPoint();
        int x = map(p.x, 200, 3800, 0, tft.width());
        int y = map(p.y, 200, 3800, 0, tft.height());
        
        Serial.print("Touch at: ");
        Serial.print(x);
        Serial.print(", ");
        Serial.println(y);
        
        // Đổi màu nền khi chạm vào các vùng khác nhau
        if (x < tft.width() / 3) {
            tft.fillScreen(TFT_RED);
        } else if (x < 2 * tft.width() / 3) {
            tft.fillScreen(TFT_GREEN);
        } else {
            tft.fillScreen(TFT_BLUE);
        }
        delay(300); // Tránh nhận nhiều lần cảm ứng
    }
}
