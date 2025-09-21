#include <ESP32Servo.h>  // подключаем библиотеку

#define SERVO1_PIN 21
#define SERVO2_PIN 22

Servo servo1;
Servo servo2;

// Вращение сервопривода по времени
void servoRotate(Servo &servo, int direction, int power_percent, int duration_ms) {
  power_percent = constrain(power_percent, 0, 100);
  int pwm = 90;

  if (direction == 1) {
    pwm = map(power_percent, 0, 100, 90, 180);
  } else if (direction == -1) {
    pwm = map(power_percent, 0, 100, 90, 0);
  }

  servo.write(pwm);
  delay(duration_ms);
  servo.write(90); // остановка
}

void setup() {
  Serial.begin(115200);
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
  delay(500);
}

void loop() {
  servoRotate(servo1, 1, 70, 1000);
  delay(500);
  servoRotate(servo1, -1, 50, 800);
  delay(500);
  servoRotate(servo2, 1, 100, 500);
  delay(500);
  servoRotate(servo2, -1, 30, 1500);
  delay(2000);
}
