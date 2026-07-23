#ifndef _BUZZER_DRIVER_H_
#define _BUZZER_DRIVER_H_

#include "main.h"

/***** Buzzer_Driver *****/
#define BUZZER_GPIO_CLK_ENABLE() __HAL_RCC_GPIOG_CLK_ENABLE()

#define BUZZER_PORT GPIOG
#define BUZZER_PIN GPIO_PIN_7
/***** Buzzer_Driver *****/

void Buzzer_Init(void);
void Buzzer_On(void);
void Buzzer_Off(void);
void Buzzer_Toogle(void);

#endif
