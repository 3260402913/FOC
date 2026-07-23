#ifndef _IIC_H_
#define _IIC_H_

#include "stm32f4xx_hal.h"

#include "Bsp_Timer.h"
/**************************软件IIC******************************/

// 修改这里
#define IIC_GPIO_CLK_ENABLE() __HAL_RCC_GPIOB_CLK_ENABLE()
#define SOFT_IIC_PORT GPIOB
#define SOFT_IIC_SCL GPIO_PIN_6
#define SOFT_IIC_SDA GPIO_PIN_7
//修改这里

//写电平
#define IIC_WRITE_BIT(port, pin, x) HAL_GPIO_WritePin(port, pin, ((x) ? GPIO_PIN_SET : GPIO_PIN_RESET))

// 读电平
#define IIC_READ_BIT(port, pin) HAL_GPIO_ReadPin(port, pin)

//延时
#define IIC_DELAY_US(x) MyDelay_us(x)

//无需修改
#define W_SOFT_IIC_SCL(x)                              \
    do                                                 \
    {                                                  \
        IIC_WRITE_BIT(SOFT_IIC_PORT, SOFT_IIC_SCL, x); \
        IIC_DELAY_US(10);                              \
    } while (0)
#define W_SOFT_IIC_SDA(x)                              \
    do                                                 \
    {                                                  \
        IIC_WRITE_BIT(SOFT_IIC_PORT, SOFT_IIC_SDA, x); \
        IIC_DELAY_US(10);                              \
    } while (0)

#define R_SOFT_IIC_SDA (IIC_READ_BIT(SOFT_IIC_PORT, SOFT_IIC_SDA))

void SOFT_IIC_Init(void);
void SOFT_IIC_Start(void);
void SOFT_IIC_Stop(void);
void SOFT_IIC_Send_Byte(uint8_t Data);
uint8_t SOFT_IIC_Receive_Byte(void);
void SOFT_IIC_SendAck(uint8_t Ack);
uint8_t SOFT_IIC_Receive_Ack(void);

/**************************软件IIC******************************/

#endif
