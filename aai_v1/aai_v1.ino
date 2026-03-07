// #include <Keyboard.h>

// Base
#define powerPin = 2;
#define statusPin = 3;

// Messages
#define sendPin = 4;

// Analog and Status
#define complexityAnalogPin = A0;
#define complexityTogglePin = 5;
#define complexityLED = 6;

#define lengthAnalogPin = A1;
#define lengthTogglePin = 7;
#define lengthLED = 8;

#define segmentAnalogPin = A2;
#define segmentTogglePin = 9;
#define segmentLED = 10;

#define gainPin = A3;

void setup() {
  Serial.begin(9600);

  // Base
  pinMode(powerPin, INPUT_PULLUP);
  pinMode(statusPin, OUTPUT);

  // Messages
  pinMode(sendPin, INPUT_PULLUP);

  // Analog and Status
  pinMode(complexityLED, OUTPUT);
  pinMode(lengthLED, OUTPUT);
  pinMode(segmentLED, OUTPUT);

  delay(1000);
}

void writeMessage(String message) {
  Serial.println(message);
}

void loop() {
  if (digitalRead(7) == LOW) {
    String sensorValue = String(analogRead(A0));
    writeMessage(sensorValue);
  }
  delay(100);
}