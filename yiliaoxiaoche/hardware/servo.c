#include "extern.h"
extern float servo_turn_angle;  // 当前转向角度（定义在 control.c）
float servo_position = 1500;   // 当前舵机位置（PWM值）
float servo_output = 0;        // PID输出值
pid_t servo_pid = {
    .kp = 100.0f,
    .ki = 0.3f,
    .kd = 200.0f,
    .outmax = 500,
    .outmin = -500,
    .outoffset = 0
};
//设置角度，-15°~15°
//以角度来控制舵机转向
void servo_angle_control(int16_t angle)
{
    /* 限幅保护 ±15° */
    if (angle < -15) angle = -15;
    if (angle > 15)  angle = 15;
    //初始角度为90°对应1500us，转动范围±15°对应±500us
    int16_t compare = 1500 + (int16_t)(angle * 2000.0 / 180);
    __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_1, (uint16_t)compare);
}
