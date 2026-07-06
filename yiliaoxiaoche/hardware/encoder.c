#include "main.h"
#include "extern.h"


int16_t encoder_get(uint8_t n)
{
	int16_t Temp;
	if (n == 1)
	{
		Temp = (int16_t)__HAL_TIM_GET_COUNTER(&htim2);
		__HAL_TIM_SET_COUNTER(&htim2, 0);
		return Temp;
	}
	else if (n == 2)
	{
		Temp = (int16_t)__HAL_TIM_GET_COUNTER(&htim4);
		__HAL_TIM_SET_COUNTER(&htim4, 0);
		return Temp;
	}
	return 0;
}
