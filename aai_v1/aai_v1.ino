#include <Keyboard.h>

void setup() {
  Serial.begin(9600);
  Keyboard.begin();
  delay(1000);
}

void loop() {
  complexity();
  delay(100);
}

float complexity(){
  float sensorValue = analogRead(A0);
  Serial.println(sensorValue);
  Keyboard.print("Complexity: ");
  Keyboard.println(sensorValue);
  delay(1000);  // delay in between reads for stability
}