#include "Buzzer_Driver.h" // Device header

/**
 * @brief  Buzzer初始化
 * @note   如果更换引脚，需注意更换GPIO组RCC初始化
 * @note   如果更换硬件电路，注意修改GPIO的初始上下拉状态
 * @param  None
 * @retval None
 */
void Buzzer_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* GPIO Ports Clock Enable */
    BUZZER_GPIO_CLK_ENABLE();

    /*Configure GPIO pin */
    GPIO_InitStruct.Pin = BUZZER_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(BUZZER_PORT, &GPIO_InitStruct);

    Buzzer_Off();
}

/**
 * @brief  Buzzer打开
 * @note   None
 * @param  None
 * @retval None
 */
void Buzzer_On(void)
{
    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_SET);
}

/**
 * @brief  Buzzer关闭
 * @note   None
 * @param  None
 * @retval None
 */
void Buzzer_Off(void)
{
    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);
}

/**
 * @brief  Buzzer翻转
 * @note   None
 * @param  None
 * @retval None
 */
void Buzzer_Toogle(void)
{
    HAL_GPIO_TogglePin(BUZZER_PORT, BUZZER_PIN);
}




