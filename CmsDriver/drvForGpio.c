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
#include "MainDefine.h"

/*******************************************************************************
* Function	: GPIO_Configuration

* Description 	

			
* Enter para: 	
//------------------------------------------WKxx------------------------------------------------//
        P00:SET1 	    P10:SPI_MOSI     P20:SDI1	  P30:SEL1		P40:PWM1_1	    P50:ALM1
		P01:CS2	        P11:SPI_MISO     P21:SDI2	  P31:SEL2		P41:PWM2_1	    P51:ALM2
		P02:SWDDA		P12:ADC_2.5V     P22:SDI3	  P32:SEL3	    P42:PWM3_1	    P52:ALM3
		P03:SWDCK		P13:ADC_COLD_1   P23:SDI4	  P33:SEL4		P43:PWM4_1	    P53:ALM4
		P04:XXX	        P14:X1_1         P24:SHCK	  P34:SEL5		P44:X2_1		P54:KWY_MODE
		P05:TEST	    P15:RX           P25:STCK	  P35:SEL6		P45:KEY_ENTER	P55:SET4
		P06:CS1	        P16:TX           P26:XXX	  P36:SEL7		P46:KWY_DOWN	P56:SET3
		P07:SPI_SCLK    P17:CTR          P27:XXX	  P37:SEL8		P47:KWY_UP	    P57:SET2

//------------------------------------------WFxx------------------------------------------------//
		P00:RELAY1 	    P20:ADCT1	    P30:IN_X1		P40:SEL6	P50:595_DO
		P01:RELAY2	    P21:ADCT2	    P31:IN_X2		P41:SEL5	P51:595_CK
		P02:SWDDA		P22:U1CS	    P32:KEY_IN	    P42:SEL4	P52:595_CS
		P03:SWDCK		P23:U1RX	    P33:SEL9		P43:SEL3	P53:SPI_DO
		P04:ADCRef	    P24:U1TX	    P34:XXX		    P44:XXX		P54:XXX
		P05:PWM_DA	    P25:XXX		    P35:XXX		    P45:XXX		P55:XXX
		P06:TESTPN	    P26:XXX		    P36:SEL8		P46:SEL2	P56:SPI_DI
		P07:XXX			P27:XXX		    P37:SEL7		P47:SEL1	P57:SPI_CK
			
* Exit para	: None
*******************************************************************************/
void GPIOConfiguration(void)
{
	//PMX 0:OUT 1:IN
	//PMC 0:DP  1:AP
    
    #if (TempCtrlType == TempCtrlWK02 || TempCtrlType == TempCtrlWK04)
    
    //0b000xxx00
    PORT->PM0 &= 0x1c;
    //0b000x0000
    PORT->PMC0 = 0x00;
    
    
    //0b00111110
	
    PORT->PM1 &= 0x00;
    PORT->PM1 |= 0x3e;
    //0b00001100
    PORT->PMC1 = 0x0c;
//    PORT->PD1  = 0x10;
    
    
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
    PORT->PU5 = 0x10;
    PORT->PD5 &= 0xef;
    
		#else 
    
    //0bx0xxxx00
	PORT->PM0 &= 0x3C;
	PORT->PMC0 = 0x10;
	PORT->PU0 &= 0xfc;
	PORT->PD0 &= 0xfc;

	//0bxxx01011
	PORT->PM2 &= 0xe0;
	PORT->PM2 |= 0x0B;
	PORT->PMC2 = 0x03;

	//0b00xx0111
	PORT->PM3 &= 0x30;
	PORT->PM3 |= 0x07;
	PORT->PMC3 = 0x00;
	//pull down
	PORT->PD3 = 0x04;
	
	//0b00xx0000
	PORT->PM4 &= 0x30;
	PORT->PMC4 = 0x00;

	//0b01xx0000
	PORT->PM5 &= 0x30;
	PORT->PM5 |= 0x40;
	PORT->PMC5 = 0x00;
    
    #endif
}

/*********************************/
//void GPIOResetOutput(void)
/*********************************/
void GPIOResetOutput(void)
{
	#if TempCtrlType < TempCtrlWK02
	    PORT->PCLR0 = 0x43;
		PORT->PCLR2 = 0x14;
		PORT->PCLR3 = 0xc8;
		PORT->PCLR4 = 0xff;
		PORT->PCLR5 = 0xff;

	#else  
//	    PORT->PCLR0 = 0xe3;
		PORT->PCLR0 = 0xc3;	
		PORT->PCLR1 = 0xc3;
		PORT->PCLR2 = 0x3f;
		PORT->PCLR3 = 0xff;
//		PORT->PCLR4 = 0x00;
		PORT->PCLR4 = 0x0f;		
	    PORT->PCLR5 = 0xef;
		
    #endif
    

}

