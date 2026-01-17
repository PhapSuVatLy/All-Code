#define button D3
#define led D4
boolean buttonState = HIGH;
void setup() {
  pinMode(button, INPUT_PULLUP);
  pinMode(led, OUTPUT);

}
void loop() {
  if(digitalRead(button) == LOW) {
    if(buttonState == HIGH) {
      digitalWrite(led, !digitalRead(led));
      delay(200);
    }
    buttonState = LOW;
  } else {
    buttonState = HIGH;
  }
}