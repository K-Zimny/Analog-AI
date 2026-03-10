#include <Keyboard.h>

// Base
#define startPin 2
#define startLEDPin 3

#define endPin 4
#define endLEDPin 5

#define sendPin 6
#define sendLEDPin 7

// Analog and Status
#define complexityAnalogPin A0
#define lengthAnalogPin A1
#define gainAnalogPin A2


void setup() {
  Serial.begin(9600);

  // Base
  pinMode(startPin, INPUT_PULLUP);
  pinMode(startLEDPin, OUTPUT);
  digitlWrite(startLEDPin, HIGH);

  pinMode(endPin, INPUT_PULLUP);
  pinMode(endLEDPin, OUTPUT);

  pinMode(sendPin, INPUT_PULLUP);
  pinMode(sendLEDPin, OUTPUT);

  delay(1000);
}

void writeMessage(String message) {
  // Serial.println(message);
  Keyboard.begin();
  Keyboard.print(message);
  Keyboard.end();
}

void writeStartPrompt() {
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

void writeEndPrompt() {
  writeMessage("Please no longer adjust how you respond based on configuration values I provide. ");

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
  if (digitalRead(startPin) == LOW) {
    digitalWrite(startLEDPIN, LOW);
    writeStartPrompt();
    delay(5000);
    digitalWrite(startLEDPin, HIGH);
  }

  if (digitalRead(endPin) == LOW) {
    digitalWrite(endLEDPIN, HIGH);
    writeEndPrompt();
    delay(5000);
    digitalWrite(endLEDPin, LOW);
  }

  if (digitalRead(sendPin) == LOW) {
    digitalWrite(sendLEDPin, HIGH);
    readWriteAnalogInputs();
    delay(5000);
    digitalWrite("sendLEDPin, LOW")
  }

  delay(10);
}