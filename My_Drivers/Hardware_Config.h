// #ifndef _HARDWARE_CONFIG_H_
// #define _HARDWARE_CONFIG_H_

// #include <stdbool.h>
// #include <string.h>

// /***** Middlewares *****/
// #include "FreeRTOSConfig.h"
// #include "FreeRTOS.h"
// #include "timers.h"
// /***** Middlewares *****/

// /***** My_Bsp *****/
// #include "Bsp_Timer.h"
// #include "Bsp_Exti.h"
// #include "Bsp_Adc.h"
// /***** My_Bsp *****/

// typedef enum emType_SoftTimerID{
//     ADC_SoftTimerID = 0,
//     KeyScan_SoftTimerID,
//     LongPress_SoftTimerID,
//     Repeat_SoftTimerID,
//     PS2_SoftTimerID
// } emType_SoftTimerID;

// /***** Sys_Driver *****/
// #define GET_TIMETICK() HAL_GetTick()

// //定时器实现的 阻塞式 延时
// #define MY_WAIT_DELAY_US(x) MyDelay_us((x))
// #define MY_WAIT_DELAY_MS(x) MyDelay_ms((x))

// #define MY_ENTER_CRITICAL() taskENTER_CRITICAL()
// #define MY_EXIT_CRITICAL() taskEXIT_CRITICAL()
// /***** Sys_Driver *****/

// /***** Led_Driver *****/
// #define LED_GPIO_CLK_ENABLE() __HAL_RCC_GPIOC_CLK_ENABLE()

// #define LED_PORT GPIOC
// #define LED_PIN GPIO_PIN_13
// /***** Led_Driver *****/

// /***** Buzzer_Driver *****/
// #define BUZZER_GPIO_CLK_ENABLE() __HAL_RCC_GPIOC_CLK_ENABLE()

// #define BUZZER_PORT GPIOC
// #define BUZZER_PIN GPIO_PIN_14
// /***** Buzzer_Driver *****/

// /***** Encoder_Driver *****/
// #define ENCODER_GPIO_CLK_ENABLE() __HAL_RCC_GPIOB_CLK_ENABLE()

// #define ENCODER_A_PORT GPIOB
// #define ENCODER_A_PIN GPIO_PIN_4
// #define ENCODER_A_EXTI_IRQ EXTI4_IRQn
// #define ENCODER_A_PREEMPT 5 // 抢占优先级--数字小优先级高
// #define ENCODER_A_SUB 0     // 响应优先级--数字小优先级高

// #define ENCODER_B_PORT GPIOB
// #define ENCODER_B_PIN GPIO_PIN_5
// #define ENCODER_B_EXTI_IRQ EXTI9_5_IRQn
// #define ENCODER_B_PREEMPT 5 // 抢占优先级--数字小优先级高
// #define ENCODER_B_SUB 0     // 响应优先级--数字小优先级高
// /***** Encoder_Driver *****/

// /***** Key_Driver *****/
// #define KEY_GPIO_CLK_ENABLE() __HAL_RCC_GPIOB_CLK_ENABLE()

// #define KEY_PS2_PORT GPIOB
// #define KEY_PS2_PIN GPIO_PIN_3
// #define KEY_PS2_EXTI_IRQ EXTI3_IRQn
// #define KEY_PS2_PREEMPT 5 // 抢占优先级--数字小优先级高
// #define KEY_PS2_SUB 0     // 响应优先级--数字小优先级高

// #define KEY1_PORT GPIOB
// #define KEY1_PIN GPIO_PIN_9
// #define KEY1_EXTI_IRQ EXTI9_5_IRQn
// #define KEY1_PREEMPT 5      // 抢占优先级--数字小优先级高
// #define KEY1_SUB 0          // 响应优先级--数字小优先级高

// #define KEY2_PORT GPIOB
// #define KEY2_PIN GPIO_PIN_8
// #define KEY2_EXTI_IRQ EXTI9_5_IRQn
// #define KEY2_PREEMPT 5      // 抢占优先级--数字小优先级高
// #define KEY2_SUB 0          // 响应优先级--数字小优先级高

// // #define KEY3_PORT
// // #define KEY3_PIN

// // #define KEY4_PORT
// // #define KEY4_PIN

// /* ！！！！！注意！！！！！
// 当此宏=1时,代表:按键按下 IO检测为高电平
// 当此宏=0时,代表:按键按下 IO检测为低电平
// 硬件电路改变时 必须检查此配置!!!
// */
// #define KEY_PASS_IS_HIGH_LEVEL 0

// // key所占定时器的时间间隔,单位 ms
// #define KEY_TIMER_INTERVAL 10

// // key按下超过多少ms判定为"长按"
// #define KEY_LONG_PASS_THRESHOLD 1000
// /***** Key_Driver *****/

// /***** DHT11_Driver *****/
// #define DHT11_GPIO_CLK_ENABLE() __HAL_RCC_GPIOC_CLK_ENABLE()

// #define DHT11_PORT GPIOC
// #define DHT11_PIN GPIO_PIN_15

// //在DHT11通讯时 是否开启临界区保护
// #define DHT11_OPEN_CRITICAL 1

// /***** DHT11_Driver *****/

// /***** PS2_Driver *****/

// // ADC第几位通道保存,小心数组越界！！！
// #define PS2_X_ADC_NUM 0
// #define PS2_Y_ADC_NUM 1

// // PS2所判定高位低位的adc值,0-4096
// #define PS2_ADC_HIGH 4080
// #define PS2_ADC_LOW 10

// // PS2所占定时器的时间间隔,单位 ms
// #define PS2_TIMER_INTERVAL 100
// // PS2按下超过多少ms判定为"长按"
// #define PS2_LONG_THRESHOLD 1000

// /***** PS2_Driver *****/

// /***** AS608_Driver *****/

// #define AS608_GPIO_CLK_ENABLE() __HAL_RCC_GPIOA_CLK_ENABLE()
// #define TOUCH_PORT GPIOA
// #define TOUCH_PIN GPIO_PIN_1

// #define AS608_SHOW_X 2
// #define AS608_SHOW_Y 1

// /***** AS608_Driver *****/

// /***** Photosensitive_Driver *****/
// // ADC第几位通道保存
// #define PHOTOSENSITIVE_ADC_NUM 2
// /***** Photosensitive_Driver *****/

// /***** GP2Y1014_Driver *****/
// // ADC第几位通道保存
// #define GP2Y1014_ADC_NUM 3

// #define GP2Y1014_GPIO_CLK_ENABLE() __HAL_RCC_GPIOC_CLK_ENABLE()
// #define GP2Y1014_PORT GPIOC
// #define GP2Y1014_PIN GPIO_PIN_15

// /***** GP2Y1014_Driver *****/
// #endif

