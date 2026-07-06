#include "extern.h"

#define speed_coef 4.12f   // 编码器计数转速度的系数
#define standard_distance 50.0f  // 期望跟随距离 cm

/* 全局变量 */
float servo_turn_angle = 0.0f;
float base_speed = 17;
float turn_speed = 0;
float p = 0.3;
float K = 0.7;  // 转向控制增益
    
/**
 * @brief  距离判断，过近停车，否则用固定速度
 */
uint8_t distance_control(void)
{
    /* 距离过近，直接停车 */
    if (openmv_data.distance < standard_distance) {
        motor_setspeed(1, 0);
        motor_setspeed(2, 0);
        base_speed = 0;
        return 1;  /* 太近，已停车 */
    }

    base_speed = 28.0f;  /* 固定速度 */
    return 0;  /* 正常 */
}

/**
 * @brief  转向控制，根据横向偏差控制舵机
 */
void servo_turn_control(int16_t x_err)
{
    servo_turn_angle = K * x_err;
    if (servo_turn_angle < -20) servo_turn_angle = -15;
    if (servo_turn_angle > 20)  servo_turn_angle = 15;
    servo_angle_control((int16_t)servo_turn_angle);
}

/**
 * @brief  开环速度控制，左右轮同速，直接用 base_speed 驱动
 */
void speed_control(void)
{
    turn_speed=p * openmv_data.x_error;
    if(turn_speed>20) turn_speed=15;
    if(turn_speed<-20) turn_speed=-15;
    motor_setspeed(1, (int16_t)base_speed-(int16_t)turn_speed);
    motor_setspeed(2, (int16_t)base_speed+(int16_t)turn_speed);
}

/**
 * @brief  TIM1 定时器回调，10ms 周期
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1)
    {
       task_control();
		
    }
}
