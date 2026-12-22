/*
  Otto-Inspired Biped Robot
  Author: Ruturaj Wagholikar
  Hardware: Arduino Nano, 4x Micro Servos (SG90/MG90S), HC-SR04 Ultrasonic Sensor
  Features: Walking, Turning, Obstacle Avoidance, Dancing, and Gesture Movements
*/

#include <Servo.h>

// ======================== PIN DEFINITIONS ========================
// Standard Otto Servo Pinout on Arduino Nano
#define PIN_YL 2  // Left Leg (Hip)
#define PIN_YR 3  // Right Leg (Hip)
#define PIN_RL 4  // Left Foot (Ankle)
#define PIN_RR 5  // Right Foot (Ankle)

// HC-SR04 Ultrasonic Sensor
#define TRIG_PIN 8
#define ECHO_PIN 9

// ======================== CALIBRATION OFFSETS ====================
// Adjust these values (-15 to +15) so all 4 joints stand flat at 90 degrees
int trimYL = 0;  // Left Leg
int trimYR = 0;  // Right Leg
int trimRL = 0;  // Left Foot
int trimRR = 0;  // Right Foot

// Distance threshold for obstacle detection (in cm)
const int OBSTACLE_DIST = 15;

// Servo objects
Servo servoYL;
Servo servoYR;
Servo servoRL;
Servo servoRR;

void setup() {
  Serial.begin(9600);

  // Attach servos
  servoYL.attach(PIN_YL);
  servoYR.attach(PIN_YR);
  servoRL.attach(PIN_RL);
  servoRR.attach(PIN_RR);

  // Ultrasonic sensor pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Move to neutral standing position
  goHome();
  delay(1000);
}

void loop() {
  long distance = readDistanceCM();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance < OBSTACLE_DIST) {
    // Obstacle detected! Perform a reaction and turn
    waveGesture();
    delay(300);
    walkBackward(2, 400);
    turnLeft(3, 400);
  } else {
    // Path is clear: walk forward
    walkForward(2, 450);
  }
}

// ======================== CORE HELPER FUNCTIONS ========================

// Set all 4 servos with calibration trims
void setServos(int yl, int yr, int rl, int rr) {
  servoYL.write(constrain(yl + trimYL, 0, 180));
  servoYR.write(constrain(yr + trimYR, 0, 180));
  servoRL.write(constrain(rl + trimRL, 0, 180));
  servoRR.write(constrain(rr + trimRR, 0, 180));
}

// Standing neutral pose
void goHome() {
  setServos(90, 90, 90, 90);
}

// Read distance from HC-SR04 in centimeters
long readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000); // 25ms timeout
  if (duration == 0) return 999; // No obstacle in range
  return duration * 0.034 / 2;
}

// ======================== LOCOMOTION ========================

void walkForward(int steps, int stepDelay) {
  for (int i = 0; i < steps; i++) {
    setServos(90, 90, 115, 115);  // Tilt onto right foot
    delay(stepDelay / 2);
    setServos(115, 115, 115, 115); // Swing left leg forward
    delay(stepDelay / 2);
    setServos(115, 115, 90, 90);   // Level feet
    delay(stepDelay / 2);
    setServos(115, 115, 65, 65);   // Tilt onto left foot
    delay(stepDelay / 2);
    setServos(65, 65, 65, 65);     // Swing right leg forward
    delay(stepDelay / 2);
    setServos(65, 65, 90, 90);     // Level feet
    delay(stepDelay / 2);
  }
  goHome();
}

void walkBackward(int steps, int stepDelay) {
  for (int i = 0; i < steps; i++) {
    setServos(90, 90, 115, 115);
    delay(stepDelay / 2);
    setServos(65, 65, 115, 115);
    delay(stepDelay / 2);
    setServos(65, 65, 90, 90);
    delay(stepDelay / 2);
    setServos(65, 65, 65, 65);
    delay(stepDelay / 2);
    setServos(115, 115, 65, 65);
    delay(stepDelay / 2);
    setServos(115, 115, 90, 90);
    delay(stepDelay / 2);
  }
  goHome();
}

void turnLeft(int steps, int stepDelay) {
  for (int i = 0; i < steps; i++) {
    setServos(90, 90, 115, 105);
    delay(stepDelay / 2);
    setServos(115, 90, 115, 105);
    delay(stepDelay / 2);
    setServos(115, 90, 90, 90);
    delay(stepDelay / 2);
    setServos(90, 90, 90, 90);
    delay(stepDelay / 2);
  }
  goHome();
}

// ======================== INTERACTIVE MOVEMENTS ========================

// Interactive tilt / wave gesture
void waveGesture() {
  for (int i = 0; i < 2; i++) {
    setServos(90, 90, 120, 90);
    delay(250);
    setServos(90, 90, 75, 90);
    delay(250);
  }
  goHome();
}

// Fun side-to-side moonwalk / dance routine
void danceMove(int cycles) {
  for (int i = 0; i < cycles; i++) {
    setServos(110, 70, 120, 60);
    delay(300);
    setServos(70, 110, 60, 120);
    delay(300);
  }
  goHome();
}
