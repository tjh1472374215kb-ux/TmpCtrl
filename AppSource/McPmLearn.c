/******************************************************************************
* @file  McPmLearn.c
* @author Of JSCC
* @version  V1.0.0
* @date  09/03/2025
* @brief  This file provides all the LED Showing firmware functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 

#include "McPmLearn.h"

tLearnParm tPmLearn;

void CalcParmLearn(tLearnParm* v)
{
	v->uErrTemp = v->uFedTemp - v->uBakTemp;

	if(v->HeatCoolSw>=2)
		v->uErrTemp = -v->uErrTemp;
	
	if(v->uErrTemp>0)
		v->UpDownFalg = 1;
	else if(v->uErrTemp<0)
		v->UpDownFalg = 2;
	
	if(v->PeriodFalg>0)
	{
		v->uAllTemp += v->uErrTemp;
	}
	else
	{
		//if(v->EstFedTmp<v->uAllTemp)
		v->EstFedTmp=v->uAllTemp;
			
		if(v->uFedOutp==v->uBakOutp)
			v->SameCount++;
		else
			v->SameCount=0;

		if(v->SameMaxNm<v->SameCount&&v->uFedOutp>0)
		{
			v->SameMaxNm=v->SameCount;

			v->EstMaxTmp = ((long)v->uAllTemp<<12)/v->uFedOutp;
		}
		v->uAllTemp = 0;
	}
	v->uBakTemp = v->uFedTemp;
	v->uBakOutp = v->uFedOutp;
}

