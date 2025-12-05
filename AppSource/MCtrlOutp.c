/******************************************************************************
* @file  MCtrlOutp.c
* @author Of JSCC
* @version  V1.0.0
* @date  05/06/2025
* @brief  This file provides all the LED Showing firmware functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 

#include "MCtrlMain.h"
#include "MappShow.h"

/*---------------------------------------------------------------------
;Functional prototype: void SetOutpDACxV( uint16_t Vdat )
;
;On Entry:   Voltage value (0.0 ~ 10.0V)
;
;On Exit:    void  
;
; Return:		Void
---------------------------------------------------------------------*/
void SetOutxDACxV(uint8_t id,uint16_t Vdat)
{
	uint16_t tmpdata;

	//the max input data is 100(10.0V)
	if(Vdat>100) Vdat =100;
	
	tmpdata = (uint32_t)PeriodPwm*Vdat/120;

	EPWM->LOCK = 0x55;

	EPWM->CMPDAT[2+id] = tmpdata;
	
	EPWM->CON3 |= 0x0400;

	EPWM->LOCK = 0x00;

	if(Vdat>0)
		SetOutpFlag(id,1);
	else
		SetOutpFlag(id,0);
}

/*---------------------------------------------------------------------
;Functional prototype: void SetOutpDC12V( uint16_t Vdat )
;
;On Entry:   switch on or off
;
;On Exit:    void  
;
; Return:		Void
---------------------------------------------------------------------*/
void SetOutxDC12V(uint8_t id,uint8_t OnOff)
{
	EPWM->LOCK = 0x55;

	if(OnOff>0)
		EPWM->CMPDAT[2+id] = PeriodPwm;
	else
		EPWM->CMPDAT[2+id] = 0;
	
	EPWM->CON3 |= 0x0400;

	EPWM->LOCK = 0x00;
	
	if(OnOff>0)
		SetOutpFlag(id,1);
	else
		SetOutpFlag(id,0);
}

/*---------------------------------------------------------------------
;Functional prototype: void SetOutpRelay( uint16_t Vdat )
;
;On Entry:   switch on or off
;
;On Exit:    void  
;
; Return:		Void
---------------------------------------------------------------------*/
void SetOutxRelay(uint8_t id,uint8_t OnOff)
{
	if(id==0)
	{
		if(OnOff>0)
			P_RELAY1_H;
		else
			P_RELAY1_L;
	}
	else if(id==1)
	{
		if(OnOff>0)
			P_RELAY2_H;
		else
			P_RELAY2_L;
	}
	else if(id==2)
	{
		if(OnOff>0)
			P_RELAY3_H;
		else
			P_RELAY3_L;
	}
	else if(id==3)
	{
		if(OnOff>0)
			P_RELAY4_H;
		else
			P_RELAY4_L;
	}

	//tjh-2025.12.05
	SetAlamFlag(id,OnOff);
//	SetOutpFlag(id,OnOff);
}

