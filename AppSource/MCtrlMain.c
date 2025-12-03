/******************************************************************************
* @file  MCtrlMain.c
* @author Of JSCC
* @version  V1.0.0
* @date  05/06/2025
* @brief  This file provides all the LED Showing firmware functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 

#include "MCtrlMain.h"
#include "MappCode.h"
#include "MappShow.h"

#include "MCtrlFunx.c"

CtrlOut_PARM tCtrlOutParm[4];
/*---------------------------------------------------------------------
;Functional prototype: void DoMainCtrlLoop(void)
;
;description:
;
;On Entry:   OutpSwitch,Calc Heat/Cool TmpOutput;
;
;On Exit:    Output Duty Ratio .
---------------------------------------------------------------------*/
void DoMainCtrlLoop(void)
{
	DoMainCtrlFunx(0);
#if(TempCtrlType==TempCtrlWK02)
	if(gParcode[0].Item.ControlMode==1)
		DoMainCtrlFunx(1);
#endif
	
#if(TempCtrlType==TempCtrlWK04)
	if(gParcode[0].Item.ControlMode<4)
		DoMainCtrlFunx(1);

	if(gParcode[0].Item.ControlMode!=3)
		DoMainCtrlFunx(2);

	if(gParcode[0].Item.ControlMode==1||
		gParcode[0].Item.ControlMode==4)
		DoMainCtrlFunx(3);
#endif

}
/*---------------------------------------------------------------------
;Functional prototype: void SetOutputSwitch(void)
;
;description:
;
;On Entry:	 ON or OFF;
;
;On Exit: 	 void .
---------------------------------------------------------------------*/
void SetOutputSwitch(uint8_t id,uint8_t OnOff)
{
	tCtrlOutParm[id].OutpSwitch = OnOff;
	
	if(tCtrlOutParm[id].OutpSwitch>0)
	{
		tCtrlOutParm[id].HeatCoolSw = 0;
		tCtrlOutParm[id].TempOutPut = 0;
		
		//make sure to run in next second..
		if(gParcode[id].Item.CtrlStyle==1)
		{
			tCtrlOutParm[id].TempPeriod = gParcode[id].Item.HeatPeriod;

			InitTempRamp(id,1);
		}
		else if(gParcode[id].Item.CtrlStyle==2)
		{
			tCtrlOutParm[id].TempPeriod = gParcode[id].Item.CoolPeriod;

			InitTempRamp(id,0);
		}

		tCtrlOutParm[id].PeriodTime = tCtrlOutParm[id].TempPeriod;

		tCtrlOutParm[id].TempErrMax = 200;

		//initial the current output temperature value...
		tTempRamp[id].qOutTmp = tTempRamp[id].qFedTmp;

		tTempPid[id].qOutput = tTempPid[id].qOutMax>>1;
		tTempPid[id].qErrP0 = 0;
		tTempPid[id].qErrD0 = 0;
		tTempPid[id].qErrD1 = 0;
		tTempPid[id].iKr = tCtrlOutParm[id].TempPeriod;
//-----------end of 0903----------------------

	}
	else
	{
		tCtrlOutParm[id].TmpPwmSwOn = 0;

		SetOutxDC12V(id,0);
		SetOutxRelay(id,0);
	}
}

/*----------------------------------------*/
/*----------------------------------------*/
uint16_t GetOutputFlag(uint8_t id)
{
	return tCtrlOutParm[id].OutpSwitch;
}

/*---------------------------------------------------------------------
;Functional prototype: void SetOutpTmpToRef( void )
;
;On Entry:	Ref/Fed Temperature.
;
;On Exit: 	void	
;
; Return: 	Void
---------------------------------------------------------------------*/
void SetOutpTmpToRef(int16_t id,int16_t tmp)
{
	tCtrlOutParm[id].SetTempValue = tmp;
	
	SetTempToRef(id,tmp);
}

