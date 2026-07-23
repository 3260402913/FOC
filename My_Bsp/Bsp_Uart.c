#include "Bsp_Uart.h"

uint8_t rx_buf;

/**
 * @brief  重定向c库函数 printf到UART
 * @note   Nnoe
 * @param  None
 * @retval None
 */
int fputc(int ch, FILE* f)
{
	uint8_t chr = ch;
    return (BSP_UART1_Send(&chr, 1000) == HAL_OK) ? chr : EOF;
}

/**
 * @brief  重定向c库函数 getchar\scanf到UART
 * @note   Nnoe
 * @param  None
 * @retval None
 */
int fgetc(FILE* f)
{
    uint8_t ch = 0;
    BSP_UART1_Read(&ch,1000);
    return ch;
}

/**
 * @brief  HAL_UART_RxCpltCallback -  UART回调函数重定向
 * @note   Nnoe
 * @param  huart - 是哪个UART的句柄
 * @retval None
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        BSP_UART1_Send(&rx_buf,100);
        // HAL_UART_Transmit(&huart1, &rx_buf, 1, 100);
        HAL_UART_Receive_IT(&huart1, &rx_buf, 1);
    }
}

/**
 * @brief  Bsp_Uart_Init -  UART初始化
 * @note   Nnoe
 * @param  Nnoe
 * @retval None
 */
void Bsp_Uart_Init(void)
{
    HAL_UART_Receive_IT(&huart1, &rx_buf, 1);
}

