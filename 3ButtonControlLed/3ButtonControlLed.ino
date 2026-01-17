
#define BLYNK_PRINT Serial

/* Fill-in your Template ID (only if using Blynk.Cloud) */
//#define BLYNK_TEMPLATE_ID   "YourTemplateID"

#define BLYNK_TEMPLATE_ID "TMPLv177f0mV"
#define BLYNK_DEVICE_NAME "Button"
#define BLYNK_AUTH_TOKEN "9KFCDdRqyeXy7mK_QhvQmsZ4O1NavZcT"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// You should get Auth Token in the Blynk App.
// Go to the Project Settings (nut icon).
char auth[] = "9KFCDdRqyeXy7mK_QhvQmsZ4O1NavZcT";

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "Sao Le";
char pass[] = "77777777";

#define led D1 
#define button D2
boolean bt_state=HIGH;

void setup()
{
  Serial.begin(9600);
  delay(100);
  pinMode(led, OUTPUT);
  pinMode(button,INPUT_PULLUP);
Blynk.begin(auth, ssid, pass);  
}

void loop()
{
  Blynk.run();
  check_button();
}
 BLYNK_WRITE(V1)
 {
  int p = param.asInt();
  digitalWrite(led, p); 
}

void check_button()
{
  if(digitalRead(button)==LOW)
  {
    if(bt_state==HIGH)
    {
      digitalWrite(led,!digitalRead(led));
      Blynk.virtualWrite(V1,digitalRead(led));
      bt_state=LOW;
      delay(1000);
    }
  }
  else
  {
    bt_state=HIGH;
  }
}
