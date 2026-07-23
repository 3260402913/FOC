#include "AS5600_Driver.h"

/**
 * @brief  AS5600_Soft_ReadReg16 - 软件IIC读取AS5600连续两字节寄存器
 * @note   先写寄存器地址，再重复起始条件读取高低字节
 * @param  reg : 高字节寄存器地址，低字节默认为 reg+1
 * @retval uint16_t : 读取到的16位数据
 */
static uint16_t AS5600_Soft_ReadReg16(uint8_t reg)
{
    uint8_t H, L;

    SOFT_IIC_Start();
    SOFT_IIC_Send_Byte(AS5600_ADDR_W);
    SOFT_IIC_Receive_Ack();
    SOFT_IIC_Send_Byte(reg);
    SOFT_IIC_Receive_Ack();

    SOFT_IIC_Start();
    SOFT_IIC_Send_Byte(AS5600_ADDR_R);
    SOFT_IIC_Receive_Ack();
    H = SOFT_IIC_Receive_Byte();
    SOFT_IIC_SendAck(1);
    L = SOFT_IIC_Receive_Byte();
    SOFT_IIC_SendAck(0);
    SOFT_IIC_Stop();

    return ((uint16_t)H << 8) | L;
}

/**
 * @brief  AS5600_Soft_ReadRawAngle - 软件IIC读取原始角度
 * @note   None
 * @param  None
 * @retval uint16_t : 原始角度值 (0~4095，对应 0°~360°)
 */
uint16_t AS5600_Soft_ReadRawAngle(void)
{
    return AS5600_Soft_ReadReg16(AS5600_REG_RAW_ANGLE_H);
}

/**
 * @brief  AS5600_Soft_ReadAngle - 软件IIC读取滤波后角度
 * @note   None
 * @param  None
 * @retval uint16_t : 滤波后角度值 (0~4095，对应 0°~360°)
 */
uint16_t AS5600_Soft_ReadAngle(void)
{
    return AS5600_Soft_ReadReg16(AS5600_REG_ANGLE_H);
}
