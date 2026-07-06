#ifndef __MOTOR_H
#define __MOTOR_H
#include "stdint.h"

void motor_setspeed(uint8_t n, int16_t speed);
void pwm_setcompare1(uint16_t compare);
void pwm_setcompare2(uint16_t compare);

#endif
