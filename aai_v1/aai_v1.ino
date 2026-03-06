void setup() {
  Serial.begin(9600);
}

void loop() {
  float sensorValue = analogRead(A0);
  Serial.println(sensorValue);
  delay(1000);  // delay in between reads for stability
}
