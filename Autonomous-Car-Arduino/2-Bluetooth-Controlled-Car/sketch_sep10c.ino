#define eco 10 
#define trig 11
#include <Servo.h>
#include <SoftwareSerial.h>

Servo dc;
SoftwareSerial BT(7, 8); // RX, TX for Bluetooth module

void setup() {
  dc.attach(6);
  Serial.begin(9600);
  BT.begin(9600);  // Bluetooth baud rate
  
  pinMode(2,OUTPUT);
  pinMode(3,OUTPUT);
  pinMode(4,OUTPUT);
  pinMode(5,OUTPUT);
  pinMode(trig,OUTPUT);
  pinMode(eco,INPUT);
}

float getDistance() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  float time = pulseIn(eco, HIGH);
  float distance = time * 0.034 / 2;
  return distance;
}

void moveForward() {
  digitalWrite(2, HIGH);
  digitalWrite(3, LOW);
  digitalWrite(4, HIGH);
  digitalWrite(5, LOW);
}

void moveBackward() {
  digitalWrite(2, LOW);
  digitalWrite(3, HIGH);
  digitalWrite(4, LOW);
  digitalWrite(5, HIGH);
}

void turnRight() {
  digitalWrite(2, LOW);
  digitalWrite(3, LOW);
  digitalWrite(4, HIGH);
  digitalWrite(5, LOW);
}

void turnLeft() {
  digitalWrite(2, HIGH);
  digitalWrite(3, LOW);
  digitalWrite(4, LOW);
  digitalWrite(5, LOW);
}

void stopCar() {
  digitalWrite(2, LOW);
  digitalWrite(3, LOW);
  digitalWrite(4, LOW);
  digitalWrite(5, LOW);
}

void loop() {
  // If Bluetooth data is available → manual mode
  if (BT.available()) {
    char command = BT.read();
    if (command == 'F') moveForward();   // Forward
    else if (command == 'B') moveBackward(); // Backward
    else if (command == 'L') turnLeft(); // Left
    else if (command == 'R') turnRight();// Right
    else if (command == 'S') stopCar();  // Stop
  } 
  else {
    // Otherwise → automatic obstacle avoidance
    float distance = getDistance();
    dc.write(90); // Center the servo
    delay(300);

    // Look to the right
    dc.write(180);
    delay(400);
    float rightDist = getDistance();

    if (rightDist < 15 && rightDist != 0) { 
      // If an obstacle is detected on the left side → turn right
      turnRight();
    }
    else {  
      // If no obstacle → keep moving forward
      dc.write(90);
      moveForward();
    }

    // Look to the left
    dc.write(0);
    delay(400);
    float leftDist = getDistance();

    if (leftDist < 15 && leftDist != 0) { 
      // If an obstacle is detected on the right side → turn left
      turnLeft();
    }   
    else {  
      // If no obstacle → keep moving forward
      dc.write(90);
      moveForward();
    }
  }
}
