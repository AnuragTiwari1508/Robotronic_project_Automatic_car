#include <Servo.h>

Servo myservo;
const int trigPin = 9;
const int echoPin = 10;
const int leftAngle = 90;
const int rightAngle = 0;
const int threshold = 20; // cm

// Motor driver pins
int motor1pin1 = 2;
int motor1pin2 = 3;
int motor2pin1 = 4;
int motor2pin2 = 5;
int enA = 6;
int enB = 7;

void setup() {
  myservo.attach(11);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  // ... initialize motor pins
  Serial.begin(9600);
  myservo.write(45); // center
  delay(500);
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;
  return distance;
}

void moveForward() {
  digitalWrite(motor1pin1, HIGH);
  digitalWrite(motor1pin2, LOW);
  digitalWrite(motor2pin1, HIGH);
  digitalWrite(motor2pin2, LOW);
  analogWrite(enA, 150);
  analogWrite(enB, 150);
}

void stopCar() {
  digitalWrite(motor1pin1, LOW);
  digitalWrite(motor1pin2, LOW);
  digitalWrite(motor2pin1, LOW);
  digitalWrite(motor2pin2, LOW);
}

// ... turnLeft(), turnRight() functions

void loop() {
  int forwardDist = getDistance();
  if (forwardDist > threshold) {
    moveForward();
  } else {
    stopCar();
    delay(100);
    // Scan left
    myservo.write(leftAngle);
    delay(500);
    int leftDist = getDistance();
    // Scan right
    myservo.write(rightAngle);
    delay(500);
    int rightDist = getDistance();
    // Decide direction
    if (leftDist > rightDist) {
      turnLeft();
    } else {
      turnRight();
    }
    myservo.write(45); // back to center
    delay(500);
  }
}