void SetRxINTmpToFed(int16_t id,int16_t tmp)
{
	tCtrlOutParm[id].GetTempT1Val = tmp + gParcode[id].Item.ErrCorrectedV;

	if(tCtrlOutParm[id].GetTempT1Val>(gParcode[id].Item.UpLmtWarn*10))
		SetErrorCode(id,2);
	else if(tCtrlOutParm[id].GetTempT1Val<(gParcode[id].Item.DnLmtWarn*10))
		SetErrorCode(id,3);
	
	SetTempToFed(id,tCtrlOutParm[id].GetTempT1Val);
}

/******************************************************************************
*Function 		: void TIMER0_IRQHandler(void)
*Description	: it sets as a regular time:
							: it is 10 ms period Handler
*******************************************************************************/
void TIMER0_IRQHandler(void)
{
	if(TMR0->RIS&0x01)
	{
		if(tCtrlOutParm[0].TmpPwmSwOn>0)
		{
			if(tCtrlOutParm[0].TmpPwmOnCnt>0)
			{
				tCtrlOutParm[0].TmpPwmOnCnt--;

				if(tCtrlOutParm[0].TmpPwmSwOn==1)
				{
					SetOutxDC12V(0,1);
					SetOutxRelay(0,0);
				}
				else
				{
					SetOutxRelay(0,1);
					SetOutxDC12V(0,0);
				}
			}
			else 
			{
				if(tCtrlOutParm[0].TmpPwmSwOn==1)
					SetOutxDC12V(0,0);
				else
					SetOutxRelay(0,0);

				tCtrlOutParm[0].TmpPwmSwOn=0;
			}
		}


		if(tCtrlOutParm[1].TmpPwmSwOn>0)
		{
			if(tCtrlOutParm[1].TmpPwmOnCnt>0)
			{
				tCtrlOutParm[1].TmpPwmOnCnt--;

				if(tCtrlOutParm[1].TmpPwmSwOn==1)
				{
					SetOutxDC12V(1,1);
					SetOutxRelay(1,0);
				}
				else
				{
					SetOutxRelay(1,1);
					SetOutxDC12V(1,0);
				}
			}
			else 
			{
				if(tCtrlOutParm[1].TmpPwmSwOn==1)
					SetOutxDC12V(1,0);
				else
					SetOutxRelay(1,0);

				tCtrlOutParm[1].TmpPwmSwOn=0;
			}
		}

		if(tCtrlOutParm[2].TmpPwmSwOn>0)
		{
			if(tCtrlOutParm[2].TmpPwmOnCnt>0)
			{
				tCtrlOutParm[2].TmpPwmOnCnt--;

				if(tCtrlOutParm[2].TmpPwmSwOn==1)
				{
					SetOutxDC12V(2,1);
					SetOutxRelay(2,0);
				}
				else
				{
					SetOutxRelay(2,1);
					SetOutxDC12V(2,0);
				}
			}
			else 
			{
				if(tCtrlOutParm[2].TmpPwmSwOn==1)
					SetOutxDC12V(2,0);
				else
					SetOutxRelay(2,0);

				tCtrlOutParm[2].TmpPwmSwOn=0;
			}
		}

		if(tCtrlOutParm[3].TmpPwmSwOn>0)
		{
			if(tCtrlOutParm[3].TmpPwmOnCnt>0)
			{
				tCtrlOutParm[3].TmpPwmOnCnt--;

				if(tCtrlOutParm[3].TmpPwmSwOn==1)
				{
					SetOutxDC12V(3,1);
					SetOutxRelay(3,0);
				}
				else
				{
					SetOutxRelay(3,1);
					SetOutxDC12V(3,0);
				}
			}
			else 
			{
				if(tCtrlOutParm[3].TmpPwmSwOn==1)
					SetOutxDC12V(3,0);
				else
					SetOutxRelay(3,0);

				tCtrlOutParm[3].TmpPwmSwOn=0;
			}
		}
		TMR0->ICLR = 1;
	}
}

