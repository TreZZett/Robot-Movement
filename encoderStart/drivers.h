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

#define SENSOR0_MIN 90
#define SENSOR0_MAX 2200  
#define SENSOR1_MIN 50
#define SENSOR1_MAX 1800

int sensor(int number);
void drivers_init();
void motors(int power_l, int power_r);

#endif