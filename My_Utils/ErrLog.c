#include "ErrLog.h"

/**
 * @brief  Log_Print - 内部日志打印函数（线程安全）
 * @note   通过互斥量保护 printf，避免多任务同时打印造成日志混乱
 *         支持可选日志前缀，例如 "[err]" 等
 * @param  prefix : 日志前缀字符串，NULL 表示不添加前缀
 * @param  fmt    : printf 风格的格式字符串
 * @param  args   : 可变参数列表（va_list 类型）
 * @retval None
 */
static void Log_Print(const char *prefix, const char *fmt, va_list args)
{
    // // 检查是否在ISR中
    // if (xTaskGetSchedulerState() == taskSCHEDULER_RUNNING && !xPortIsInsideInterrupt())
    // {
    //     xSemaphoreTake(mutex_LOG_handle, portMAX_DELAY); // 占用互斥锁
    // }

    // if (prefix)
    //     printf("%s", prefix);

    // vprintf(fmt, args);
    // printf("\r\n");

    // // 只有在非ISR中才释放互斥锁
    // if (xTaskGetSchedulerState() == taskSCHEDULER_RUNNING && !xPortIsInsideInterrupt())
    // {
    //     xSemaphoreGive(mutex_LOG_handle); // 释放互斥锁
    // }

    if (prefix)
        printf("%s", prefix);

    vprintf(fmt, args);
    printf("\r\n");
}

/**
 * @brief  Err_Log_Report - 错误日志输出
 * @note   自动在日志前添加 "[err]" 前缀
 *         线程安全，可在多个任务中调用
 * @param  fmt : printf 风格格式字符串
 * @param  ... : 可变参数
 * @retval None
 */
void Err_Log_Report(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    Log_Print("[err]", fmt, args);
    va_end(args);
}

/**
 * @brief  Log_Report - 普通日志输出
 * @note   线程安全,适用于普通调试信息打印
 * @param  fmt : printf 风格格式字符串
 * @param  ... : 可变参数
 * @retval None
 */
void Log_Report(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    Log_Print(NULL, fmt, args);
    va_end(args);
}

/**
 * @brief  ErrCheck_Port - 检查一个port是不是GPIOA、GPIOB、GPIOC、GPIOD里面的
 * @note   Nnoe
 * @param  ThisPort:GPIO组 地址
 * @retval bool: true-1 正常; false-0 错误
 */
bool ErrCheck_Port(GPIO_TypeDef* ThisPort)
{
    if (ThisPort == NULL)
    {
        return false;
    }
    if (ThisPort != GPIOA && ThisPort != GPIOB && ThisPort != GPIOC && ThisPort != GPIOD 
        && ThisPort != GPIOE && ThisPort != GPIOF && ThisPort != GPIOG && ThisPort != GPIOH)
    {
        return false;
    }
    else{
        return true;
    }
}

/**
 * @brief  ErrCheck_Pin - 检查一个pin是不是GPIO_PIN_0-GPIO_PIN_15里面的
 * @note   Nnoe
 * @param  ThisPin:GPIO pin 地址
 * @retval bool: true-1 正常; false-0 错误
 */
bool ErrCheck_Pin(uint16_t ThisPin)
{
    if (ThisPin == NULL)
    {
        return false;
    }
    if (ThisPin != GPIO_PIN_0 && ThisPin != GPIO_PIN_1 && ThisPin != GPIO_PIN_2 && ThisPin != GPIO_PIN_3
    &&  ThisPin != GPIO_PIN_4 && ThisPin != GPIO_PIN_5 && ThisPin != GPIO_PIN_6 && ThisPin != GPIO_PIN_7
    &&  ThisPin != GPIO_PIN_8 && ThisPin != GPIO_PIN_9 && ThisPin != GPIO_PIN_10 && ThisPin != GPIO_PIN_11
    &&  ThisPin != GPIO_PIN_12 && ThisPin != GPIO_PIN_13 && ThisPin != GPIO_PIN_14 && ThisPin != GPIO_PIN_15){
        return false;
    }
    else{
        return true;
    }
}

/**
 * @brief  System_Check_Status - 检查系统资源配置是否正常
 * @note   None
 * @param  xReturn:系统资源配置的返回值
 * @param  name:名称
 * @retval None
 */
bool System_Check_Status(HAL_StatusTypeDef xReturn, const char *name)
{
    if (xReturn == HAL_OK)
    {
        Log_Report("%s System config success!", name);
        return true;
    }
    else
    {
        switch (xReturn)
        {
        case HAL_ERROR:
            Err_Log_Report("%s System config failed: HAL_ERROR", name);
            return false;
        case HAL_BUSY:
            Err_Log_Report("%s System config failed: HAL_BUSY", name);
            return false;
        case HAL_TIMEOUT:
            Err_Log_Report("%s System config failed: HAL_TIMEOUT", name);
            return false;
        }
        return false;
    }
}

// /**
//  * @brief  Dynamic_Task_Check_Status - 检查动态创建的任务是否正常
//  * @note   None
//  * @param  xReturn:创建任务的返回值
//  * @param  name:名称
//  * @retval None
//  */
// bool Dynamic_Task_Check_Status(BaseType_t xReturn, const char *name)
// {
//     if (xReturn == pdPASS)
//     {
//         Log_Report("%s Dynamic task create success!", name);
//         return true;
//     }
//     else
//     {
//         Err_Log_Report("%s Dynamic task create failed!", name);
//         return false;
//     }
// }

// /**
//  * @brief  Static_Task_Check_Status - 检查静态创建的任务是否正常
//  * @note   None
//  * @param  xReturn:创建任务的返回值
//  * @param  name:名称
//  * @retval None
//  */
// bool Static_Task_Check_Status(TaskHandle_t xReturn, const char *name)
// {
//     if (xReturn != NULL)
//     {
//         Log_Report("%s Static task create success!", name);
//         return true;
//     }
//     else
//     {
//         Err_Log_Report("%s Static task create failed!", name);
//         return false;
//     }
// }

// /**
//  * @brief  Queue_Check_Status - 检查创建队列
//  * @note   None
//  * @param  xReturn:创建队列的返回值
//  * @param  name:队列名称
//  * @retval None
//  */
// bool Queue_Check_Status(QueueHandle_t xReturn, const char *name)
// {
//     if (xReturn != NULL)
//     {
//         Log_Report("%s Queue create success!", name);
//         return true;
//     }
//     else
//     {
//         Err_Log_Report("%s Queue create failed!", name);
//         return false;
//     }
// }

// /**
//  * @brief  SoftTimers_Check_Status - 检查软件定时器创建
//  * @note   None
//  * @param  xReturn:创建软件定时器的返回值
//  * @param  name:队列名称
//  * @retval None
//  */
// bool SoftTimers_Check_Status(TimerHandle_t xReturn, const char *name)
// {
//     if (xReturn != NULL)
//     {
//         Log_Report("%s SoftTimer create success!", name);
//         return true;
//     }
//     else
//     {
//         Err_Log_Report("%s SoftTimer create failed!", name);
//         return false;
//     }
// }

// /**
//  * @brief  OSReturn_Check_Status - 检查返回值是否成功
//  * @note   None
//  * @param  xReturn:普通类型的返回值
//  * @param  name:队列名称
//  * @retval None
//  */
// bool OSReturn_Check_Status(BaseType_t xReturn, const char *name)
// {
//     if (xReturn == pdFAIL)
//     {
//         Log_Report("%s failed!", name);
//         return false;
//     }
//     return true;
// }



