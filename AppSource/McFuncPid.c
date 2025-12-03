/******************************************************************************
* @file  McFuncPid.c
* @author Of JSCC
* @version  V1.0.0
* @date  05/06/2025
* @brief  This file provides all the LED Showing firmware functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 

#include "McFuncPid.h"
#include "MappCode.h"

tPIDParm tTempPid[4];

tPIDParm tSubTPid[2];

/*---------------------------------------------------------------------
;Functional prototype: void CalcPidFunc( void )
;
;On Entry:   tPICParm structure must contain qRef, qFed.
;
;On Exit:    tPICParm will contain qOutput  
;
; Return:		Void
---------------------------------------------------------------------*/
void CalcPidFunc(tPIDParm *v)
{
	int32_t tmpErr;
	
	tmpErr = v->qRef - v->qFdb;
	
	v->qErrD2 = v->qErrD1;
	v->qErrD1 = v->qErrD0;
	v->qErrP1 = v->qErrP0;
	
	v->qErrP0 = tmpErr*v->iKp;
	v->qErrI0 = tmpErr*v->iKi;
	v->qErrD0 = tmpErr*v->iKd;

	tmpErr = v->qErrP0+v->qErrI0+v->qErrD0+v->qErrD2-v->qErrP1-(v->qErrD1<<1);

	v->qOutput = v->qOutput + tmpErr;

	if(v->qOutput > v->qOutMax)
	{
		v->qOutput = v->qOutMax;
	}
	else if(v->qOutput < v->qOutMin)
	{
		v->qOutput = v->qOutMin;
	}
}

/*---------------------------------------------------------------------
;Functional prototype: void CalcPidFunc( void )
;
;On Entry:   tPICParm structure must contain qRef, qFed.
;
;On Exit:    tPICParm will contain qOutput  
;
; Return:		Void
---------------------------------------------------------------------*/
void CalcPicFunc(tPICParm *v)
{
	v->Err1	= v->Err0;
	
	v->Err0 = v->qRef - v->qFdb;
	
	if(v->SatFlag == 0)
		v->qSatErr += v->Err0;
	else if(v->SatFlag==1&&v->Err0<0)
		v->qSatErr += v->Err0;
	else if(v->SatFlag==2&&v->Err0>0)
		v->qSatErr += v->Err0;

	v->qUp = (long)v->iKp*v->Err0;
	
	v->qUi = (long)v->iKi*v->qSatErr;

	v->qUd = (long)v->iKd*(v->Err0-v->Err1);
	
	//Q = 15 - (12-6) = 9
	v->qOutSat = (v->qUp + v->qUi + v->qUd)>>15;

	if(v->qOutSat > v->qOutMax)
	{
		v->qOutput = v->qOutMax;
		v->SatFlag = 1;
	}
	else if(v->qOutSat < v->qOutMin)
	{
		v->qOutput = v->qOutMin;
		v->SatFlag = 2;
	}
	else
	{
		v->qOutput = v->qOutSat;
		v->SatFlag = 0;
	}
}
/*---------------------------------------------------------------------
;Functional prototype: void CalcPidParm1( void )
;
;On Entry:   tPICParm structure must contain qRef, qFed.
;
;On Exit:    tPICParm will contain qOutput  
;
; Return:		Void
---------------------------------------------------------------------*/
void CalcPidPar1(tPIDParm *v)
{
	int32_t tmpdata;
	
	if(v->qRef>=8000)//800.0°C
	{
		v->iKp = 65536;
		v->iKi = 328;
		v->iKd = 240000;
	}
	else if(v->qRef>=6000)//500.0°C
	{
		tmpdata = 8000-v->qRef;
		
		v->iKp = 65536 - tmpdata*10;
		v->iKi = 328 - (tmpdata*64)/1000;
		v->iKd = 240000 - tmpdata*40;
	}
	else if(v->qRef>=4000)
	{
		tmpdata = 6000-v->qRef;
		
		v->iKp = 45536 - tmpdata*8;
		v->iKi = 200 - (tmpdata*50)/1000;
		v->iKd = 160000 - tmpdata*32;
	}
	else if(v->qRef>=2000)
	{
		tmpdata = 4000-v->qRef;
		
		v->iKp = 29536 - tmpdata*5;
		v->iKi = 100 - (tmpdata*32)/1000;
		v->iKd = 96000 - tmpdata*20;
	}
	else
	{
		v->iKp = 19536;
		v->iKi = 36;
		v->iKd = 56000;
	}
}

