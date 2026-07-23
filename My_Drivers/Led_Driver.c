#include "Led_Driver.h"                  // Device header

/**
 * @brief  LED初始化
 * @note   如果更换硬件电路，注意修改GPIO的初始上下拉状态
 * @param  None
 * @retval None
 */
void Led_Init(void){
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* GPIO Ports Clock Enable */
    LED_GPIO_CLK_ENABLE();

    /*Configure GPIO pin */
    GPIO_InitStruct.Pin = LED_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED_PORT, &GPIO_InitStruct);

    Led_Off();
}

/**
 * @brief  LED打开
 * @note   None
 * @param  None
 * @retval None
 */
void Led_On(void){
    HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_RESET);
}

/**
 * @brief  LED关闭
 * @note   None
 * @param  None
 * @retval None
 */
void Led_Off(void){
    HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_SET);
}

/**
 * @brief  LED翻转
 * @note   None
 * @param  None
 * @retval None
 */
void Led_Toggle(void){
    HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
}
