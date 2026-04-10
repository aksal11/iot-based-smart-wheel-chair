#include <TinyGPS.h>

TinyGPS gps;

// Motor pins
#define IN1 12
#define IN2 11
#define IN3 10
#define IN4 9

// Ultrasonic
#define trigPin 8
#define echoPin 7

// Joystick
#define joyX 34  // analog
#define joyY 35  // analog

// Button
#define buttonPin 5

float duration, distance;

void setup() {
  Serial.begin(9600);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buttonPin, INPUT);
}

void loop() {

  checkUltrasonic();

  // Read command from laptop
  if (Serial.available()) {
    char cmd = Serial.read();

    if (cmd == 'F') forward();
    else if (cmd == 'B') backward();
    else if (cmd == 'L') left();
    else if (cmd == 'R') right();
    else if (cmd == 'S') stopMotors();
  }

  // Manual joystick control
  joystickControl();

  // Emergency GPS
  if (digitalRead(buttonPin) == HIGH) {
    sendGPS();
  }
}

// ================= FUNCTIONS =================

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// Ultrasonic safety
void checkUltrasonic() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = (duration * 0.034) / 2;

  if (distance < 20) {
    stopMotors();
    Serial.println("Obstacle detected!");
  }
}

// Joystick control
void joystickControl() {
  int x = analogRead(joyX);
  int y = analogRead(joyY);

  if (y > 3000) forward();
  else if (y < 1000) backward();
  else if (x > 3000) right();
  else if (x < 1000) left();
}

// GPS
void sendGPS() {
  while (Serial.available()) {
    char c = Serial.read();
    gps.encode(c);
  }

  float lat, lon;
  gps.f_get_position(&lat, &lon);

  Serial.print("LAT: ");
  Serial.println(lat, 6);
  Serial.print("LON: ");
  Serial.println(lon, 6);
}