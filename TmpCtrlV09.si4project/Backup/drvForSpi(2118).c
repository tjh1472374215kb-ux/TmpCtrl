/******************************************************************************
* @file  drvForSPI.c
* @author Of JSCC
* @version  V1.0.0
* @date  05/06/2025
* @brief  This file provides all the LED&KEY firmware functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 

#include "drvForMain.h"

/******************************************/
//void SPI_WR_Delay(void)
/******************************************/
void SPI_WR_Delay(void)
{
	uint8_t count=3;
	while(count--);
}
/******************************************/
//uint16_t SPI_WR_Data(uint16_t W_Data)
/******************************************/
uint16_t SPI_WR_Data(uint16_t W_Data)
{
	uint16_t ui,R_Data=0;

	for(ui=0;ui<16;ui++)
	{
		SPI_WR_Delay();
		LHA_SCLK_H;
		SPI_WR_Delay();
		
		if(W_Data&(0x8000>>ui))
			LHA_MOSI_H;
		else
			LHA_MOSI_L;

		if(LHA_MISO_I)
			R_Data |= (0x8000>>ui);
		
		SPI_WR_Delay();
		LHA_SCLK_L;
		SPI_WR_Delay();
	}
	
	return R_Data;
}

