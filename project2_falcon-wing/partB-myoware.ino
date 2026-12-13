/*
SMCS 2029 | Grade 10 | Foundations of Technology A
Falcon Wing - Myoware Sensors

Block X | Group 3
Group Members: Mayukh Dantuluri, Edward Hou, Dez Murdock

Last Edited on 2026-12-09, 09:00 UTC-5
*/

// Summon the Servo class to use the Servo features
#include <Servo.h>
Servo myServo;

// Pin constants
const int MYOWARE_PIN = A0; // Orange wire from ENV into A0, Red wire from VIN into VIN, Yellow wire from GND into GND
const int SERVO_PIN = 9; // Blue wire from SpringRC SM-S3317SR Servo Motor into D9, Red wire into 5V, Green wire into GND

// Servo signal values for SpringRC SM-S3317SR (It doesn't understand angles, just uses direction and speed (0-180))
const int SPEED_STOP = 86; // 90 is supposed to be the default stop value but some motors could have an off-center value
const int SPEED_CONSTANT = 15; // Constant speed to add or subtract from stopping position
const int SPEED_0 = (SPEED_STOP - SPEED_CONSTANT); // Speed to open hand, use numbers lower than SPEED_STOP for counterclockwise rotation
const int SPEED_1 = (SPEED_STOP + SPEED_CONSTANT); // Speed to close hand, use numbers higher than SPEED_STOP for clockwise rotation
const int ROTATE_DURATION = 250; // Amount of time (ms) it rotates in either direction

// MyoWare Threshold & State Variables
const int THRESHOLD = 400; // Muscle flex threshold (0-1023), to be modified using readings from the Serial Monitor
bool lastAboveThreshold = false; // Tracks previous muscle state
bool stateToggled = false; // false = 0 (open hand), true = 1 (close hand)

void setup() {
  pinMode(MYOWARE_PIN, INPUT);
  Serial.begin(9600); // Start communcations with the Serial Monitor
  
  // Servo attached to D9 and set initial state to STOPPED
  myServo.attach(SERVO_PIN);
  myServo.write(SPEED_STOP);
}

void loop() {
  int sensorValue = analogRead(MYOWARE_PIN); // Read the processed muscle voltage from the Myoware
  Serial.println(sensorValue); // Print readings to help calibrate THRESHOLD

  bool isFlexed = (sensorValue > THRESHOLD); // Check if muscle voltage crosses above THRESHOLD

  // Detect if the arm flexes (1) or relaxes (0)
  if (!lastAboveThreshold && isFlexed) {
    stateToggled = !stateToggled; // Switch state between 1 and 0
    Serial.println(stateToggled ? "1 (OPEN)" : "0 (CLOSE)"); // 1 = close the hand, 0 = open the hand
    
    if (stateToggled) {
      // 1 = Close hand, rotate clockwise
      myServo.write(SPEED_1);
      delay(ROTATE_DURATION);
      myServo.write(SPEED_STOP);
    } else {
      // 0 = Open hand, rotate counter-clockwise
      myServo.write(SPEED_0);
      delay(ROTATE_DURATION);
      myServo.write(SPEED_STOP);
    }

    delay(300); // Debounce delay to prevent a single flex from double-triggering
  }

  lastAboveThreshold = isFlexed;
  delay(20); // Small loop stabilization delay
}
