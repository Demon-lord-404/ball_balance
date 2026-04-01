#include <Servo.h>

// Define pins
#define trigPin 9
#define echoPin 8
#define servoPin 3

// Create servo object
Servo myServo;

// PID variables
float Kp = 5.0;   // Proportional gain
float Ki = 0.0;   // Integral gain
float Kd = 1.0;   // Derivative gain

float setpoint = 10.0;  // Desired distance (in cm)
float error, previous_error = 0;
float integral = 0;
float derivative;
float output;

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  myServo.attach(servoPin);
  myServo.write(90); // Stop servo
}

void loop() {
  float distance = getDistance();
  error = setpoint - distance;

  integral += error;
  derivative = error - previous_error;

  output = Kp * error + Ki * integral + Kd * derivative;
  previous_error = error;

  // Map PID output to servo speed
  int servoSpeed = 90 + constrain(output, -30, 30);  // SG996R: 90 = stop
  myServo.write(servoSpeed);

  // Debugging
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Output: ");
  Serial.println(servoSpeed);

  delay(50);
}

// Function to get distance from ultrasonic
float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  float distance = (duration * 0.0343) / 2; // Convert to cm
  return distance;
}
