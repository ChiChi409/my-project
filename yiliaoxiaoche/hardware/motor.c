#include "main.h"
#include "tim.h"

void pwm_setcompare1(uint16_t compare)
{
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, compare);
}

void pwm_setcompare2(uint16_t compare)
{
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, compare);
}

void motor_setspeed(uint8_t n, int16_t speed)
{
	if (n == 1)
	{
		if (speed >=0)
		{
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_SET);
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);
			pwm_setcompare2(speed);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_RESET);
			pwm_setcompare2(-speed);
		}                 
	}
	else if (n == 2)
	{
		if (speed >= 0)
		{
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET);
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET);
			pwm_setcompare1(speed);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_RESET);
			pwm_setcompare1(-speed);
		}
	}
}
