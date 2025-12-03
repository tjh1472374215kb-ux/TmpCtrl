/******************************************************************************
* @file  MCtrlTemp.c
* @author Of JSCC
* @version  V1.0.0
* @date  05/06/2025
* @brief  This file provides all the LED Showing firmware functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 
#include "MCtrlMain.h"
#include "MappCode.h"

Temp_Ramp tTempRamp[4];

/*---------------------------------------------------------------------
;Functional prototype: void CalcTempRamp( void )
;
;On Entry:   Temp_Ramp structure must contain dSetTmp,dAccTmp,dDecTmp.
;
;On Exit:    Temp_Ramp will contain dOutTmp  
;
; Return:		Void
---------------------------------------------------------------------*/
void CalcTempRamp(Temp_Ramp* v)
{
	if(v->qSetTmp == v->qOutTmp)
	{
		v->dRemaind = 0;
		v->Equation = 1;
	}
	else if(v->qSetTmp > v->qOutTmp)
	{
		v->dCalcMax = v->dTAccMax+v->dRemaind;

		v->dDetaTmp	= v->dCalcMax/v->qTTimeDt;
		v->dRemaind = v->dCalcMax%v->qTTimeDt;

		v->qOutTmp += v->dDetaTmp;

		if(v->qOutTmp >= v->qSetTmp)
		{
			v->qOutTmp = v->qSetTmp;

			v->Equation = 1;
		}
		else
		{
			v->Equation = 0;
		}
	}
	else //if(v->qSetTmp < v->qOutTmp)
	{
		v->dCalcMax = v->dTDecMax+v->dRemaind;

		v->dDetaTmp	= v->dCalcMax/v->qTTimeDt;
		v->dRemaind = v->dCalcMax%v->qTTimeDt;

		v->qOutTmp -= v->dDetaTmp;

		if(v->qOutTmp <= v->qSetTmp)
		{
			v->qOutTmp = v->qSetTmp;

			v->Equation = 1;
		}
		else
		{
			v->Equation = 0;
		}
	}
}

/*---------------------------------------------------------------------
;Functional prototype: void SetHeatTmpToRef( void )
;
;On Entry:  Ref/Fed Temperature.
;
;On Exit:   void  
;
; Return:		Void
---------------------------------------------------------------------*/
void SetTempToRef(int16_t id,int16_t tmp)
{
	tTempRamp[id].qRefTmp = tmp;

	tTempRamp[id].NearFlag = 1;

	tTempRamp[id].dTAccMax = tTempRamp[id].qAccTmp;
	tTempRamp[id].dTDecMax = tTempRamp[id].qDecTmp;
}

void SetTempToFed(int16_t id,int16_t tmp)
{
	tTempRamp[id].qFedTmp = tmp;
}
/*---------------------------------------------------------------------
;Functional prototype: void InitTempRamp( void )
;
;On Entry:   Temp_Ramp structure must contain dSetTmp,dAccTmp,dDecTmp.
;
;On Exit:    Temp_Ramp will contain dOutTmp  
;
; Return:		Void
---------------------------------------------------------------------*/
void InitTempRamp(uint8_t id,uint8_t Flag)
{
	tTempRamp[id].MaxOutPU = (uint32_t)gParcode[id].Item.HeatPeriod*OutputFreq;
	
	if(Flag > 0)
	{
		tTempRamp[id].qAccTmp = gParcode[id].Item.HeatPeriod*gParcode[id].Item.HeatAccRate;
		tTempRamp[id].qDecTmp = gParcode[id].Item.HeatPeriod*gParcode[id].Item.HeatDecRate;
	}
	else
	{
		tTempRamp[id].qAccTmp = gParcode[id].Item.CoolPeriod*gParcode[id].Item.CoolAccRate;
		tTempRamp[id].qDecTmp = gParcode[id].Item.CoolPeriod*gParcode[id].Item.CoolDecRate;
	}

	tTempRamp[id].dTAccMax = tTempRamp[id].qAccTmp;
	tTempRamp[id].dTDecMax = tTempRamp[id].qDecTmp;

	tTempRamp[id].qTTimeDt = 6;
	tTempRamp[id].dRemaind = 0;
}

void InitTempRampParm(void)
{
	InitTempRamp(0,1);
	InitTempRamp(1,1);
	InitTempRamp(2,1);
	InitTempRamp(3,1);
}

