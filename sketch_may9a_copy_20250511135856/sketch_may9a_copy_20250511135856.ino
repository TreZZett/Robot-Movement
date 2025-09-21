// #include "drivers.h"

// int c = 0;  // переменная глобально, чтобы не сбрасывалась каждый раз

// void setup() {
//   Serial.begin(115200);
//   drivers_init();
// }

// int crossCount = 0;         // Счётчик перекрёстков
// bool onCross = false;       // Флаг, чтобы не считать перекрёсток несколько раз

// void loop() {
//   int s0 = sensor(0);
//   int s1 = sensor(1);

  
//   if (crossCount >= 3) {
//     motors(0, 0);
//     return;
//   }

//   // Обнаружен перекрёсток оба сенсора
//   if (s0 <= 20 && s1 <= 20) {
//     if (!onCross) {
//       crossCount++;      
//       onCross = true;    
//     }
//     motors(50, 50);       
//   } else {
//     onCross = false;     

//     // Следование по линии
//     if (s0 <= 20) {
//       motors(50, 0);     
//     } else if (s1 <= 20) {
//       motors(0, 50);      
//     } else {
//       motors(50, 50);    
//     }
//   }

//   delay(100);
// }


