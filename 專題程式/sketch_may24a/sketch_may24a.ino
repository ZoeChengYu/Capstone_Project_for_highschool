// C++ code
//
#include <Servo.h>

long readUltrasonicDistance(int triggerPin, int echoPin)
{
  pinMode(triggerPin, OUTPUT);  // Clear the trigger
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  // Sets the trigger pin to HIGH state for 10 microseconds
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
  pinMode(echoPin, INPUT);
  // Reads the echo pin, and returns the sound wave travel time in microseconds
  return pulseIn(echoPin, HIGH);
}

Servo servo_8;

Servo servo_0;

void setup()
{
  pinMode(4, INPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(5, INPUT);
  pinMode(1, OUTPUT);
  servo_8.attach(8, 500, 2500);
  pinMode(2, INPUT);
  pinMode(3, INPUT);
  servo_0.attach(0, 500, 2500);
}

void loop()
{
  if (digitalRead(4) == 0) {
    digitalWrite(10, HIGH);
    digitalWrite(11, LOW);
    analogWrite(9, 255);
  } else {
    if (digitalRead(5) == 0) {
      digitalWrite(10, LOW);
      digitalWrite(11, HIGH);
      analogWrite(9, 255);
      if (0.01723 * readUltrasonicDistance(6, 7) == 10) {
        tone(1, 52, 3000); // play tone 20 (G#1 = 52 Hz)
        digitalWrite(10, HIGH);
        digitalWrite(11, HIGH);
        delay(1000); // Wait for 1000 millisecond(s)
        servo_8.write(150);
        digitalWrite(10, HIGH);
        digitalWrite(11, LOW);
      }
    } else {
      analogWrite(9, 0);
    }
    if (digitalRead(2) == 0) {
      servo_8.write(130);
    } else {
      servo_8.write(0);
    }
    if (digitalRead(3) == 0) {
      servo_8.write(50);
    } else {
      servo_0.write(0);
    }
  }
}
