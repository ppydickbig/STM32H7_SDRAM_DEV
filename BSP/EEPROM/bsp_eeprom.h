#ifndef __BSP_EEPROM_H
#define __BSP_EEPROM_H

#include "main.h"

/* AT24C32/64/128/256: 16-bit address, I2C 0x50 */
#define AT24CXX_ADDR    0x50

uint8_t AT24CXX_ReadByte(uint16_t addr);
void    AT24CXX_WriteByte(uint16_t addr, uint8_t data);
void    AT24CXX_Read(uint16_t addr, uint8_t *buf, uint16_t len);
void    AT24CXX_Write(uint16_t addr, uint8_t *buf, uint16_t len);

#endif
