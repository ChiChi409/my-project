/**
  * @file    key.c
  * @brief   按键驱动（支持多按键检测，低电平有效）
  * @note    使用方法：在定时器中断中调用key_tick()，主循环中调用key_getnum()获取按键值
  *          按键硬件连接：PC4、PC3，按下为低电平
  */

#include "main.h"

/* 全局变量：存储检测到的按键值，0表示无按键 */
uint8_t key_num;

/**
  * @brief  获取按键值（主循环调用）
  * @retval 按键值：0=无按键，1=按键1(PC4)，2=按键2(PC3)
  * @note   读取后自动清零，防止重复触发
  */
uint8_t key_getnum(void)
{
	uint8_t Temp;
	if (key_num)
	{
		Temp = key_num;
		key_num = 0;  // 清零，表示已处理
		return Temp;
	}
	return 0;
}

/**
  * @brief  读取按键硬件状态（低电平有效）
  * @retval 0:无按键 1:PC4按下 2:PC3按下
  */
uint8_t key_getstate(void)
{
    // 检测PC3是否按下（GPIO_PIN_RESET=低电平=按下）
    if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_4) == GPIO_PIN_RESET)
    {
        return 1;
    }
    // 检测PC4是否按下
    if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_3) == GPIO_PIN_RESET)
    {
        return 2;
    }

    return 0;
}

/**
  * @brief  按键扫描定时器（需在定时器中断中周期调用）
  * @note   每2个调用周期检测一次，实现消抖和边沿检测
  *         检测到按键释放边沿时，记录按键值到key_num
  *         建议调用周期：5-10ms（消抖时间10-20ms）
  */
void key_tick(void)
{ 
	static uint8_t Count;           // 计数器，用于分频
	static uint8_t CurrState, PrevState;  // 当前状态、上一次状态

	Count++;
	if (Count >= 2)
	{
		Count = 0;

		PrevState = CurrState;           // 保存上一次状态
		CurrState = key_getstate();      // 读取当前状态

		// 下降沿检测：当前无按键 且 上次有按键 → 按键释放瞬间
		if (CurrState == 0 && PrevState != 0)
		{
			key_num = PrevState;         // 记录按键值
		}
	}
}
