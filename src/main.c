#include "stdint.h"
#include "flash.h"
#include "string.h"

//0x08008000
//VoltageRange_3
uint32_t readNumber;
uint32_t num = 1234;

char myName[]= "Quang Ha ICTU";

char readString[30];

int main(void) {
	FLASH_Status status;

	uint32_t i;
	uint32_t length= strlen(myName)+1;

	FLASH_Unlock();
	status=FLASH_EraseSector(FLASH_Sector_2, VoltageRange_3);

	if (status == FLASH_COMPLETE){
//		status =FLASH_ProgramWord(FLASH_SECTOR_2_ADDRESS,num);
		for (i=0; i < length; i++){
			status=FLASH_ProgramByte(FLASH_SECTOR_2_ADDRESS + i, myName[i]);
			if(status != FLASH_COMPLETE){
				break;
			}
		}

	}

	FLASH_Lock();
	for (i=0; i<length; i++){
		readString[i] = *(volatile uint8_t*)(FLASH_SECTOR_2_ADDRESS + i);
	}
//	readNumber = *(volatile uint32_t*)(FLASH_SECTOR_2_ADDRESS);
    while(1);
}
