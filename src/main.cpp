#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// Create the object
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

#define SERVO_MIN  150 // Minimum pulse length count (out of 4096)
#define SERVO_MAX  600 // Maximum pulse length count (out of 4096)
#define SERVO_FREQ 50  // Analog servos run at ~50 Hz updates

void setup() {
  Serial.begin(9600);
  Serial.println("--- PCA9685 System Check ---");

  // Step 1: Scan for the board
  Wire.begin();
  Wire.beginTransmission(0x40);
  if (Wire.endTransmission() == 0) {
    Serial.println("SUCCESS: PCA9685 Board found at 0x40!");
  } else {
    Serial.println("ERROR: PCA9685 NOT FOUND! Check A4/A5 and Ground wires.");
    while(1); // Stop here if board isn't found
  }

  pwm.begin();
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(SERVO_FREQ);

  Serial.println("Starting Servo Sweep on Channel 0...");
  delay(10);
}

void loop() {
  Serial.println("Moving to 0 degrees");
  pwm.setPWM(0, 0, SERVO_MIN);
  delay(1000);

  Serial.println("Moving to 180 degrees");
  pwm.setPWM(0, 0, SERVO_MAX);
  delay(1000);
}