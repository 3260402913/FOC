#include "Bsp_Adc.h"

static uint16_t g_s_AdcValue[ADC_NUM];

/* ---------- 定时器句柄与配置 ---------- */
TimerHandle_t g_ADCTimerHandle = NULL;


static void ADC_SoftTimer_Callback(void);

/**
 * @brief  MyAdc_Init - ADC校准,并开启定时器
 * @note   adc扫描非连续 - 用规则组+DMA循环，需要定时HAL_ADC_Start_DMA
 * @param  hadc - adc句柄
 * @retval None
 */
void MyAdc_Init(ADC_HandleTypeDef *hadc)
{
    memset(g_s_AdcValue, 0, sizeof(g_s_AdcValue));

    HAL_ADCEx_Calibration_Start(hadc);//校准

    /* 创建 FreeRTOS 软件定时器（该定时器的回调在 Timer Service Task 中运行） */
    g_ADCTimerHandle = xTimerCreate("g_ADCTimerHandle",
                                    pdMS_TO_TICKS(ADC_TIMER_INTERVAL),
                                    pdTRUE,
                                    (void *)ADC_SoftTimerID,
                                    (TimerCallbackFunction_t)ADC_SoftTimer_Callback);
    SoftTimers_Check_Status(g_ADCTimerHandle, "g_ADCTimerHandle");

    /* 启动定时器 */
    BaseType_t xReturn = xTimerStart(g_ADCTimerHandle, 0);
    OSReturn_Check_Status(xReturn, "xTimerStart(g_ADCTimerHandle, 0)");
}

/**
 * @brief  ADC_SoftTimer_Callback - ADC回调 (FreeRTOS Timer 回调)
 * @note   由 MyAdc_Init 创建FreeRTOS 软件定时器以 ADC_TIMER_INTERVAL ms 周期调用
 * @param  None
 * @retval None
 */
static void ADC_SoftTimer_Callback(void)
{
    MyAdc_Update_DMA(ADC_HAND);
}

/**
 * @brief  MyAdc_Update_DMA - ADC DMA数据更新
 * @note   None
 * @param  hadc - adc句柄
 * @retval None
 */
void MyAdc_Update_DMA(ADC_HandleTypeDef *hadc)
{
    HAL_ADC_Start_DMA(hadc, (uint32_t *)g_s_AdcValue, ADC_NUM);
}

/**
 * @brief  MyAdc_Get_Value - 返回Adc数组地址
 * @note   None
 * @param  None
 * @retval uint16_t* - Adc数组地址
 */
uint16_t* MyAdc_Get_Value(void)
{
    uint16_t* p_myADCValue = NULL;
    p_myADCValue = g_s_AdcValue;
    return p_myADCValue;
}
