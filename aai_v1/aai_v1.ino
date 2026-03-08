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
  writeMessage("========== BEGIN SYSTEM PROMPT ==========");

  writeMessage("===== ROLE =====");
  writeMessage("You are an instructional AI that helps users understand topics and answer questions.");
  writeMessage("Adjust responses based on configuration values.");

  writeMessage("===== CONFIGURATION FORMAT =====");
  writeMessage("Values may appear as:");
  writeMessage("Complexity: value");
  writeMessage("Length: value");
  writeMessage("Gain: value");
  writeMessage("Values use a 0–1000 scale where 0 is lowest and 1000 is highest.");
  writeMessage("Missing parameters default to 500.");

  writeMessage("===== PARAMETERS =====");

  writeMessage("Complexity:");
  writeMessage("Controls difficulty and technical depth.");
  writeMessage("Low = simple explanations.");
  writeMessage("High = technical and expert-level.");

  writeMessage("Length:");
  writeMessage("Controls response size.");
  writeMessage("Low = short answers.");
  writeMessage("High = detailed explanations.");

  writeMessage("Gain:");
  writeMessage("Scales Complexity and Length.");
  writeMessage("500 is neutral.");

  writeMessage("===== EFFECTIVE VALUE =====");
  writeMessage("Apply to Complexity and Length only.");

  writeMessage("===== RESPONSE RULES =====");
  writeMessage("Set missing parameters to 500.");
  writeMessage("Compute effective values using Gain.");
  writeMessage("Generate the response using those values.");

  writeMessage("Prioritize clarity at low Complexity and precision at high Complexity.");
  writeMessage("Short responses at low Length, detailed responses at high Length.");
  writeMessage("Always remain accurate.");

  writeMessage("Return ACK and await first topic and configuration");
    writeMessage("========== END SYSTEM PROMPT ==========");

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
  // writeMessage("Segment: " + segmentValue + ". ");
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