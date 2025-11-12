#ifndef __FLASH_H__
#define __FLASH_H__

#include "stm32f4xx.h"
#include <stdint.h>

#define KEY1 0x45670123
#define KEY2 0xCDEF89AB
#define FLASH_SECTOR_2_ADDRESS  0x08008000

void         FLASH_Unlock(void);
void         FLASH_Lock(void);
FLASH_Status FLASH_EraseSector(uint32_t FLASH_Sector, uint8_t VoltageRange);
FLASH_Status FLASH_ProgramWord(uint32_t Address, uint32_t Data);
FLASH_Status FLASH_ProgramByte(uint32_t Address, uint8_t Data);
#endif
