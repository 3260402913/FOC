#ifndef AS5600_DRIVER_H_
#define AS5600_DRIVER_H_

#include "stm32f4xx_hal.h"
#include "IIC_HW.h"
#include "IIC_Soft.h"
#define ANGLE_K (360/4095)
#define AS5600_ADDR      0x36
#define AS5600_ADDR_W   (AS5600_ADDR << 1)
#define AS5600_ADDR_R   (AS5600_ADDR_W | 1)

#define AS5600_REG_RAW_ANGLE_H  0x0C
#define AS5600_REG_RAW_ANGLE_L  0x0D
#define AS5600_REG_ANGLE_H      0x0E
#define AS5600_REG_ANGLE_L      0x0F

/* 硬件IIC读取原始角度 (0~4095) */
static inline uint16_t AS5600_HW_ReadRawAngle(void)
{
    uint8_t H = HW_IIC_ReadByte(AS5600_ADDR_W, AS5600_REG_RAW_ANGLE_H);
    uint8_t L = HW_IIC_ReadByte(AS5600_ADDR_W, AS5600_REG_RAW_ANGLE_L);
    return ((uint16_t)H << 8) | L;
}

/* 硬件IIC读取滤波后角度 (0~4095) */
static inline uint16_t AS5600_HW_ReadAngle(void)
{
    uint8_t H = HW_IIC_ReadByte(AS5600_ADDR_W, AS5600_REG_ANGLE_H);
    uint8_t L = HW_IIC_ReadByte(AS5600_ADDR_W, AS5600_REG_ANGLE_L);
    return ((uint16_t)H << 8) | L;
}

/* 软件IIC读取原始角度 (0~4095) */
uint16_t AS5600_Soft_ReadRawAngle(void);

/* 软件IIC读取滤波后角度 (0~4095) */
uint16_t AS5600_Soft_ReadAngle(void);

#endif
