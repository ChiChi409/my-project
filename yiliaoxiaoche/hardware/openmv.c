#include "extern.h"

extern UART_HandleTypeDef huart1;
#include "stdio.h"
/* 全局变量定义 */
volatile OpenMV_Data_t openmv_data = {0};   /* volatile: 中断写入, 主循环读取 */
uint8_t openmv_rx_buf[32] = {0};
uint8_t openmv_rx_index = 0;
volatile uint8_t uart1_rx_byte = 0;         /* USART1 中断接收单字节缓冲 */
volatile uint8_t openmv_rx_flag = 0;        /* 接收状态标志: 0=等待包头, 1=正在接收 */
int16_t  found;
int16_t  x_error;
int16_t  distance;

/* 超时相关 */
static uint32_t openmv_frame_tick = 0;      /* 帧起始时刻(tick) */
#define OPENMV_FRAME_TIMEOUT_MS  50         /* 帧超时时间(ms), 超过则丢弃当前帧 */


/**
 * @brief  解析OpenMV发送的数据包
 * @param  str: 接收到的字符串(不含包头'['和包尾']')
 *         示例: "1,-20,150" 表示检测到tag, 左偏20像素, 距离150cm
 *         示例: "0,0,0"     表示未检测到tag
 */
static void openmv_parse_data(char *str)
{

    /* 解析三个字段, 检查返回值确保全部成功 */
    if (sscanf(str, "%hd,%hd,%hd", &found, &x_error, &distance) == 3) {
        openmv_data.found    = found;
        openmv_data.x_error  = x_error;
        openmv_data.distance = distance;
    }
    /* 解析失败则丢弃本帧, openmv_data 保持上次有效值 */
}


/**
 * @brief  OpenMV串口接收状态机 (在USART1中断回调中逐字节调用)
 * @param  data: 当前接收到的1个字节
 *
 * 协议格式: [found,x_error,distance]
 * 状态机:  等待'[' → 收数据 → ']'触发解析 → 回到等待
 */
void openmv_uart_receive(uint8_t data)
{
    switch (data) {

    case '[':
        /* 包头: 开始一帧 */
        openmv_rx_index = 0;
        openmv_rx_flag  = 1;
        openmv_frame_tick = HAL_GetTick();   /* 记录帧起始时刻 */
        break;

    case ']':
        /* 包尾: 一帧完成 */
        if (openmv_rx_flag && openmv_rx_index > 0) {
            openmv_rx_buf[openmv_rx_index] = '\0';
            openmv_parse_data((char *)openmv_rx_buf);
        }
        openmv_rx_flag  = 0;
        openmv_rx_index = 0;
        break;

    default:
        /* 普通数据字节 */
        if (!openmv_rx_flag) {
            break;  /* 未收到包头, 忽略 */
        }
        if (openmv_rx_index < sizeof(openmv_rx_buf) - 1) {
            openmv_rx_buf[openmv_rx_index++] = data;
        } else {
            /* 缓冲区溢出, 丢弃此帧 */
            openmv_rx_flag  = 0;
            openmv_rx_index = 0;
        }
        break;
    }
}


/**
 * @brief  超时检测 (在main循环中周期性调用)
 *
 * 如果收到'['后超过 OPENMV_FRAME_TIMEOUT_MS 未收到']',
 * 则认为帧传输中断, 复位状态机等待下一帧。
 */
void openmv_poll(void)
{
    if (openmv_rx_flag) {
        if (HAL_GetTick() - openmv_frame_tick >= OPENMV_FRAME_TIMEOUT_MS) {
            /* 超时, 丢弃不完整的帧 */
            openmv_rx_flag  = 0;
            openmv_rx_index = 0;
        }
    }
}
//中断回调函数, USART1接收完成后调用
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1) {
        openmv_uart_receive(uart1_rx_byte);
        HAL_UART_Receive_IT(&huart1, (uint8_t *)&uart1_rx_byte, 1);
    }
}
