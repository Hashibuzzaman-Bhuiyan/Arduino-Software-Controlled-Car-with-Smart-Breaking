#include <Servo.h>

// ── Ultrasonic Sensor ──
const int trigPin = A1;
const int echoPin = A0;
long duration;
int distance;

// ── Servo ──
Servo myservo;

// ── Bluetooth command variable ──
char data;

void setup() {
  Serial.begin(9600);

  // Ultrasonic
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Servo
  myservo.attach(3);

  // Motor pins
  pinMode(8, OUTPUT); // IN1
  pinMode(7, OUTPUT); // IN2
  pinMode(6, OUTPUT); // IN3
  pinMode(5, OUTPUT); // IN4

  // LED & switch pins
  pinMode(2,  OUTPUT); // R LED
  pinMode(A2, OUTPUT); // FLASH
  pinMode(A3, OUTPUT); // B SWITCH
  pinMode(A4, OUTPUT); // R YELLOW
  pinMode(A5, OUTPUT); // L YELLOW

  // Servo startup sweep
  myservo.write(90);  delay(200);
  myservo.write(0);   delay(200);
  myservo.write(90);  delay(200);
  myservo.write(180); delay(200);
  myservo.write(90);  delay(200);
}

void loop() {

  // ── Read ultrasonic distance ──
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  // ── Read Bluetooth command ──
  if (Serial.available() != 0) {
    data = Serial.read();
  }

  // ── p : Forward (auto-brake if obstacle within 25cm) ──
  if (data == 'p') {
    if (distance <= 25) {
      // Obstacle detected — stop and alert
      digitalWrite(8, LOW);
      digitalWrite(7, LOW);
      digitalWrite(6, LOW);
      digitalWrite(5, LOW);
      digitalWrite(2, HIGH);  // R LED on (warning)
      digitalWrite(A4, LOW);
      digitalWrite(A5, LOW);
    } else {
      // Path clear — go forward
      digitalWrite(8, LOW);
      digitalWrite(7, HIGH);
      digitalWrite(6, LOW);
      digitalWrite(5, HIGH);
      digitalWrite(2, LOW);
      digitalWrite(A4, HIGH); // Both yellows on while moving forward
      digitalWrite(A5, HIGH);
    }
  }

  // ── r : Backward ──
  if (data == 'r') {
    digitalWrite(8, HIGH);
    digitalWrite(7, LOW);
    digitalWrite(6, HIGH);
    digitalWrite(5, LOW);
    digitalWrite(2, HIGH);
    digitalWrite(A4, HIGH);
    digitalWrite(A5, HIGH);
  }

  // ── l : Left ──
  if (data == 'l') {
    digitalWrite(8, HIGH);
    digitalWrite(7, LOW);
    digitalWrite(6, LOW);
    digitalWrite(5, HIGH);
    digitalWrite(2, LOW);
    digitalWrite(A5, HIGH); // Left yellow on
    digitalWrite(A4, LOW);
  }

  // ── y : Right ──
  if (data == 'y') {
    digitalWrite(8, LOW);
    digitalWrite(7, HIGH);
    digitalWrite(6, HIGH);
    digitalWrite(5, LOW);
    digitalWrite(2, LOW);
    digitalWrite(A5, LOW);
    digitalWrite(A4, HIGH); // Right yellow on
  }

  // ── x : Stop ──
  if (data == 'x') {
    digitalWrite(8, LOW);
    digitalWrite(7, LOW);
    digitalWrite(6, LOW);
    digitalWrite(5, LOW);
    digitalWrite(2, HIGH);
    digitalWrite(A4, HIGH);
    digitalWrite(A5, HIGH);
  }

  // ── m : Flash ON ──
  if (data == 'm') {
    digitalWrite(A2, HIGH);
  }

  // ── b : Flash OFF ──
  if (data == 'b') {
    digitalWrite(A2, LOW);
  }


}
