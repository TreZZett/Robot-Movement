#include "drivers.h"

int encoder_pin[] = { ENCODER_PIN1, ENCODER_PIN2 };

// Энкодеры
volatile long encr1 = 0;
volatile long encr2 = 0;

void IRAM_ATTR callback_encr1() {
  encr1++;
}

void IRAM_ATTR callback_encr2() {
  encr2++;
}


void linefollow(int power, bool inverted) {
  float kp = 0.6;
  bool exitFlag = false;

  while (!exitFlag) {
    int s0 = sensor(1); // левый сенсор
    int s1 = sensor(0); // правый сенсор

    int err = s0 - s1;
    int u = kp * err;

    int power_l = power + u;
    int power_r = power - u;

    if (inverted) {
      motors(power_r, power_l);    
    } 
    else {
      motors(power_l, power_r);   // чёрная линия на белом поле
    }


    // Условие выхода с учётом цвета линии и фона
    if (inverted) {
      exitFlag = (s0 > WHITE) && (s1 > WHITE);  // белая линия на чёрном поле
    } else {
      exitFlag = (s0 < BLACK) && (s1 < BLACK);    // чёрная линия на белом поле
    }

    delay(10);
  }
  delay(100);
  motors(0, 0);
  delay(10);
}



void turnleft(int power) {
  attachInterrupt(ENCODER_PIN1, callback_encr1, RISING);
  attachInterrupt(ENCODER_PIN2, callback_encr2, RISING);
  int s0 = sensor(1); // левый сенсор
  int s1 = sensor(0); // правый сенсор

  int startVariable1 = encr1;
  while ((encr1 - startVariable1) < 150) {
    motors(power, power); // разворот на месте
    delay(1);              // предотвращает зависание
  }
  // Доворачиваем по энкодеру
  int startVariable2 = encr1;
  while ((encr1 - startVariable2) < 555) {
    motors(power, -power); // разворот на месте
    delay(1);              // предотвращает зависание
  }
  delay(10);
  motors(0, 0);
  delay(10);
}



void turnright(int power) {
  attachInterrupt(ENCODER_PIN1, callback_encr1, RISING);
  attachInterrupt(ENCODER_PIN2, callback_encr2, RISING);
  int startVariable1 = encr2;
  // небольшой поезд вперёд
  while ((encr2 - startVariable1) < 150) {
    motors(power, power); // разворот на месте
    delay(1);              // предотвращает зависание
  }
  // Доворачиваем по энкодеру направо
  int startVariable2 = encr2;
  while ((encr2 - startVariable2) < 555) {
    motors(-power, power); // разворот на месте
    delay(1);              // предотвращает зависание
  }
  delay(10);
  motors(0, 0);
  delay(10);
}

void turnR(int power) {
  attachInterrupt(ENCODER_PIN1, callback_encr1, RISING);
  attachInterrupt(ENCODER_PIN2, callback_encr2, RISING);
  // небольшой поезд вперёд
  // Доворачиваем по энкодеру направо
  int startVariable2 = encr2;
  while ((encr2 - startVariable2) < 555) {
    motors(-power, power); // разворот на месте
    delay(1);              // предотвращает зависание
  }
  delay(10);
  motors(0, 0);
  delay(10);
}


void gofurther(int power, int stopvariable) {
  attachInterrupt(ENCODER_PIN1, callback_encr1, RISING);
  attachInterrupt(ENCODER_PIN2, callback_encr2, RISING);
  int startVariable = encr1;
  motors(power, power); 
  while ((encr1 - startVariable) < stopvariable) {
    delay(10);            // предотвращает зависание
  }
  motors(0, 0);
  delay(10);
  detachInterrupt(ENCODER_PIN1);
  detachInterrupt(ENCODER_PIN2);
}

void turnaround(int power) {
  // Подключаем прерывания энкодеров
  attachInterrupt(ENCODER_PIN1, callback_encr1, RISING);
  attachInterrupt(ENCODER_PIN2, callback_encr2, RISING);
  int s0 = sensor(1); // левый сенсор
  int s1 = sensor(0); // правый сенсор
  int startVariable1 = encr2;

  motors(power, power);
  while ((encr2 - startVariable1) < 255) {
    delay(1);
  }
  // Доворачиваем по энкодеру направо
  int startVariable2 = encr2;
  motors(1.25 * (-power), 0.85 * (power));
  while ((encr2 - startVariable2) < 1200) {
    delay(10);
  }

  if (s0 < BLACK){
      motors(0,0);
  }
  // Останавливаем моторы
  motors(0, 0);
  delay(10);

  // Отключаем прерывания
  detachInterrupt(ENCODER_PIN1);
  detachInterrupt(ENCODER_PIN2);
}

void adjust(int power, bool inverted, int stopvariable) {
  attachInterrupt(ENCODER_PIN1, callback_encr1, RISING);
  attachInterrupt(ENCODER_PIN2, callback_encr2, RISING);


  int startVariable = encr1;
  unsigned long startTime = millis();

  float kp = 0.6;
  bool exitFlag = false;

  while ((encr1 - startVariable) < stopvariable) {
    int s0 = sensor(1); // левый сенсор
    int s1 = sensor(0); // правый сенсор

    int err = s0 - s1;
    int u = kp * err;

    int power_l = power + u;
    int power_r = power - u;

    if (inverted) {
      motors(power_r, power_l);    
    } 
    else {
      motors(power_l, power_r);   // чёрная линия на белом поле
    }

    if (millis() - startTime > 3000){ 
      break;
      delay(10);
      }
  }
  delay(10);
  motors(0,0);
  delay(10);
} 


