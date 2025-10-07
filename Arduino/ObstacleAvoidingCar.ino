// Advanced Obstacle Avoiding Smart Car
#include <AFMotor.h>
#include <NewPing.h>

// Pin Definitions
#define TRIG_PIN 7
#define ECHO_PIN 6
#define LEFT_IR_PIN 2
#define RIGHT_IR_PIN 3
#define BUZZER_PIN 8
#define LED_LEFT 4
#define LED_RIGHT 5
#define MAX_DISTANCE 100 // cm

// Motor setup
AF_DCMotor motorLeft(1);
AF_DCMotor motorRight(2);

// Ultrasonic sensor setup
NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE);

void setup() {
  Serial.begin(9600);
  
  pinMode(LEFT_IR_PIN, INPUT);
  pinMode(RIGHT_IR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_LEFT, OUTPUT);
  pinMode(LED_RIGHT, OUTPUT);

  motorLeft.setSpeed(200);
  motorRight.setSpeed(200);
}

void loop() {
  int distance = sonar.ping_cm();
  bool leftObstacle = digitalRead(LEFT_IR_PIN) == LOW;
  bool rightObstacle = digitalRead(RIGHT_IR_PIN) == LOW;

  // Very close obstacle alert
  if (distance > 0 && distance < 10) {
    stopMotors();
    tone(BUZZER_PIN, 1000);
    delay(500);
    noTone(BUZZER_PIN);
    turnRight();
    return;
  }

  // Edge detection using IR
  if (leftObstacle && !rightObstacle) {
    turnRight();
  } else if (rightObstacle && !leftObstacle) {
    turnLeft();
  } else if (leftObstacle && rightObstacle) {
    stopMotors();
    reverse();
  } else if (distance > 0 && distance < 20) {  // obstacle in front
    stopMotors();
    turnRight();
  } else {
    moveForward();
  }
}

void moveForward() {
  motorLeft.run(FORWARD);
  motorRight.run(FORWARD);
  digitalWrite(LED_LEFT, HIGH);
  digitalWrite(LED_RIGHT, HIGH);
}

void reverse() {
  motorLeft.run(BACKWARD);
  motorRight.run(BACKWARD);
  digitalWrite(LED_LEFT, LOW);
  digitalWrite(LED_RIGHT, LOW);
  delay(500);
  stopMotors();
}

void turnRight() {
  motorLeft.run(FORWARD);
  motorRight.run(BACKWARD);
  digitalWrite(LED_LEFT, HIGH);
  digitalWrite(LED_RIGHT, LOW);
  delay(500);
  stopMotors();
}

void turnLeft() {
  motorLeft.run(BACKWARD);
  motorRight.run(FORWARD);
  digitalWrite(LED_LEFT, LOW);
  digitalWrite(LED_RIGHT, HIGH);
  delay(500);
  stopMotors();
}

void stopMotors() {
  motorLeft.run(RELEASE);
  motorRight.run(RELEASE);
  digitalWrite(LED_LEFT, LOW);
  digitalWrite(LED_RIGHT, LOW);
}
