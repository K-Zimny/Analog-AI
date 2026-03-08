#include <Keyboard.h>

// Base
#define powerPin 2
#define statusPin 3

// Messages
#define sendPin 4

// Analog and Status
#define complexityAnalogPin A0
#define complexityTogglePin 5
#define complexityLEDPin 6

#define lengthAnalogPin A1
#define lengthTogglePin 7
#define lengthLEDPin 8

#define segmentAnalogPin A2
#define segmentTogglePin 9
#define segmentLEDPin 10

#define gainAnalogPin A3
#define gainTogglePin 11
#define gainLEDPin 12

void setup() {
  Serial.begin(9600);

  // Base
  pinMode(powerPin, INPUT_PULLUP);
  pinMode(statusPin, OUTPUT);

  // Messages
  pinMode(sendPin, INPUT_PULLUP);

  // Analog and Status
  pinMode(complexityTogglePin, INPUT_PULLUP);
  pinMode(complexityLEDPin, OUTPUT);

  pinMode(lengthTogglePin, INPUT_PULLUP);
  pinMode(lengthLEDPin, OUTPUT);

  pinMode(segmentTogglePin, INPUT_PULLUP);
  pinMode(segmentLEDPin, OUTPUT);

  pinMode(gainTogglePin, INPUT_PULLUP);
  pinMode(gainLEDPin, OUTPUT);

  delay(1000);
}

void writeMessage(String message) {
  // Serial.println(message);
  Keyboard.begin();
  Keyboard.print(message);
  Keyboard.end();
}

void writeSysPrompt() {
  writeMessage("I would like you to act as an instructional assistant that helps explain topics and answer questions. ");
  writeMessage("Please adjust how you respond based on configuration values I provide. ");

  writeMessage("Configuration values may appear as: ");
  writeMessage("Complexity: value. ");
  writeMessage("Length: value. ");
  writeMessage("Segment: value. ");
  writeMessage("Gain: value. ");
  writeMessage("Values use a 0-1000 scale where 0 is lowest and 1000 is highest. ");
  writeMessage("If a parameter is missing, please treat it as 500. ");

  writeMessage("Complexity controls how difficult or technical the explanation should be. ");
  writeMessage("Low values should produce simple explanations. ");
  writeMessage("High values should produce more technical or expert-level explanations. ");

  writeMessage("Length controls how long the response should be. ");
  writeMessage("Low values should produce short answers. ");
  writeMessage("High values should produce more detailed explanations. ");

  writeMessage("Segment controls how much the response is broken into sections. ");
  writeMessage("Low values should produce one unified response. ");
  writeMessage("High values should produce clearly divided sections or steps. ");
  writeMessage("When Segment is high, I would like you to present one section at a time. ");
  writeMessage("After each section, please wait for user input before continuing so questions can be asked. ");

  writeMessage("Gain scales Complexity, Length, and Segment. ");
  writeMessage("A value of 500 should be treated as neutral. ");

  writeMessage("Please apply Gain when computing the effective values for Complexity, Length, and Segment. ");
  writeMessage("If a parameter is not provided, treat it as 500 before applying Gain. ");

  writeMessage("Please focus on clarity when Complexity is low and precision when Complexity is high. ");
  writeMessage("Keep responses short when Length is low and more detailed when Length is high. ");
  writeMessage("Use a single response when Segment is low and structured sections when Segment is high. ");
  writeMessage("When Segment is high, pause between sections and wait for input before continuing. ");
  writeMessage("Accuracy should always be prioritized. ");

  writeMessage("Return ACK and await first topic... ");

  readWriteAnalogInputs();
  Keyboard.begin();
  Keyboard.println("");
  Keyboard.end();
}

void readWriteAnalogInputs() {
  String complexityValue = String(analogRead(complexityAnalogPin));
  String lengthValue = String(analogRead(lengthAnalogPin));
  String segmentValue = String(analogRead(segmentAnalogPin));
  String gainValue = String(analogRead(gainAnalogPin));

  writeMessage("Complexity: " + complexityValue + ". ");
  writeMessage("Length: " + lengthValue + ". ");
  writeMessage("Segment: " + segmentValue + ". ");
  writeMessage("Gain: " + gainValue + ". ");

  Keyboard.begin();
  Keyboard.println("");
  Keyboard.end();
}

void loop() {
  if (digitalRead(powerPin) == LOW) {
    writeSysPrompt();
    delay(5000);
  }
  if (digitalRead(sendPin) == LOW) {
    readWriteAnalogInputs();
    delay(5000);
  }
  delay(10);
}