#ifndef __CONTROL_H
#define __CONTROL_H

#include "main.h"
#include "pid.h"

/* 变量声明 */
extern float base_speed;
extern float servo_turn_angle;
extern float K;

/* PID 实例声明 */
extern pid_t distance_pid;
extern pid_t left_speedpid;
extern pid_t right_speedpid;

/* 函数声明 */
uint8_t distance_control(void);
void servo_turn_control(int16_t x_err);
void speed_control(void);

/* task 函数声明 */
void task_control(void);
void task_run(void);

#endif
