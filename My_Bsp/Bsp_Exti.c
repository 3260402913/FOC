#include "Bsp_Exti.h"

/**
 * @brief  重定向的EXTI回调函数
 * @note   None
 * @param  GPIO_Pin - 触发EXTI中断的引脚
 * @retval None
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    Led_On();
    Buzzer_On();
    if (GPIO_Pin == ENCODER_A_PIN)
    {
        if (GPIO_PIN_RESET == HAL_GPIO_ReadPin(ENCODER_A_PORT, ENCODER_A_PIN))
        {//消抖
            // 正方向A触发下降沿,B高电平
            if (GPIO_PIN_SET == HAL_GPIO_ReadPin(ENCODER_B_PORT, ENCODER_B_PIN))
            {
                int32_t Encoder_Count = Encoder_Get_Count();
                Encoder_Count++;
                Encoder_Input_Count(Encoder_Count);

                stType_Event event;
                event.type = EVENT_ENCODER_CW;
                event.data = 0;
                
                /* 从 ISR 发布事件到 EventBus 队列 */
                EventBus_PublishFromISR(&event, &xHigherPriorityTaskWoken);
            }
        }
    }

    if (GPIO_Pin == ENCODER_B_PIN)
    {
        if (GPIO_PIN_RESET == HAL_GPIO_ReadPin(ENCODER_B_PORT, ENCODER_B_PIN))
        { // 消抖
          // 反方向B触发下降沿,A高电平
            if (GPIO_PIN_SET == HAL_GPIO_ReadPin(ENCODER_A_PORT, ENCODER_A_PIN))
            {
                int32_t Encoder_Count = Encoder_Get_Count();
                Encoder_Count--;
                Encoder_Input_Count(Encoder_Count);

                stType_Event event;
                event.type = EVENT_ENCODER_CCW;
                event.data = 0;
                EventBus_PublishFromISR(&event, &xHigherPriorityTaskWoken);
            }
        }
    }

    //Key触发
    uint16_t ThisKey_Number = Key_GetNum();
    stType_KeyStruct *ThisKey = Key_GetKeyStruct();
    for(int i = 0; i < ThisKey_Number; i++)
    {
        if (GPIO_Pin == ThisKey[i].Pin)
        {
            /* ISR 安全：推入环形缓冲，保存触发的 key id */
            Key_IRQ_Push_ISR(i);
            xTimerResetFromISR(g_KeyScanTimerHandle, &xHigherPriorityTaskWoken);//一次性定时器
        }
    }
}
