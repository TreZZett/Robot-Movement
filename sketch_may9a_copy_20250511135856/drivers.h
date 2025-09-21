#include <ESP32Servo.h>


#ifndef DRIVERS_H
#define DRIVERS_H

#define ENCODER_PIN1 26
#define ENCODER_PIN2 27

#define MOTORL_PIN1 4
#define MOTORL_PIN2 2
#define MOTORR_PIN1 19
#define MOTORR_PIN2 18
#define SENSOR0_PIN 35
#define SENSOR1_PIN 33

#define SENSOR0_MIN 50
#define SENSOR0_MAX 2650  
#define SENSOR1_MIN 30
#define SENSOR1_MAX 2550

#define SERVO1_PIN 21
#define SERVO2_PIN 22

int sensor(int number);
void linefollow(int power);
void drivers_init();
void motors(int power_l, int power_r);
void servo1_rotate(int direction, int speed_percent, int duration_ms);
void servo2_write(int angle);

#endif
