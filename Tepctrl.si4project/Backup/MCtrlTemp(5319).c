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

Temp_Ramp tHeatRamp,tCoolRamp;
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
void SetHeatTmpToRef(int16_t tmp)
{
	//tHeatRamp.qRefTmp = ((long)(tmp+TempMinPU)<<15)/tHeatRamp.MaxTmpPU;

	tHeatRamp.qRefTmp = tmp;

	tHeatRamp.qNearVT = tmp-100;

	tHeatRamp.NearFlag = 0;
}

void SetHeatTmpToFed(int16_t tmp)
{
	//tHeatRamp.qFedTmp = ((long)(tmp+TempMinPU)<<15)/tHeatRamp.MaxTmpPU;

	tHeatRamp.qFedTmp = tmp;
}

/*---------------------------------------------------------------------
;Functional prototype: void SetCoolTmpToRef( void )
;
;On Entry:  Ref/Fed Temperature.
;
;On Exit:   void  
;
; Return:		Void
---------------------------------------------------------------------*/
void SetCoolTmpToRef(int16_t tmp)
{
	//tCoolRamp.qRefTmp = ((long)(tmp+TempMinPU)<<15)/tCoolRamp.MaxTmpPU;
	tCoolRamp.qRefTmp = tmp;

	tCoolRamp.qNearVT = tmp+100;//5.0du

	tHeatRamp.NearFlag = 0;
}

void SetCoolTmpToFed(int16_t tmp)
{
	//tCoolRamp.qFedTmp = ((long)(tmp+TempMinPU)<<15)/tCoolRamp.MaxTmpPU;
	tCoolRamp.qFedTmp = tmp;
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
void InitTempRamp(void)
{
#if 0
	uint32_t tmpLong;

	tHeatRamp.MaxTmpPU = TempMaxPU;
	tmpLong = ((uint32_t)gParcode.Item.HeatPeriod<<15)/6;
	tHeatRamp.qAccTmp = tmpLong*gParcode.Item.HeatAccRate/tHeatRamp.MaxTmpPU;
	tHeatRamp.qDecTmp = tmpLong*gParcode.Item.HeatDecRate/tHeatRamp.MaxTmpPU;
	tHeatRamp.MaxOutPU = gParcode.Item.HeatPeriod*1000;

	tHeatRamp.qDecTmp = -tHeatRamp.qDecTmp;
	
	tCoolRamp.MaxTmpPU = TempMaxPU;
	tmpLong = ((uint32_t)gParcode.Item.CoolPeriod<<15)/6;
	tCoolRamp.qAccTmp = tmpLong*gParcode.Item.CoolAccRate/tCoolRamp.MaxTmpPU;
	tCoolRamp.qDecTmp = tmpLong*gParcode.Item.CoolDecRate/tCoolRamp.MaxTmpPU;
	tCoolRamp.MaxOutPU = gParcode.Item.CoolPeriod*1000;

	tCoolRamp.qDecTmp = -tCoolRamp.qDecTmp;
#else
	tHeatRamp.MaxTmpPU = TempMaxPU;
	tHeatRamp.MaxOutPU = (uint32_t)gParcode.Item.HeatPeriod*1000;

	tHeatRamp.qAccTmp = gParcode.Item.HeatPeriod*gParcode.Item.HeatAccRate;
	tHeatRamp.qDecTmp = gParcode.Item.HeatPeriod*gParcode.Item.HeatDecRate;

	tHeatRamp.dTAccMax = tHeatRamp.qAccTmp;
	tHeatRamp.dTDecMax = tHeatRamp.qDecTmp;
	tHeatRamp.qTTimeDt = 6;
	tHeatRamp.dRemaind = 0;
		
	tCoolRamp.MaxTmpPU = TempMaxPU;
	tCoolRamp.MaxOutPU = (uint32_t) gParcode.Item.CoolPeriod*1000;
	
	tCoolRamp.qAccTmp = gParcode.Item.CoolPeriod*gParcode.Item.CoolAccRate;
	tCoolRamp.qDecTmp = gParcode.Item.CoolPeriod*gParcode.Item.CoolDecRate;

	tCoolRamp.dTAccMax = tCoolRamp.qDecTmp;
	tCoolRamp.dTDecMax = tCoolRamp.qAccTmp;
	tCoolRamp.qTTimeDt = 6;
	tCoolRamp.dRemaind = 0;
	
#endif
}

