#ifndef __OPENMV_H
#define __OPENMV_H

#include "main.h"

/* OpenMV 数据结构体 */
typedef struct {
    uint8_t  found;     /* 是否检测到tag (0/1) */
    int16_t  x_error;   /* X偏差 (正=右, 负=左) */
    int16_t  distance;  /* 距离 (cm) */
} OpenMV_Data_t;

/* 全局变量声明 */
extern volatile OpenMV_Data_t openmv_data;       /* volatile: 中断中写入, 主循环中读取 */
extern uint8_t openmv_rx_buf[32];
extern uint8_t openmv_rx_index;
extern volatile uint8_t uart1_rx_byte;  /* USART1 中断接收单字节缓冲 */

/* 函数声明 */
void openmv_uart_receive(uint8_t data);
void openmv_poll(void);                 /* 超时检测, 主循环中调用 */

#endif
