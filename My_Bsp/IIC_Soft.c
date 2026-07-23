#include "IIC_Soft.h"

void SOFT_IIC_Init(void)
{
    IIC_GPIO_CLK_ENABLE();
    GPIO_InitTypeDef GPIOInitStruct;
    GPIOInitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIOInitStruct.Pin = SOFT_IIC_SCL | SOFT_IIC_SDA;
    GPIOInitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(SOFT_IIC_PORT, &GPIOInitStruct);

    IIC_WRITE_BIT(SOFT_IIC_PORT, SOFT_IIC_SCL | SOFT_IIC_SDA, 1); // 置高电平
}

void SOFT_IIC_Start(void)
{
    W_SOFT_IIC_SDA(1);
    W_SOFT_IIC_SCL(1);
    W_SOFT_IIC_SDA(0);
    W_SOFT_IIC_SCL(0);
}

void SOFT_IIC_Stop(void)
{
    W_SOFT_IIC_SDA(0);
    W_SOFT_IIC_SCL(1);
    W_SOFT_IIC_SDA(1);
}

void SOFT_IIC_Send_Byte(uint8_t Data)
{
    uint8_t i = 0;
    for (i = 0; i < 8; i++)
    {
        W_SOFT_IIC_SDA((Data & (0x80 >> i)));
        W_SOFT_IIC_SCL(1);
        W_SOFT_IIC_SCL(0);
    }
}

uint8_t SOFT_IIC_Receive_Byte(void)
{
    uint8_t i, Byte = 0x00;
    W_SOFT_IIC_SDA(1);
    for (i = 0; i < 8; i++)
    {
        W_SOFT_IIC_SCL(1);
        if (R_SOFT_IIC_SDA == 1)
        {
            Byte |= (0x80 >> i);
        }
        W_SOFT_IIC_SCL(0);
    }
    return Byte;
}

void SOFT_IIC_SendAck(uint8_t Ack)
{
    W_SOFT_IIC_SDA(Ack);
    W_SOFT_IIC_SCL(1);
    W_SOFT_IIC_SCL(0);
}

uint8_t SOFT_IIC_Receive_Ack(void)
{
    uint8_t Ack;
    W_SOFT_IIC_SDA(1);
    W_SOFT_IIC_SCL(1);
    Ack = R_SOFT_IIC_SDA;
    W_SOFT_IIC_SCL(0);
    return Ack;
}
