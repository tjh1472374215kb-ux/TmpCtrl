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
void LHA_WR_Delay(void)
{
	uint8_t count=3;
	while(count--);
}
/************************************************************
*function		: LHA_WR_Data
*description	: 向LHA7918芯片写入数据，并返回LHA的回读值
*On Entry	    : W_Data :(1)TC1
                          (2)TC2
                          (3)TC1V2
                          (4)TC2V2
                          (5)RTD1P
                          (6)RTD1N
                          (7)RTD2P
                          (8)RTD2N
*On Exit		: 
************************************************************/
uint16_t LHA_WR_Data(uint16_t W_Data)
{
	uint16_t ui,R_Data=0;

	for(ui=0;ui<16;ui++)
	{
		LHA_WR_Delay();
		LHA_SCLK_H;
		LHA_WR_Delay();
		
		if(W_Data&(0x8000>>ui))
			LHA_MOSI_H;
		else
			LHA_MOSI_L;

		if(LHA_MISO_I)
			R_Data |= (0x8000>>ui);
		
		LHA_WR_Delay();
		LHA_SCLK_L;
		LHA_WR_Delay();
	}
	
	return R_Data;
}
/************************************************************
*function		: SetWFxxMode、SetWKxxMode
*description	: 进行热电偶或热电阻的模式选择（STE1 SET2 的开断）
*On Entry	    : mode :(1)TC_MODE
                        (2)RTD_MODE
*On Exit		: 
************************************************************/
void SetWFxxMode(uint8_t mode)
{
    /* SET1、SET2引脚置1 */
    
    if(mode == TC_MODE)
    {
        DBG->DBGSTOPCR = 0;                 //启用SWD接口
    }
    
    /* SET1、SET2引脚置0 */
    
    else if(mode == RTD_MODE)
    {
        DBG->DBGSTOPCR |= 1 << 24;          //禁用SWD接口
        PORT->PM0 &= 0xF3;
        PORT->PCLR0 = 0x0C;
    }
}
void SetWKxxMode(uint8_t mode[])
{
    (mode[0] < 9) ? (PORT->PSET0 = 0x01) : (PORT->PCLR0 = 0x01);
    (mode[1] < 9) ? (PORT->PSET5 = 0x80) : (PORT->PCLR5 = 0x80);
    (mode[2] < 9) ? (PORT->PSET5 = 0x40) : (PORT->PCLR5 = 0x40);
    (mode[3] < 9) ? (PORT->PSET5 = 0x20) : (PORT->PCLR5 = 0x20);
}
/************************************************************
*function		: PUCS1_PDCS2、PDCS1_PUCS2
*description	: Pull Up CS1 or CS2, Pull Down CS1 or CS2
*On Entry	    : 
*On Exit		: 
************************************************************/
void PUCS1_PDCS2(void)
{
    PORT->PSET0 = 0x40;     //LHA_CS1_H
    PORT->PCLR0 = 0x02;     //LHA_CS2_L
}
void PDCS1_PUCS2(void)
{
    PORT->PCLR0 = 0x40;     //LHA_CS1_L
    PORT->PSET0 = 0x02;     //LHA_CS2_H
}

