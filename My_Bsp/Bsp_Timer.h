#ifndef _BSP_TIMER_H_
#define _BSP_TIMER_H_

#include "stm32f4xx_it.h"
// #include "stm32f1xx_hal_tim.h"
#include "main.h"

#define MYDELAY_TIMER_HANDLE htim6

/**
 * @brief  MyDelay_us - 基于32位定时器构造的微秒延时函数
 * @note   注意计数值溢出
 * @param  us - 微秒值
 * @retval None
 */
void MyDelay_us(uint16_t us);

/**
 * @brief  MyDelay_ms - 基于32位定时器构造的毫秒延时函数
 * @note   注意计数值溢出
 * @param  ms - 微秒值
 * @retval None
 */
void MyDelay_ms(uint16_t ms);

/**
 * @brief  Timer1_CallBack - Timer1中断回调函数
 * @note   Nnoe
 * @param  None
 * @retval None
 */
void Timer1_CallBack(void);

/**
 * @brief  Timer2_CallBack - Timer2中断回调函数
 * @note   Nnoe
 * @param  None
 * @retval None
 */
void Timer2_CallBack(void);

/**
 * @brief  Timer3_CallBack - Timer3中断回调函数
 * @note   Nnoe
 * @param  None
 * @retval None
 */
void Timer3_CallBack(void);

#endif
