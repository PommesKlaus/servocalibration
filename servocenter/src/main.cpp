#include <Arduino.h>
#include <Servo.h>

Servo myservo;
const int servoPin = 9;

String inputString = "";
bool stringComplete = false;

void setup() {
  Serial.begin(9600);
  myservo.attach(servoPin);
  Serial.println("Enter servo angle (0-180):");
}

void loop() {
  if (stringComplete) {
    inputString.trim(); // Remove whitespace/newline
    
    if (inputString.length() > 0) {
      int angle = inputString.toInt();
      if (angle >= 0 && angle <= 180) {
        myservo.write(angle);
        Serial.print("Servo moved to: ");
        Serial.println(angle);
      } else {
        Serial.println("Invalid angle. Please enter a value from 0 to 180.");
      }
    } else {
      Serial.println("Empty input received, please enter angle.");
    }
    
    inputString = "";
    stringComplete = false;
    Serial.println("Enter servo angle (0-180):");
  }
}

void serialEvent() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    if (inChar == '\n' || inChar == '\r') {
      if (inputString.length() > 0) {  // Only set flag if there is input
        stringComplete = true;
      }
      // else ignore consecutive newline characters
    } else {
      inputString += inChar;
    }
  }
}