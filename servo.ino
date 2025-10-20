#include <Servo.h> 
#define TRIGER_PIN 14
#define ECHO_PIN 15
#define SERVO_PIN 4

float duration;
int distance; 
int servoAngle;
Servo myServo;

void setup() {
    pinMode(TRIGER_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    myServo.attach(SERVO_PIN); 
    myServo.write(30);  
    Serial.begin(9600);
}

void loop() {
    digitalWrite(TRIGER_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIGER_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIGER_PIN, LOW);
    duration = pulseIn(ECHO_PIN, HIGH);
    distance = round((duration * 0.0343) / 2); 
    if (distance > 200) { 
        distance = 200; 
    }
    if (distance < 30) {
        servoAngle = 30; 
    } else if (distance >= 30 && distance <= 100) {
        servoAngle = 90;
    } else { 
        servoAngle = 180;
    }
    myServo.write(servoAngle); 
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.print(" cm -> Servo Angle: ");
    Serial.println(servoAngle);
    delay(150);
}