// #ifndef NAVIGATION_H
// #define NAVIGATION_H

// #include "drivers.h"
// #include "movement.h"

// int x_begin = 1;
// int y_begin = 1;
// int direction = 1;

// void rotate_to(int new_direction) {
//     int diff = (new_direction - direction + 4) % 4;
//     if (diff == 1) right(85);
//     else if (diff == 2) turn_around(85);
//     else if (diff == 3) left(85);
//     direction = new_direction;
// }

// void move_forward(int steps) {
//     for (int i = 0; i < steps; i++) {
//         motors(50, 50);
//         delay(500);
//         if_cross(40);
//     }
// }

// void navigation(int x, int y) {
//     int dx = x - x_begin;
//     int dy = y - y_begin;

//     if (dx > 0) {
//         rotate_to(1); 
//         move_forward(dx);
//         x_begin += dx;
//     }
//     else if (dx < 0) {
//         rotate_to(3);
//         move_forward(-dx);
//         x_begin += dx;
//     }

//     if (dy > 0) {
//         rotate_to(2);
//         move_forward(dy);
//         y_begin += dy;
//     }
//     else if (dy < 0) {
//         rotate_to(0);
//         move_forward(-dy);
//         y_begin += dy;
//     }
// }




// #endif