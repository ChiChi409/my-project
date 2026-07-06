#include "extern.h"

#define speed_coef 4.12f   // 编码器计数转速度的系数
#define standard_distance 40.0f  // 期望跟随距离 cm

/* 全局变量 */
float servo_turn_angle = 0.0f;
float base_speed = 0;

float K = 0.5;  // 转向控制增益

/* PID 实例 */
pid_t left_speedpid = {
    .kp = 0.05f, .ki = 0.1f, .kd = 0.0f,
    .outmax = 20, .outmin = -20, .outoffset = 0,
    .errorintmax = 5000.0f, .errorintmin = -5000.0f
};

pid_t right_speedpid = {
    .kp = 0.05f, .ki = 0.1f, .kd = 0.0f,
    .outmax = 20, .outmin = -20, .outoffset = 0,
    .errorintmax = 5000.0f, .errorintmin = -5000.0f
};

pid_t distance_pid = {
    .kp = 2.0f, .ki = 0.05f, .kd = 0.5f,
    .outmax = 100.0f, .outmin = -50.0f, .outoffset = 0,
    .errorintmax = 500.0f, .errorintmin = -500.0f
};

/**
 * @brief  距离PID控制，输出目标速度
 */
uint8_t distance_control(void)
{
    /* 距离过近，直接停车 */
    if (openmv_data.distance < standard_distance) {
        motor_setspeed(1, 0);
        motor_setspeed(2, 0);
        pid_position_init(&distance_pid);
        pid_position_init(&left_speedpid);
        pid_position_init(&right_speedpid);
        base_speed = 0;
        return 1;  /* 太近，已停车 */
    }

    distance_pid.target = standard_distance;
    distance_pid.actual = (float)openmv_data.distance;
    pid_position_update(&distance_pid);

    /* 距离越远(error越负) → 输出越正 → 速度越快 */
    base_speed = -distance_pid.out;
    if (base_speed < 0) base_speed = 0;
    return 0;  /* 正常 */
}

/**
 * @brief  转向控制，根据横向偏差控制舵机
 */
void servo_turn_control(int16_t x_err)
{
    servo_turn_angle = K * x_err;
    if (servo_turn_angle < -15) servo_turn_angle = -15;
    if (servo_turn_angle > 15)  servo_turn_angle = 15;
    servo_angle_control((int16_t)servo_turn_angle);
}

/**
 * @brief  速度PID控制，左右轮同速
 */
void speed_control(void)
{
    /* 目标速度为0时直接停车，不走PID（防止惯性导致反转） */
    if (base_speed <= 0) {
        motor_setspeed(1, 0);
        motor_setspeed(2, 0);
        pid_position_init(&left_speedpid);
        pid_position_init(&right_speedpid);
        return;
    }

    left_speedpid.target = base_speed;
    left_speedpid.actual = encoder_get(1) * speed_coef;
    pid_position_update(&left_speedpid);

    right_speedpid.target = base_speed;
    right_speedpid.actual = encoder_get(2) * speed_coef;
    pid_position_update(&right_speedpid);

    motor_setspeed(1, (int16_t)left_speedpid.out);
    motor_setspeed(2, (int16_t)right_speedpid.out);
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
