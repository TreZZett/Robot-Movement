#define BLACK 20 // переменн для отладки остановки на перекрёстке фигурирует в мат моделе движения
#define LIGHTGREY 35 //когда мы считываем полосу а не перекрёсток, мы пучаем светлее рисунок эта переменная для одного сенсора 
#define WHITE 80
#include "drivers.h"
#include "movement.h"


void setup() {
  Serial.begin(115200);
  drivers_init(); // Инициализация пинов
  // Заданная последовательность маршрута
  int route[] = {3, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1};
  int length = sizeof(route) / sizeof(route[0]);

//   linefollow(50, false);
//   turnright(50);
// //подъём
//   linefollow(50, false);
//   linefollow(50, true);// срабатывает из-за щели закоменть если её не будет
//   delay(500);
// //проезд
//   linefollow(50, true);
//   linefollow(50, true);
//   linefollow(50, true);
//   delay(500);
// //спуск
//   linefollow(30, true);
//   linefollow(30, true);// срабатывает из-за щели закоменть если её не будет
//   delay(500);
//   linefollow(30, true);
//   adjust(30, false, 300);
//   turnright(50);
//   linefollow(30, false);


  //       //до рампы
  // linefollow(50, false);
  // delay(100);
  // linefollow(50, false);
  // delay(100);
  // linefollow(50, false);
  // delay(100);
  // linefollow(40, false);
  // turnright(50);
  
  // // рампа
  //   linefollow(50, false);
  //   linefollow(50, true);
  //   linefollow(50, true);
  //   linefollow(50, true);
  //   linefollow(50, true);
  //   adjust(40,true,2100);
  //   delay(1000);
  //   linefollow(50, false);
  // // взять
  //     taketube(50, 600);
  //     turnaround(50);
  //     adjust(50,false, 400);
  //     delay(1000);
  //     linefollow(50, true);
  //     linefollow(50, true);
  //     linefollow(50, true);
  //     linefollow(30, true);
  //     adjust(40,true,1300);
  //     adjust(40,false,400);
  //     delay(1000);
  // // финиш
  // turnright(50);
  // delay(300);
  // linefollow(50, false);
  // delay(300);
  // linefollow(50, false);
  // delay(300);
  // linefollow(50, false);
  // delay(300);
  // linefollow(50, false);
  // delay(1000);
  // placetube(50, 0);

//1
//  linefollow(50, false);
//  linefollow(50, false);
//  turnleft(50);
//  taketube(50, false, 600); 
//  turnright(50);
//  linefollow(50, false);
//  turnleft(50);
//  linefollow(50, false);
//  linefollow(50, false);
//  linefollow(50, false);
//  linefollow(50, false);
//  linefollow(50, false);
//  linefollow(50, false);
//  linefollow(50, false);
//  placetube(50, 200);

// //2
//  turnaroundtoback(50); // тут будет сталкновение
//   linefollow(50, false);
//   linefollow(50, false);
//   linefollow(50, false);
//   linefollow(50, false);
//   turnleft(50);
//   // рампа
//     adjust(50, false, 200);
//     linefollow(50, true);
//     delay(500);
//     linefollow(50, true);
//     delay(500);
//     linefollow(50, true);
//     adjust(50, true, 300);
//     taketubeEncoder(50, 300);
//     turnaround(50);
//     linefollow(50, true);
//     //спуск
//     adjust(40,true,1800);
//     delay(1000);
//     linefollow(50, false);
//      // до посадки
//     turnright(50);
//     linefollow(50, false);
//     linefollow(50, false);
//     linefollow(50, false);
//     turnright(50);
//     linefollow(50, false);
//     turnleft(50);
//     linefollow(50, false);
//     placetube(50,200);

  // 1
  
  
  linefollow(40, true);
  linefollow(50,false);
  linefollow(50,false);
  linefollow(50,false);
  placetube(50, 0);

}



void loop() {
  
}

// Выполняет маршрут на основе кодов движения
void executeRoute(const int* sequence, int length, int power) {
  for (int i = 0; i < length; ++i) {
    switch (sequence[i]) {
      case 1:
        Serial.println("Движение вперед");
        linefollow(power, false);
        delay(100);
        break;
      case 2:
        Serial.println("Поворот налево");
        turnleft(power);
        delay(100);
        break;
      case 3:
        Serial.println("Поворот направо");
        turnright(power);
        delay(100);
        break;
      case 4:
        Serial.println("Разворот на месте");
        turnaround(power);
        delay(100);
        break;
    }
  }
}


// servo2_write(-90); нижний серво (0 НАЗАД, 180 ВПЕРЁД)
//servo1_rotate(-1, 50, 90); идеальное открытие
//  servo1_rotate(1, 50, 200);идеал закр