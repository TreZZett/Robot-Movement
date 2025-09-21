// Пример drivers.cpp
#include "drivers.h"

void drivers_init() {
  pinMode(MOTORL_PIN1, OUTPUT);
  pinMode(MOTORL_PIN2, OUTPUT);
  pinMode(MOTORR_PIN1, OUTPUT);
  pinMode(MOTORR_PIN2, OUTPUT);
  // возможно инициализация сенсоров, если нужно
}

void motors(int power_l, int power_r) {
  analogWrite(MOTORL_PIN1, power_l > 0 ? power_l : 0);
  analogWrite(MOTORL_PIN2, power_l < 0 ? -power_l : 0);
  analogWrite(MOTORR_PIN1, power_r > 0 ? power_r : 0);
  analogWrite(MOTORR_PIN2, power_r < 0 ? -power_r : 0);
}
