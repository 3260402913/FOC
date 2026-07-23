#ifndef LED_DRIVER_H_
#define LED_DRIVER_H_

#include "main.h"

/***** Led_Driver *****/
#define LED_GPIO_CLK_ENABLE() __HAL_RCC_GPIOF_CLK_ENABLE()

#define LED_PORT GPIOF
#define LED_PIN GPIO_PIN_6
/***** Led_Driver *****/


void Led_Init(void);
void Led_On(void);
void Led_Off(void);
void Led_Toggle(void);

#endif
