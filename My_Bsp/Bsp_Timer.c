#include "Bsp_Timer.h"
#include "tim.h"
/**
 * @brief  MyDelay_us - 基于32位定时器构造的微秒延时函数
 * @note   注意计数值溢出
 * @param  us - 微秒值
 * @retval None
 */
void MyDelay_us(uint16_t us)
{
    __HAL_TIM_SET_COUNTER(&MYDELAY_TIMER_HANDLE, 0);

    HAL_TIM_Base_Start(&MYDELAY_TIMER_HANDLE);

    while (__HAL_TIM_GET_COUNTER(&MYDELAY_TIMER_HANDLE) != us);

    HAL_TIM_Base_Stop(&MYDELAY_TIMER_HANDLE);
}

/**
 * @brief  MyDelay_ms - 基于32位定时器构造的毫秒延时函数
 * @note   注意计数值溢出
 * @param  ms - 微秒值
 * @retval None
 */
void MyDelay_ms(uint16_t ms)
{
    MyDelay_us(ms * 1000);
}

/**
 * @brief  Timer1_CallBack - Timer1中断回调函数
 * @note   Nnoe
 * @param  None
 * @retval None
 */
void Timer1_CallBack(void)
{

}

/**
 * @brief  Timer2_CallBack - Timer2中断回调函数
 * @note   Nnoe
 * @param  None
 * @retval None
 */
void Timer2_CallBack(void)
{
    
}

/**
 * @brief  Timer3_CallBack - Timer3中断回调函数
 * @note   Nnoe
 * @param  None
 * @retval None
 */
void Timer3_CallBack(void)
{

}
