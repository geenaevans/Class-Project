#include <Servo.h>

const int trigPin = 11;    // Trigger pin of the ultrasonic sensor
const int echoPin = 12;   // Echo pin of the ultrasonic sensor
const int buzzerPin1 = 3;  // Buzzer pin
Servo myServo;            // Servo motor

const int thresholdDistance = 5;  // Distance threshold in centimeters
const int servoTargetAngle = 0;   // Target angle for the servo motor

const int waterLevelPin = A0;   // Analog pin for water level sensor
const int buzzerPin2 = 2;        // Buzzer pin
const int thresholdValue = 500;  // Adjust this threshold based on your sensor readings
void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin1, OUTPUT);
  myServo.attach(10);  // Attaching the servo to pin 10
  pinMode(waterLevelPin, INPUT);
  pinMode(buzzerPin2, OUTPUT);
}

void loop() {
  long duration, distance;

  // Triggering the ultrasonic sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Reading the echo pulse
  duration = pulseIn(echoPin, HIGH);

  // Calculating the distance in centimeters
  distance = duration * 0.034 / 2;

  // Read the analog value from the water level sensor
  int sensorValue = analogRead(waterLevelPin);

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");
  Serial.print("Sensor Value: ");
  Serial.println(sensorValue);

  // If the distance is below the threshold, take action
  if (distance < thresholdDistance) {
    // Activate the buzzer
    digitalWrite(buzzerPin1, HIGH);

    // Move the servo to the target angle
    myServo.write(servoTargetAngle);

  } 
  // Check if the water level is below the threshold
  if (sensorValue > thresholdValue){
    // Water level is below threshold, activate the buzzer
    digitalWrite(buzzerPin2, HIGH);
    Serial.println("Water level is below threshold. Alarm activated!");

  }

  else if (distance < thresholdDistance) {
    // Deactivate the buzzer
    digitalWrite(buzzerPin1, LOW);

    // Reset the servo to its initial position
    myServo.write(180);

  }

else if (sensorValue > thresholdValue) {
    // Water level is above or equal to threshold, deactivate the buzzer
    digitalWrite(buzzerPin2, LOW);
    Serial.println("Water level is above or equal to threshold. No alarm.");
  }
  
  delay(500); // Adjust delay as needed
}