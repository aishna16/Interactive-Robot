#define echoPin 12
#define trigPin 11

#define ledPin 3
#define micPin A0

#define servoPin 9

#include <Servo.h>
Servo myServo;

long duration;
int position = 0;
int direction = 0;
int heart = 0;
unsigned long lastTime;
unsigned long lastPrintTime = 0;

void setup() {
  // motion detector
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // led
  pinMode(ledPin, OUTPUT);

  myServo.attach(servoPin);

  Serial.begin(9600);
}


void loop() {

  if (analogRead(micPin) > 55) {
    if (heart == 0) {
      digitalWrite(ledPin, HIGH);
    }
    if (heart == 1) {
      digitalWrite(ledPin, LOW);
    }
    // delay(100);
    heart = !heart;
  }

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 2500);

  if(duration != 0 && duration > 500) {
      lastTime = millis();
  }

  if(millis() - lastTime < 400) {
      if (position != 120 && direction == 0) {
      myServo.write(position);
      position ++;
    }
    if (position == 120) {
      direction = 1;
    }
    if (position != 0 && direction == 1) {
      myServo.write(position);
      position--;
    }
    if (position == 0) {
      direction = 0;
    }
  }
}