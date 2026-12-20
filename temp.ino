
#include <AFMotor.h>
#include <Servo.h>

// HW-130 MOTOR CONNECTIONS

AF_DCMotor motor1(1); // M1: Left rear
AF_DCMotor motor2(2); // M2: Right rear
AF_DCMotor motor3(3); // M3: Right front
AF_DCMotor motor4(4); // M4: Left front

// ULTRASONIC SENSOR AND SERVO

const int TRIG_PIN = A5;
const int ECHO_PIN = A4;
const int SERVO_PIN = 9;

Servo scanner;

// SETTINGS

const int MOTOR_SPEED = 170;
const int SAFE_DISTANCE = 25;

const int SERVO_LEFT = 150;
const int SERVO_CENTER = 90;
const int SERVO_RIGHT = 30;

// MOTOR FUNCTIONS

void setSpeedAll(int speedValue) {
  motor1.setSpeed(speedValue);
  motor2.setSpeed(speedValue);
  motor3.setSpeed(speedValue);
  motor4.setSpeed(speedValue);
}

void stopCar() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}

void forward() {
  setSpeedAll(MOTOR_SPEED);

  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void backward() {
  setSpeedAll(MOTOR_SPEED);

  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void turnLeft() {
  setSpeedAll(MOTOR_SPEED);

  motor1.run(BACKWARD);
  motor4.run(BACKWARD);

  motor2.run(FORWARD);
  motor3.run(FORWARD);
}

void turnRight() {
  setSpeedAll(MOTOR_SPEED);

  motor1.run(FORWARD);
  motor4.run(FORWARD);

  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
}

// ULTRASONIC DISTANCE SENSOR

int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, 30000UL);


  return duration * 343 / 20000;
}

// SERVO SCANNING

float scanAt(int angle) {
  scanner.write(angle);
  delay(500);

  return getDistance();
}

// SETUP

void setup() {
  delay(1000);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  scanner.attach(SERVO_PIN);
  scanner.write(SERVO_CENTER);

  setSpeedAll(MOTOR_SPEED);
  stopCar();
    
      // initialize serial:
      Serial.begin(9600);
  
}

// MAIN LOOP
void loop() {
  if( getDistance() > SAFE_DISTANCE)
  {
    forward();
    delay(400);
  }
  else{
    
    backward();
    delay(100);
  
    stopCar();
    
    if(scanAt(SERVO_LEFT) > scanAt(SERVO_RIGHT))
    {
      turnLeft();
    } else {
      turnRight();
    }
  
    delay(200);
    scanner.write(SERVO_CENTER);
  }
}
