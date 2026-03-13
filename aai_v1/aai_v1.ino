#include <Keyboard.h>

// Base
#define delayTime 1000

#define startPin 3
#define startLEDPin 2

#define endPin 5
#define endLEDPin 4

#define sendPin 7
#define sendLEDPin 6

// Analog and Status
#define complexityAnalogPin A5
#define lengthAnalogPin A3
#define gainAnalogPin A1


void setup() {
  Serial.begin(9600);

  // Base
  pinMode(startPin, INPUT_PULLUP);
  pinMode(startLEDPin, OUTPUT);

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
  writeMessage("Gain: value. ");
  writeMessage("Values use a 0-1000 scale where 0 is lowest and 1000 is highest. ");
  writeMessage("If a parameter is missing, please treat it as 500. ");

  writeMessage("Complexity controls how difficult or technical the explanation should be. ");
  writeMessage("Low values should produce simple explanations. ");
  writeMessage("High values should produce more technical or expert-level explanations. ");

  writeMessage("Length controls how long the response should be. ");
  writeMessage("Low values should produce short answers. ");
  writeMessage("High values should produce more detailed explanations. ");

  writeMessage("Gain scales Complexity and Length. ");
  writeMessage("A value of 500 should be treated as neutral. ");

  writeMessage("Please apply Gain when computing the effective values for Complexity and Length. ");
  writeMessage("If a parameter is not provided, treat it as 500 before applying Gain. ");

  writeMessage("Please focus on clarity when Complexity is low and precision when Complexity is high. ");
  writeMessage("Keep responses short when Length is low and more detailed when Length is high. ");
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
  String gainValue = String(analogRead(gainAnalogPin));

  writeMessage("Complexity: " + complexityValue + ". ");
  writeMessage("Length: " + lengthValue + ". ");
  writeMessage("Gain: " + gainValue + ". ");

  Keyboard.begin();
  Keyboard.println("");
  Keyboard.end();
}

void loop() {
  if (digitalRead(startPin) == LOW) {
    digitalWrite(startLEDPin, HIGH);
    writeStartPrompt();
    delay(delayTime);
  }

  if (digitalRead(endPin) == LOW) {
    digitalWrite(startLEDPin, LOW);
    digitalWrite(endLEDPin, HIGH);
    writeEndPrompt();
    delay(delayTime);
    digitalWrite(endLEDPin, LOW);
  }

  if (digitalRead(sendPin) == LOW) {
    digitalWrite(sendLEDPin, HIGH);
    readWriteAnalogInputs();
    delay(delayTime);
    digitalWrite(sendLEDPin, LOW);
  }

  delay(10);
}