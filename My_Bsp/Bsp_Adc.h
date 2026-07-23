#ifndef BSP_ADC_H_
#define BSP_ADC_H_

/***** Middlewares *****/
#include "FreeRTOSConfig.h"
#include "FreeRTOS.h"
#include "timers.h"
/***** Middlewares *****/

#include "stm32f1xx_hal.h"
#include "adc.h"


#define ADC_HAND (&hadc1)
#define ADC_NUM   4

// ADC扫描的时间间隔,单位 ms
#define ADC_TIMER_INTERVAL 10

extern TimerHandle_t g_ADCTimerHandle;

/**
 * @brief  MyAdc_Init - ADC校准
 * @note   adc扫描非连续 - 用规则组+DMA循环，需要定时HAL_ADC_Start_DMA
 * @param  hadc - adc句柄
 * @retval None
 */
void MyAdc_Init(ADC_HandleTypeDef *hadc);

/**
 * @brief  MyAdc_Update_DMA - ADC DMA数据更新
 * @note   None
 * @param  hadc - adc句柄
 * @retval None
 */
void MyAdc_Update_DMA(ADC_HandleTypeDef *hadc);

/**
 * @brief  MyAdc_Get_Value - 返回ADC数组地址
 * @note   None
 * @param  None
 * @retval uint16_t* - Adc数组地址
 */
uint16_t *MyAdc_Get_Value(void);

#endif