/*---------------------------------------------------------------------
;Functional prototype: void CalcPidParm1( void )
;
;On Entry:   tPICParm structure must contain qRef, qFed.
;
;On Exit:    tPICParm will contain qOutput  
;
; Return:		Void
---------------------------------------------------------------------*/
void CalcPidPar2(tPIDParm *v)
{
	int32_t tmpdata;
	
	if(v->qRef>=8000)//800.0°C
	{
		v->iKp = 65536;
		v->iKi = 328;
		v->iKd = 240000;
	}
	else if(v->qRef>=6000)//500.0°C
	{
		tmpdata = 8000-v->qRef;
		
		v->iKp = 65536 - tmpdata*10;
		v->iKi = 328 - (tmpdata*64)/1000;
		v->iKd = 240000 - tmpdata*40;
	}
	else if(v->qRef>=4000)
	{
		tmpdata = 6000-v->qRef;
		
		v->iKp = 45536 - tmpdata*8;
		v->iKi = 200 - (tmpdata*50)/1000;
		v->iKd = 160000 - tmpdata*32;
	}
	else if(v->qRef>=2000)
	{
		tmpdata = 4000-v->qRef;
		
		v->iKp = 29536 - tmpdata*5;
		v->iKi = 100 - (tmpdata*32)/1000;
		v->iKd = 96000 - tmpdata*20;
	}
	else
	{
		v->iKp = 19536;
		v->iKi = 36;
		v->iKd = 56000;
	}
}
/*---------------------------------------------------------------------
;Functional prototype: void CalcPidParm1( void )
;
;On Entry:   tPICParm structure must contain qRef, qFed.
;
;On Exit:    tPICParm will contain qOutput  
;
; Return:		Void
---------------------------------------------------------------------*/
void CalcPidPar3(tPIDParm *v)
{
	int32_t tmpdata;
	
	if(v->qRef>=8000)//800.0°C
	{
		v->iKp = 65536;
		v->iKi = 328;
		v->iKd = 240000;
	}
	else if(v->qRef>=6000)//500.0°C
	{
		tmpdata = 8000-v->qRef;
		
		v->iKp = 65536 - tmpdata*10;
		v->iKi = 328 - (tmpdata*64)/1000;
		v->iKd = 240000 - tmpdata*40;
	}
	else if(v->qRef>=4000)
	{
		tmpdata = 6000-v->qRef;
		
		v->iKp = 45536 - tmpdata*8;
		v->iKi = 200 - (tmpdata*50)/1000;
		v->iKd = 160000 - tmpdata*32;
	}
	else if(v->qRef>=2000)
	{
		tmpdata = 4000-v->qRef;
		
		v->iKp = 29536 - tmpdata*5;
		v->iKi = 100 - (tmpdata*32)/1000;
		v->iKd = 96000 - tmpdata*20;
	}
	else
	{
		v->iKp = 19536;
		v->iKi = 36;
		v->iKd = 56000;
	}
}

/*---------------------------------------------------------------------
;Functional prototype: void CalcPidFunc( void )
;
;On Entry:   tPICParm structure must contain qRef, qFed.
;
;On Exit:    tPICParm will contain qOutput  
;
; Return:		Void
---------------------------------------------------------------------*/
void InitPidParm(void)
{
	tTempPid[gCodeId].iKp = ((long)gParcode[gCodeId].Item.qPID01Kp<<PidQBit)/10;
	tTempPid[gCodeId].iKi = ((long)gParcode[gCodeId].Item.qPID01Ki<<PidQBit)/1000;
	tTempPid[gCodeId].iKd = ((long)gParcode[gCodeId].Item.qPID01Kd<<PidQBit)/10;

	tTempPid[0].qOutMax = 1UL<<24;
	tTempPid[0].qOutMin = 0;
	tTempPid[0].qOutput = 0;
	
	tTempPid[1].qOutMax = 1UL<<24;
	tTempPid[1].qOutMin = 0;
	tTempPid[1].qOutput = 0;

	tTempPid[2].qOutMax = 1UL<<24;
	tTempPid[2].qOutMin = 0;
	tTempPid[2].qOutput = 0;

	tTempPid[3].qOutMax = 1UL<<24;
	tTempPid[3].qOutMin = 0;
	tTempPid[3].qOutput = 0;
	
	tSubTPid[0].iKp = ((long)gParcode[gCodeId].Item.qPID11Kp<<PidQBit)/10;
	tSubTPid[0].iKi = 0;//((long)gParcode[gCodeId].Item.qPID11Ki<<PidQBit)/1000;
	tSubTPid[0].iKd = 0;//((long)gParcode[gCodeId].Item.qPID11Kd<<PidQBit)/10;
	
	tSubTPid[0].qOutMax = 1UL<<21;
	tSubTPid[0].qOutMin = -tSubTPid[0].qOutMax;
}

