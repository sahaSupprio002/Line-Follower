#include <AFMotor.h>
 
// Initialize 4 motors
AF_DCMotor motor1(3);  // Front left motor
AF_DCMotor motor2(1);  // Front right motor
AF_DCMotor motor3(4);  // Rear left motor
AF_DCMotor motor4(2);  // Rear right motor

// Define IR sensor pins
#define SENSOR_0 A5  // Leftmost sensor
#define SENSOR_1 A4  // Second left sensor
#define SENSOR_2 A3  // Middle sensor
#define SENSOR_3 A2  // Second right sensor
#define SENSOR_4 A1  // Rightmost sensor
 
// Motor speed constants
#define BASE_SPEED 120  // Default speed
#define TURN_SPEED 0  // Speed for turning

void setup() {
  // Set IR sensor pins as inputs
  pinMode(SENSOR_0, INPUT);
  pinMode(SENSOR_1, INPUT);
  pinMode(SENSOR_2, INPUT);
  pinMode(SENSOR_3, INPUT);
  pinMode(SENSOR_4, INPUT);
 
  // Initialize motors
  stopMotors();

  // Initialize serial communication
  Serial.begin(9600);
  Serial.println("Robot Initialized");
}
 
void loop() {
  // Read IR sensor values
  int s0 = digitalRead(SENSOR_0);
  int s1 = digitalRead(SENSOR_1);
  int s2 = digitalRead(SENSOR_2);
  int s3 = digitalRead(SENSOR_3);
  int s4 = digitalRead(SENSOR_4);

  // Print sensor readings for debugging
  Serial.print("Sensors: ");
  Serial.print(s0);
  Serial.print(", ");
  Serial.print(s1);
  Serial.print(", ");
  Serial.print(s2);
  Serial.print(", ");
  Serial.print(s3);
  Serial.print(", ");
  Serial.println(s4);
 
  // Decision-making logic
  if (s0 == 0 && s1 == 0 && s2 == 1 && s3 == 0 && s4 == 0) {
    // Move forward
    moveForward();
  } else if (s0 == 0 && s1 == 1 && s2 == 1 && s3 == 0 && s4 == 0) {
    // Gentle left curve
    gentleLeft();
  } else if (s0 == 0 && s1 == 0 && s2 == 1 && s3 == 1 && s4 == 0) {
    // Gentle right curve
    gentleRight();
  } else if (s0 == 1) {
    // Sharp left turn
    sharpLeft();
  } else if (s4 == 1) {
    // Sharp right turn
    sharpRight();
  } else if (s0 == 1 && s1 == 1 && s2 == 1 && s3 == 1 && s4 == 1) {
    // Stop when all sensors detect black
    stopMotors();
  } else {
    // Default: stop if no line is detected
    stopMotors();
  }
}
 
// Movement Functions
void moveForward() {
  Serial.println("Moving Forward");
  motor1.setSpeed(BASE_SPEED);
  motor2.setSpeed(BASE_SPEED);
  motor3.setSpeed(BASE_SPEED);
  motor4.setSpeed(BASE_SPEED);
 
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}
 
void gentleLeft() {
  Serial.println("Gentle Left Turn");
  motor1.setSpeed(TURN_SPEED);
  motor2.setSpeed(BASE_SPEED);
  motor3.setSpeed(TURN_SPEED);
  motor4.setSpeed(BASE_SPEED);
 
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}
 
void gentleRight() {
  Serial.println("Gentle Right Turn");
  motor1.setSpeed(BASE_SPEED);
  motor2.setSpeed(TURN_SPEED);
  motor3.setSpeed(BASE_SPEED);
  motor4.setSpeed(TURN_SPEED);
 
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}
 
void sharpLeft() {
  Serial.println("Sharp Left Turn");
  motor1.setSpeed(TURN_SPEED);
  motor2.setSpeed(BASE_SPEED);
  motor3.setSpeed(TURN_SPEED);
  motor4.setSpeed(BASE_SPEED);
 
  motor1.run(BACKWARD);  // Reverse the left side for a sharp turn
  motor2.run(FORWARD);
  motor3.run(BACKWARD);
  motor4.run(FORWARD);
}
 
void sharpRight() {
  Serial.println("Sharp Right Turn");
  motor1.setSpeed(BASE_SPEED);
  motor2.setSpeed(TURN_SPEED);
  motor3.setSpeed(BASE_SPEED);
  motor4.setSpeed(TURN_SPEED);
 
  motor1.run(FORWARD);
  motor2.run(BACKWARD);  // Reverse the right side for a sharp turn
  motor3.run(FORWARD);
  motor4.run(BACKWARD);
}
 
void stopMotors() {
  Serial.println("Stopping Motors");
  motor1.setSpeed(0);
  motor2.setSpeed(0);
  motor3.setSpeed(0);
  motor4.setSpeed(0);
 
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}
