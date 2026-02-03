#include <Servo.h>

// Define pins for ultrasonic sensor
const int trigPin = 9;
const int echoPin = 10;

// Define pin for servo motor
Servo servoMotor;

// Variables to store sensor values
long duration;
int distance;

void setup() {
// Initialize the servo motor on pin 3
servoMotor.attach(3);
servoMotor.write(0); // Start with the lid closed

// Initialize the ultrasonic sensor pins
pinMode(trigPin, OUTPUT);
pinMode(echoPin, INPUT);

// Begin serial communication (optional)
Serial.begin(9600);
}

void loop() {
// Send a pulse to the sensor
digitalWrite(trigPin, LOW);
delayMicroseconds(2);
digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);

// Read the pulse duration
duration = pulseIn(echoPin, HIGH);

// Calculate the distance
distance = duration * 0.034 / 2;

// If the distance is less than 20 cm, open the lid
if (distance < 20) {
servoMotor.write(90); // Open the lid
delay(5000); // Keep the lid open for 5 seconds
servoMotor.write(0); // Close the lid
}

delay(100); // Short delay before next loop iteration
}