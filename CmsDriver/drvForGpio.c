/******************************************************************************
* @file  drvForGPIO.c
* @author Of JSCC
* @version  V1.0.0
* @date  05/06/2025
* @brief  This file provides all the GPIO firmware functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 


#include "drvForMain.h"

/*******************************************************************************
* Function	: GPIO_Configuration

* Description 	

			
* Enter para: 	
		P00:SET1 		P10:SPI_DO	P20:595_D1	P30:SEL1	P40:PWM_DA1	P50:OUT1
		P01:SPI_CS2	P11:SPI_DI	P21:595_D2	P31:SEL2	P41:PWM_DA2	P51:OUT2
		P02:SWDDA		P12:ADCOLD	P22:595_D3	P32:SEL3	P42:PWM_DA3	P52:OUT3
		P03:SWDCK		P13:ADCREF	P23:595_D4	P33:SEL4	P43:PWM_DA4	P53:OUT4
		P04:NC			P14:X1_IN		P24:595_CK	P34:SEL5	P44:X2_IN		P54:KEY_MD
		P05:TESTPN	P15:485_RX	P25:595_CS	P35:SEL6	P45:KEY_ET	P55:SET4
		P06:SPI_CS1	P16:485_TX	P26:XXX			P36:SEL7	P46:KEY_DN	P56:SET3
		P07:SPI_CK	P17:485_CS	P27:XXX			P37:SEL8	P47:KEY_UP	P57:SET2
			
* Exit para	: None
*******************************************************************************/
void GPIOConfiguration(void)
{
	//PMX 0:OUT 1:IN
	//PMC 0:DP  1:AP

	//0b000xxx00
	PORT->PM0 &= 0x1c;
	//0b000x0000
	PORT->PMC0 = 0x00;
	PORT->PU0 = 0x01;
	
	//0b00111110
	PORT->PM1 &= 0x00;
	PORT->PM1 |= 0x3e;
	//0b00001100
	PORT->PMC1 = 0x0c;
	
	//0bxx000000
	PORT->PM2 &= 0xc0;
	PORT->PMC2 = 0x00;
	
	//0b00000000
	PORT->PM3 &= 0x00;
	PORT->PMC3 = 0x00;
	
	//0b11110000
	PORT->PM4 &= 0x00;
	PORT->PM4 |= 0xf0;
	PORT->PMC4 = 0x00;
	PORT->PU4 = 0xe0;
	PORT->PD4 &= 0x0f;
	
	//0b00010000
	PORT->PM5 &= 0x00;
	PORT->PM5 |= 0x10;
	PORT->PMC5 = 0x00;
	PORT->PU5 = 0xf0;
	PORT->PD5 &= 0xef;
}

/*********************************/
//void GPIOResetOutput(void)
/*********************************/
void GPIOResetOutput(void)
{
	PORT->PCLR0 = 0xff;
	PORT->PCLR1 = 0xff;
	PORT->PCLR2 = 0xff;
	PORT->PCLR3 = 0xff;
	PORT->PCLR4 = 0xff;
	PORT->PCLR5 = 0xff;
}

