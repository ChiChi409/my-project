#ifndef __SERVO_H
#define __SERVO_H

#include "main.h"

void servo_init(int16_t base_pulse);
void servo_control(int16_t angle);
void servo_set_target(int16_t angle);
void servo_pid_control(void);
void servo_angle_control(int16_t angle);

#endif
