#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL6Z6dPq56K"
#define BLYNK_TEMPLATE_NAME "Button"
#define BLYNK_AUTH_TOKEN "SgGtY0e-293UIsHV2k1f3rjfpxBsxfQq"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "Sao Le";
char pass[] = "77777777";
char auth[] = "SgGtY0e-293UIsHV2k1f3rjfpxBsxfQq";
#define led D1
#define button D2

boolean bt_state=HIGH;
void setup()
{
  // Debug console
  Serial.begin(9600);
  delay(100);
  pinMode(led, OUTPUT);
  pinMode(button, INPUT_PULLUP);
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
      digitalWrite(led, !digitalRead(led));
      Blynk.virtualWrite(V1,digitalRead(led));
      bt_state=LOW;
      delay(200);
    }
  } 
}