#include "extern.h"

void task_control(void)
{
    static uint8_t state = 0;

    switch (state) {

    case 0:  /* 正常跟随 */
        if (openmv_data.found != 1) {   // 先检查目标是否存在
            state = 1;
            break;
        }
        if (distance_control()) {       // 再检查距离是否过近
            break;
        }
        servo_turn_control(-(int16_t)openmv_data.x_error);         // 横向偏差 → 舵机转向
        speed_control();                                           // 速度PID → 电机PWM
        break;

    case 1:  /* 目标丢失，停车 */
        motor_setspeed(1, 0);
        motor_setspeed(2, 0);
        if (openmv_data.found == 1) {
            /* 重置所有PID，防止积分残留导致猛冲 */
            pid_position_init(&distance_pid);
            pid_position_init(&left_speedpid);
            pid_position_init(&right_speedpid);
            base_speed = 0;
            state = 0;  /* 目标恢复 */
        }
        break;
    default:
        state = 0;
        break;
    }
}

void task_run(void)
{
    /* TODO: 其他任务模式 */
}
