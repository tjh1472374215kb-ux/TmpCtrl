/******************************************************************************
* @file  MCtrlReset.c
* @author Of JSCC
* @version  V1.0.0
* @date  05/06/2025
* @brief  This file provides all MCtrlReset functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 

#include "MCtrlMain.h"
#include "MappCode.h"

/*---------------------------------------------------------------------
;Functional prototype: void DoWarnAutoReset(void)
;
;description:
;
;On Entry:   void;
;
;On Exit:    void.
---------------------------------------------------------------------*/
void DoWarnAutoReset(void)
{
	if(gParcode[0].Item.WarnReset==1)
	{
		int16_t tmpErr;

		if(GetErrorCode(0)==2)
		{
			if(tCtrlOutParm[0].GetTempT1Val<(gParcode[0].Item.UpLmtWarn*10))
				SetErrorCode(0,0);
		}
		else if(GetErrorCode(0)==3)
		{
			if(tCtrlOutParm[0].GetTempT1Val>(gParcode[0].Item.DnLmtWarn*10))
				SetErrorCode(0,0);
		}
		else if(GetErrorCode(0)==4)
		{
			tmpErr = tTempRamp[0].qFedTmp - tTempRamp[0].qRefTmp;

			if(tmpErr < tCtrlOutParm[0].qUpErrWarn)
				SetErrorCode(0,0);
		}
		else if(GetErrorCode(0)==5)
		{
			tmpErr = tTempRamp[0].qFedTmp - tTempRamp[0].qRefTmp;

			if(tmpErr > tCtrlOutParm[0].qDnErrWarn)
				SetErrorCode(0,0);
		}
	}

	if(gParcode[1].Item.WarnReset==1)
	{
		int16_t tmpErr;

		if(GetErrorCode(1)==2)
		{
			if(tCtrlOutParm[1].GetTempT1Val<(gParcode[1].Item.UpLmtWarn*10))
				SetErrorCode(1,0);
		}
		else if(GetErrorCode(1)==3)
		{
			if(tCtrlOutParm[1].GetTempT1Val>(gParcode[1].Item.DnLmtWarn*10))
				SetErrorCode(1,0);
		}
		else if(GetErrorCode(1)==4)
		{
			tmpErr = tTempRamp[1].qFedTmp - tTempRamp[1].qRefTmp;

			if(tmpErr < tCtrlOutParm[1].qUpErrWarn)
				SetErrorCode(1,0);
		}
		else if(GetErrorCode(1)==5)
		{
			tmpErr = tTempRamp[1].qFedTmp - tTempRamp[1].qRefTmp;

			if(tmpErr > tCtrlOutParm[1].qDnErrWarn)
				SetErrorCode(1,0);
		}
	}

	if(gParcode[2].Item.WarnReset==1)
	{
		int16_t tmpErr;

		if(GetErrorCode(2)==2)
		{
			if(tCtrlOutParm[2].GetTempT1Val<(gParcode[2].Item.UpLmtWarn*10))
				SetErrorCode(2,0);
		}
		else if(GetErrorCode(2)==3)
		{
			if(tCtrlOutParm[2].GetTempT1Val>(gParcode[2].Item.DnLmtWarn*10))
				SetErrorCode(2,0);
		}
		else if(GetErrorCode(2)==4)
		{
			tmpErr = tTempRamp[2].qFedTmp - tTempRamp[2].qRefTmp;

			if(tmpErr < tCtrlOutParm[2].qUpErrWarn)
				SetErrorCode(2,0);
		}
		else if(GetErrorCode(2)==5)
		{
			tmpErr = tTempRamp[2].qFedTmp - tTempRamp[2].qRefTmp;

			if(tmpErr > tCtrlOutParm[2].qDnErrWarn)
				SetErrorCode(2,0);
		}
	}

	if(gParcode[3].Item.WarnReset==1)
	{
		int16_t tmpErr;

		if(GetErrorCode(3)==2)
		{
			if(tCtrlOutParm[3].GetTempT1Val<(gParcode[3].Item.UpLmtWarn*10))
				SetErrorCode(3,0);
		}
		else if(GetErrorCode(3)==3)
		{
			if(tCtrlOutParm[3].GetTempT1Val>(gParcode[3].Item.DnLmtWarn*10))
				SetErrorCode(3,0);
		}
		else if(GetErrorCode(3)==4)
		{
			tmpErr = tTempRamp[3].qFedTmp - tTempRamp[3].qRefTmp;

			if(tmpErr < tCtrlOutParm[3].qUpErrWarn)
				SetErrorCode(3,0);
		}
		else if(GetErrorCode(3)==5)
		{
			tmpErr = tTempRamp[3].qFedTmp - tTempRamp[3].qRefTmp;

			if(tmpErr > tCtrlOutParm[3].qDnErrWarn)
				SetErrorCode(3,0);
		}
	}
}
/*---------------------------------------------------------------------
;Functional prototype: void SetUpDnErrWarnQv(void)
;
;description:
;
;On Entry:   UpErrWarn and DnErrWarn setting value;
;
;On Exit:    qUpErrWarn,qDnErrWarn.
---------------------------------------------------------------------*/
void SetUpDnErrWarn(int16_t id)
{
	tCtrlOutParm[id].qUpErrWarn = gParcode[id].Item.UpErrWarn*10;
	tCtrlOutParm[id].qDnErrWarn = gParcode[id].Item.DnErrWarn*10;
}


