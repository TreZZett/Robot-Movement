#include <Arduino.h>

#include "drivers.h"

int sensors_pin[] = { SENSOR0_PIN, SENSOR1_PIN };
int sensors_calib[] = { SENSOR0_MIN, SENSOR0_MAX, SENSOR1_MIN, SENSOR1_MAX };

// Создание объектов серво
Servo servo1;
Servo servo2;

int sensor(int number) {
  int value = analogRead(sensors_pin[number]);
  return map(value, sensors_calib[2 * number], sensors_calib[2 * number + 1], 100, 0);
}

void drivers_init() {
  pinMode(MOTORL_PIN1, OUTPUT);
  pinMode(MOTORL_PIN2, OUTPUT);
  pinMode(MOTORR_PIN1, OUTPUT);
  pinMode(MOTORR_PIN2, OUTPUT);
  pinMode(SENSOR0_PIN, INPUT);
  pinMode(SENSOR1_PIN, INPUT);

  // Подключаем серво к пинам
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
}

void motors(int power_l, int power_r) {
  power_l = constrain(power_l, -100, 100);
  power_r = constrain(power_r, -100, 100);

  uint8_t left_pin1 = abs(power_l) * (power_l >= 0) * 2.55;
  uint8_t left_pin2 = abs(power_l) * (power_l < 0) * 2.55;
  analogWrite(MOTORL_PIN1, left_pin1);
  analogWrite(MOTORL_PIN2, left_pin2);

  uint8_t right_pin1 = abs(power_r) * (power_r >= 0) * 2.55;
  uint8_t right_pin2 = abs(power_r) * (power_r < 0) * 2.55;
  analogWrite(MOTORR_PIN1, right_pin1);
  analogWrite(MOTORR_PIN2, right_pin2);
}

void servo1_rotate(int direction, int speed_percent, int duration_ms) {
  speed_percent = constrain(speed_percent, 0, 100);
  int pwm = 90;  // стоп

  if (direction == 1) {
    pwm = map(speed_percent, 0, 100, 90, 180); // вправо
  } else if (direction == -1) {
    pwm = map(speed_percent, 0, 100, 90, 0);   // влево
  }

  servo1.write(pwm);
  delay(duration_ms);
  servo1.write(90); // остановка
}


void servo2_write(int angle) {
  angle = constrain(angle, 0, 180);
  servo2.write(angle);
}
  
