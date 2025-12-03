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

#if SelfLearn

tLearnParm tPmLearn;

void CalcParmLearn(tLearnParm* v)
{
	int32_t tmpdata;
	
	v->uErrTemp = v->uFedTemp - v->uBakTemp;

	v->TestxCount ++;
	if(v->TestxCount>63)
		v->TestxCount = 0;
	
	v->Temp16Data += v->uErrTemp;
	v->Temp32Data += v->uErrTemp;
	v->Temp64Data += v->uErrTemp;

	v->Outp16Data += v->PeriodOutp;
	v->Outp32Data += v->PeriodOutp;
	v->Outp64Data += v->PeriodOutp;
	
	if((v->TestxCount%16)==0)
	{
		v->Outp16Data >>= 4;

		tmpdata = (v->Temp16Data*6)>>4;

		v->MaxAccT16 = (tmpdata*v->Outp16Data)>>12;

		v->Outp16Data = 0;
		v->Temp16Data = 0;
	}

	if((v->TestxCount%32)==0)
	{
		v->Outp32Data >>= 5;

		tmpdata = (v->Temp32Data*6)>>5;

		v->MaxAccT32 = (tmpdata*v->Outp32Data)>>12;

		v->Outp32Data = 0;
		v->Temp32Data = 0;
	}

	if((v->TestxCount%64)==0)
	{
		v->Outp64Data >>= 6;

		tmpdata = (v->Temp64Data*6)>>6;

		v->MaxAccT64 = (tmpdata*v->Outp64Data)>>12;

		v->Outp64Data = 0;
		v->Temp64Data = 0;
	}
	
	v->uBakTemp = v->uFedTemp;
}
#endif

