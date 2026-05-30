#include "bsp_eeprom.h"

extern I2C_HandleTypeDef hi2c2;

#define EEPROM_PAGE  32   /* 32-byte page for AT24C32+ */

uint8_t AT24CXX_ReadByte(uint16_t addr)
{
    uint8_t data = 0xFF;
    HAL_I2C_Mem_Read(&hi2c2, AT24CXX_ADDR << 1, addr,
                     I2C_MEMADD_SIZE_16BIT, &data, 1, 200);
    return data;
}

void AT24CXX_WriteByte(uint16_t addr, uint8_t data)
{
    HAL_I2C_Mem_Write(&hi2c2, AT24CXX_ADDR << 1, addr,
                      I2C_MEMADD_SIZE_16BIT, &data, 1, 200);
    HAL_Delay(6);
}

void AT24CXX_Read(uint16_t addr, uint8_t *buf, uint16_t len)
{
    HAL_I2C_Mem_Read(&hi2c2, AT24CXX_ADDR << 1, addr,
                     I2C_MEMADD_SIZE_16BIT, buf, len, 500);
}

void AT24CXX_Write(uint16_t addr, uint8_t *buf, uint16_t len)
{
    while (len > 0) {
        uint16_t chunk = (len > EEPROM_PAGE) ? EEPROM_PAGE : len;
        HAL_I2C_Mem_Write(&hi2c2, AT24CXX_ADDR << 1, addr,
                          I2C_MEMADD_SIZE_16BIT, buf, chunk, 200);
        HAL_Delay(6);
        addr += chunk;
        buf += chunk;
        len -= chunk;
    }
}
