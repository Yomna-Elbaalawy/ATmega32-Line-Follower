#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>

#define MOTOR_MAX_SPEED 255

void motor_init(void);
void motor_set_speed(int16_t left_speed, int16_t right_speed);
void motor_stop(void);

#endif
