// #include <Keyboard.h>

#define sendKey = 7;

void setup() {
  Serial.begin(9600);
  pinMode(7, INPUT_PULLUP);
  delay(1000);
}

void writeMessage(String message){
  Serial.println(message);
}

void loop() {
  if(digitalRead(7) == LOW){
    String sensorValue = String(analogRead(A0));
    writeMessage(sensorValue);
  }
  delay(100);
}