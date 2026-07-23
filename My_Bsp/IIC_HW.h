#ifndef IIC_HW_H_
#define IIC_HW_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include "i2c.h"

#define HW_IIC_TIMEOUT 100
#define HW_IIC_HANDLE   hi2c1

/**
 * @brief  HW_IIC_SendByte - 硬件IIC发送一个字节
 * @param  hI2C - I2C句柄
 * @param  addr - 设备地址（左对齐，即 7bit << 1）
 * @param  reg  - 寄存器地址
 * @param  data - 要发送的数据
 * @retval HAL_StatusTypeDef
 */
static inline HAL_StatusTypeDef HW_IIC_SendByte(uint16_t addr, uint8_t reg, uint8_t data)
{
    uint8_t tmpbuf[2] = {reg, data};
    return HAL_I2C_Master_Transmit(&HW_IIC_HANDLE, addr, tmpbuf, 2, HW_IIC_TIMEOUT);
}

/**
 * @brief  HW_IIC_ReadByte - 硬件IIC读取一个字节
 * @param  addr - 设备地址（左对齐，即 7bit << 1）
 * @param  reg  - 寄存器地址
 * @retval 读取到的数据，失败时返回 0
 */
static inline uint8_t HW_IIC_ReadByte(uint16_t addr, uint8_t reg)
{
    uint8_t data = 0;

    if (HAL_I2C_Mem_Read(&HW_IIC_HANDLE, addr, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, HW_IIC_TIMEOUT) != HAL_OK)
    {
        return 0;
    }

    return data;
}

#endif
