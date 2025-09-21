#include "drivers.h"

// Глобальные переменные энкодеров
volatile long encr1 = 0;
volatile long encr2 = 0;

// Прерывания энкодеров
void IRAM_ATTR callback_encr1() {
  encr1++;
}

void IRAM_ATTR callback_encr2() {
  encr2++;
}

// Цель для поворота (например, 200 импульсов на каждом энкодере)
const long TURN_TICKS = 1000;

void setup() {
  Serial.begin(115200);
  drivers_init();

  // Настраиваем прерывания
  pinMode(ENCODER_PIN1, INPUT);
  pinMode(ENCODER_PIN2, INPUT);
  attachInterrupt(digitalPinToInterrupt(ENCODER_PIN1), callback_encr1, RISING);
  attachInterrupt(digitalPinToInterrupt(ENCODER_PIN2), callback_encr2, RISING);
}

void loop() {
  // Сброс значений энкодеров перед поворотом
  encr1 = 0;
  encr2 = 0;

  // Задаём вращение в разные стороны (например, левое колесо вперёд, правое назад)
  motors(100, -100);

  // Ждём, пока оба энкодера не достигнут целевого значения
  while (abs(encr1) < TURN_TICKS || abs(encr2) < TURN_TICKS) {
    Serial.print("encr1: "); Serial.print(encr1);
    Serial.print("  encr2: "); Serial.println(encr2);
    delay(10);
  }

  // Останавливаем моторы
  motors(0, 0);

  // Пауза между поворотами
  delay(2000);
}
