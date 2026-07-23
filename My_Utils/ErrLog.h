#ifndef ERRLOG_H_
#define ERRLOG_H_

#include <stdbool.h>
#include <stdarg.h>
#include <stdio.h>

// #include "FreeRTOSConfig.h"
// #include "FreeRTOS.h"
// #include "task.h"
// #include "queue.h"
// #include "semphr.h"
// #include "portmacro.h"
// #include "timers.h"

#include "main.h"
#include "gpio.h"

/***** 本文件所有的函数都是基于Log_Print实现的，如果LOG方式改变，需修改Log_Print函数 *****/

/**
 * @brief  Err_Log_Report - 错误日志输出
 * @note   自动在日志前添加 "[err]" 前缀
 *         线程安全，可在多个任务中调用
 * @param  fmt : printf 风格格式字符串
 * @param  ... : 可变参数
 * @retval None
 */
void Err_Log_Report(const char *fmt, ...);

/**
 * @brief  Log_Report - 普通日志输出
 * @note   线程安全,适用于普通调试信息打印
 * @param  fmt : printf 风格格式字符串
 * @param  ... : 可变参数
 * @retval None
 */
void Log_Report(const char *fmt, ...);

/**
 * @brief  ErrCheck_Port - 检查一个port是不是GPIOA、GPIOB、GPIOC、GPIOD里面的
 * @note   Nnoe
 * @param  ThisPort:GPIO组 地址
 * @retval bool: true-1 正常; false-0 错误
 */
bool ErrCheck_Port(GPIO_TypeDef *ThisPort);

/**
 * @brief  ErrCheck_Pin - 检查一个pin是不是GPIO_PIN_0-GPIO_PIN_15里面的
 * @note   Nnoe
 * @param  ThisPin:GPIO pin 地址
 * @retval bool: true-1 正常; false-0 错误
 */
bool ErrCheck_Pin(uint16_t ThisPin);

/**
 * @brief  System_Check_Status - 检查系统资源配置是否正常
 * @note   None
 * @param  xReturn:系统资源配置的返回值
 * @param  name:名称
 * @retval None
 */
bool System_Check_Status(HAL_StatusTypeDef xReturn, const char *name);

// /**
//  * @brief  Dynamic_Task_Check_Status - 检查动态创建的任务是否正常
//  * @note   None
//  * @param  xReturn:创建任务的返回值
//  * @param  name:名称
//  * @retval None
//  */
// bool Dynamic_Task_Check_Status(BaseType_t xReturn, const char *name);

// /**
//  * @brief  Static_Task_Check_Status - 检查静态创建的任务是否正常
//  * @note   None
//  * @param  xReturn:创建任务的返回值
//  * @param  name:名称
//  * @retval None
//  */
// bool Static_Task_Check_Status(TaskHandle_t xReturn, const char *name);

// /**
//  * @brief  Queue_Check_Status - 检查创建队列
//  * @note   None
//  * @param  xReturn:创建队列的返回值
//  * @param  name:队列名称
//  * @retval None
//  */
// bool Queue_Check_Status(QueueHandle_t xReturn, const char *name);

// /**
//  * @brief  SoftTimers_Check_Status - 检查软件定时器创建
//  * @note   None
//  * @param  xReturn:创建软件定时器的返回值
//  * @param  name:队列名称
//  * @retval None
//  */
// bool SoftTimers_Check_Status(TimerHandle_t xReturn, const char *name);

// /**
//  * @brief  OSReturn_Check_Status - 检查返回值是否成功
//  * @note   None
//  * @param  xReturn:普通类型的返回值
//  * @param  name:队列名称
//  * @retval None
//  */
// bool OSReturn_Check_Status(BaseType_t xReturn, const char *name);

#endif
