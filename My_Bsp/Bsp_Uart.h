#ifndef _BSP_UART_H_
#define _BSP_UART_H_

#include <stdbool.h>
#include <stdio.h>
#include "main.h"
#include "gpio.h"
#include "usart.h"
#include "stm32f4xx_hal_uart.h"

/**
 * @brief  Bsp_Uart_Init -  UART初始化
 * @note   Nnoe
 * @param  Nnoe
 * @retval None
 */
void Bsp_Uart_Init(void);

/**
 * @brief  BSP_UART1_Send - UART1发送一个字节
 * @param  byte - 数据缓冲区指针
 * @param  timeout  - 超时时间
 * @retval HAL_StatusTypeDef - 执行状态
 */
static inline HAL_StatusTypeDef BSP_UART1_Send(uint8_t *byte, uint16_t timeout)
{
    return HAL_UART_Transmit(&huart1, (uint8_t *)byte, 1, timeout);
}

/**
 * @brief  BSP_UART1_Read - UART1读取一个字节
 * @param  byte - 数据缓冲区指针
 * @param  timeout  - 超时时间
 * @retval HAL_StatusTypeDef - 执行状态
 */
static inline HAL_StatusTypeDef BSP_UART1_Read(uint8_t *byte, uint16_t timeout)
{
    return HAL_UART_Receive(&huart1, (uint8_t *)byte, 1, timeout);
}

// /**
//  * @brief  BSP_UART2_Send - UART2发送一个字节
//  * @param  byte - 数据缓冲区指针
//  * @param  timeout  - 超时时间
//  * @retval HAL_StatusTypeDef - 执行状态
//  */
// static inline HAL_StatusTypeDef BSP_UART2_Send(uint8_t *byte, uint16_t timeout)
// {
//     return HAL_UART_Transmit(&huart2, (uint8_t *)byte, 1, timeout);
// }

// /**
//  * @brief  BSP_UART2_Read - UART2读取一个字节
//  * @param  byte - 数据缓冲区指针
//  * @param  timeout  - 超时时间
//  * @retval HAL_StatusTypeDef - 执行状态
//  */
// static inline HAL_StatusTypeDef BSP_UART2_Read(uint8_t *byte, uint16_t timeout)
// {
//     return HAL_UART_Receive(&huart2, (uint8_t *)byte, 1, timeout);
// }

#endif