void taketube(int power, int stopvariable, bool secondlayer) {

  servo2_write(60);
  servo2_write(60);


  servo1_rotate(-1, 100, 200);
  servo1_rotate(-1, 100, 200);
  

  delay(500);
  
  attachInterrupt(ENCODER_PIN1, callback_encr1, RISING);
  attachInterrupt(ENCODER_PIN2, callback_encr2, RISING);

  long startVariable = encr1;
  unsigned long startTime = millis();

  delay(10);

  adjust(power, secondlayer , stopvariable);

  int startVariable1 = encr2;

  motors(power, power);
  while ((encr2 - startVariable1) < 250) {
    delay(1);
  }


  delay(10);
  motors(0,0);

  delay(1000);


  servo1_rotate(1, 100, 200);
  servo1_rotate(1, 100, 200);

  delay(1000);

  servo2_write(20);
  servo2_write(20);

  delay(1000);

  servo1_rotate(1, 100, 200);
  servo1_rotate(1, 100, 200);

  delay(1000);

  startVariable = encr1;
  startTime = millis();

  motors(-power, -power); 
  while ((encr1 - startVariable) < stopvariable) {
    if (millis() - startTime > 3000) break;
    delay(10);
  }

  motors(0, 0);
  delay(1000);
  detachInterrupt(ENCODER_PIN1);
  detachInterrupt(ENCODER_PIN2);
}



void placetube(int power, int stopvariable) { 
  motors(0,0);
  attachInterrupt(ENCODER_PIN1, callback_encr1, RISING);
  attachInterrupt(ENCODER_PIN2, callback_encr2, RISING);

  servo2_write(60);
  delay(10);
  servo2_write(60);
  
  int startVariable = encr1;
  unsigned long startTime = millis();

  motors(power, power); 
  while ((encr1 - startVariable) < stopvariable) {
    if (millis() - startTime > 3000) break;
    delay(10);
  }
  delay(10);
  motors(0, 0);
  delay(10);
  delay(1000);

  servo1_rotate(-1, 100, 200);
  servo1_rotate(-1, 100, 200);

  delay(1000);

  servo2_write(70);

  startVariable = encr1;         // ♻ повторное использование
  startTime = millis();          // ♻ повторное использование

  motors(-power, -power); 
  while ((encr1 - startVariable) < stopvariable) {
    if (millis() - startTime > 3000) break;
    delay(10);
  }
  delay(10);
  motors(0,0);

  delay(500);

  servo1_rotate(1, 100, 200);
  servo1_rotate(1, 100, 200);

  detachInterrupt(ENCODER_PIN1);
  detachInterrupt(ENCODER_PIN2);
}


void goleft(int power, int stopvariable) {
  attachInterrupt(ENCODER_PIN1, callback_encr1, RISING);
  attachInterrupt(ENCODER_PIN2, callback_encr2, RISING);
  int startVariable = encr1;
  motors(-power, power); 
  while ((encr1 - startVariable) < stopvariable) {
    delay(10);            // предотвращает зависание
  }
  motors(0, 0);
  delay(10);
  detachInterrupt(ENCODER_PIN1);
  detachInterrupt(ENCODER_PIN2);
}

void turnaroundtoback(int power) {
  // Подключаем прерывания энкодеров
  attachInterrupt(ENCODER_PIN1, callback_encr1, RISING);
  attachInterrupt(ENCODER_PIN2, callback_encr2, RISING);
  int s0 = sensor(1); // левый сенсор
  int s1 = sensor(0); // правый сенсор
  int startVariable1 = encr2;

  motors(-power, -power);
  while ((encr2 - startVariable1) < 260) {
    delay(1);
  }
  // Доворачиваем по энкодеру направо
  int startVariable2 = encr2;
  motors(-power, power);
  while ((encr2 - startVariable2) < 1300) {
    delay(10);
  }

  if (s0 < BLACK){
      motors(0,0);
  }
  // Останавливаем моторы
  motors(0, 0);
  delay(10);

  // Отключаем прерывания
  detachInterrupt(ENCODER_PIN1);
  detachInterrupt(ENCODER_PIN2);
}

void taketubeEncoder(int power, int stopvariable) {

  servo1_rotate(-1, 100, 200);
  servo1_rotate(-1, 100, 200);
  
  servo2_write(60);
  servo2_write(60);

  delay(500);
  
  attachInterrupt(ENCODER_PIN1, callback_encr1, RISING);
  attachInterrupt(ENCODER_PIN2, callback_encr2, RISING);

  long startVariable = encr1;
  unsigned long startTime = millis();

    motors(power, power); 
  while ((encr1 - startVariable) < stopvariable) {
    if (millis() - startTime > 3000) break;
    delay(10);
  }
  motors(0, 0);
  delay(1000);

  delay(10);
  motors(0,0);

  servo1_rotate(1, 100, 200);
  servo1_rotate(1, 100, 200);

  delay(1000);

  servo2_write(20);
  servo2_write(20);

  delay(1000);

  servo1_rotate(1, 100, 200);
  servo1_rotate(1, 100, 200);

  delay(1000);

  startVariable = encr1;
  startTime = millis();

  motors(-power, -power); 
  while ((encr1 - startVariable) < stopvariable) {
    if (millis() - startTime > 3000) break;
    delay(10);
  }

  motors(0, 0);
  delay(1000);
  detachInterrupt(ENCODER_PIN1);
  detachInterrupt(ENCODER_PIN2);
}
