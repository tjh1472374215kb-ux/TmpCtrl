/************************************************************
*function		: Set Parameter value
************************************************************/
void SetControlMode(void)
{
	/**/
	LHA7918_Init();
}

void SetSensorType(void)
{
	if(gParcode[gCodeId].Item.SensorType==9)
	{
		stMenu.uSetError = 1;
	}
	else
	{
		int16_t tmpMin,tmpMax,tmpData;

		tmpMin = RxTempRange[gParcode[gCodeId].Item.SensorType-1][0];
		tmpMax = RxTempRange[gParcode[gCodeId].Item.SensorType-1][1];

		ParaCodeTAB[emTmpUpLimit][1]=tmpMin;
		ParaCodeTAB[emTmpUpLimit][2]=tmpMax;
		ParaCodeTAB[emTmpDnLimit][1]=tmpMin;
		ParaCodeTAB[emTmpDnLimit][2]=tmpMax;
		
		if(gParcode[gCodeId].Item.TmpUpLimit>tmpMax)
			gParcode[gCodeId].Item.TmpUpLimit=tmpMax;
		else if(gParcode[gCodeId].Item.TmpUpLimit<tmpMin)
			gParcode[gCodeId].Item.TmpUpLimit=tmpMin;

		if(gParcode[gCodeId].Item.TmpDnLimit>tmpMax)
			gParcode[gCodeId].Item.TmpDnLimit=tmpMax;
		else if(gParcode[gCodeId].Item.TmpDnLimit<tmpMin)
			gParcode[gCodeId].Item.TmpDnLimit=-tmpMin;

		if(gParcode[gCodeId].Item.InnerTemp<gParcode[gCodeId].Item.TmpDnLimit*10)
			gParcode[gCodeId].Item.InnerTemp=gParcode[gCodeId].Item.TmpDnLimit*10;
		else if(gParcode[gCodeId].Item.InnerTemp>gParcode[gCodeId].Item.TmpUpLimit*10)
			gParcode[gCodeId].Item.InnerTemp=gParcode[gCodeId].Item.TmpUpLimit*10;

		if(gParcode[gCodeId].Item.TempSetVal<gParcode[gCodeId].Item.TmpDnLimit*10)
			gParcode[gCodeId].Item.TempSetVal=gParcode[gCodeId].Item.TmpDnLimit*10;
		else if(gParcode[gCodeId].Item.TempSetVal>gParcode[gCodeId].Item.TmpUpLimit*10)
			gParcode[gCodeId].Item.TempSetVal=gParcode[gCodeId].Item.TmpUpLimit*10;

		tmpData = gParcode[gCodeId].Item.TempSetVal;
		
		LHA7918_Init();
		
#if (TempCtrlType==TempCtrlWK02)
		if((gCodeId==0&&GetInnerTmp1Flag()>0)||
				(gCodeId==1&&GetInnerTmp2Flag()>0))
			SetOutpTmpToRef(gCodeId,gParcode[gCodeId].Item.InnerTemp);
		else
#endif
			SetOutpTmpToRef(gCodeId,tmpData);
	}
}

void SetTmpSetLock(void)
{
	
}

void SetCtrlMethod(void)
{
	if(gParcode[gCodeId].Item.CtrlMethod==1)
		SetOutputSwitch(gCodeId,1);
	else
		SetOutputSwitch(gCodeId,0);
}

void SetXRunSwitch(void)
{
	
}

void SetTmpUpLimit(void)
{
	int16_t tmpData;
	
	if(gParcode[gCodeId].Item.InnerTemp<gParcode[gCodeId].Item.TmpDnLimit*10)
		gParcode[gCodeId].Item.InnerTemp=gParcode[gCodeId].Item.TmpDnLimit*10;
	else if(gParcode[gCodeId].Item.InnerTemp>gParcode[gCodeId].Item.TmpUpLimit*10)
		gParcode[gCodeId].Item.InnerTemp=gParcode[gCodeId].Item.TmpUpLimit*10;

	if(gParcode[gCodeId].Item.TempSetVal<gParcode[gCodeId].Item.TmpDnLimit*10)
		gParcode[gCodeId].Item.TempSetVal=gParcode[gCodeId].Item.TmpDnLimit*10;
	else if(gParcode[gCodeId].Item.TempSetVal>gParcode[gCodeId].Item.TmpUpLimit*10)
		gParcode[gCodeId].Item.TempSetVal=gParcode[gCodeId].Item.TmpUpLimit*10;

	tmpData = gParcode[gCodeId].Item.TempSetVal;

#if (TempCtrlType==TempCtrlWK02)
	if((gCodeId==0&&GetInnerTmp1Flag()>0)||
			(gCodeId==1&&GetInnerTmp2Flag()>0))
		SetOutpTmpToRef(gCodeId,gParcode[gCodeId].Item.InnerTemp);
	else
#endif
		SetOutpTmpToRef(gCodeId,tmpData);

}

void SetTmpDnLimit(void)
{
	int16_t tmpData;
	
	if(gParcode[gCodeId].Item.InnerTemp<gParcode[gCodeId].Item.TmpDnLimit*10)
		gParcode[gCodeId].Item.InnerTemp=gParcode[gCodeId].Item.TmpDnLimit*10;
	else if(gParcode[gCodeId].Item.InnerTemp>gParcode[gCodeId].Item.TmpUpLimit*10)
		gParcode[gCodeId].Item.InnerTemp=gParcode[gCodeId].Item.TmpUpLimit*10;

	if(gParcode[gCodeId].Item.TempSetVal<gParcode[gCodeId].Item.TmpDnLimit*10)
		gParcode[gCodeId].Item.TempSetVal=gParcode[gCodeId].Item.TmpDnLimit*10;
	else if(gParcode[gCodeId].Item.TempSetVal>gParcode[gCodeId].Item.TmpUpLimit*10)
		gParcode[gCodeId].Item.TempSetVal=gParcode[gCodeId].Item.TmpUpLimit*10;

	tmpData = gParcode[gCodeId].Item.TempSetVal;

#if (TempCtrlType==TempCtrlWK02)
	if((gCodeId==0&&GetInnerTmp1Flag()>0)||
			(gCodeId==1&&GetInnerTmp2Flag()>0))
		SetOutpTmpToRef(gCodeId,gParcode[gCodeId].Item.InnerTemp);
	else
#endif
		SetOutpTmpToRef(gCodeId,tmpData);

}

void SetInnerTemp(void)
{
#if (TempCtrlType==TempCtrlWK02)
	if(gCodeId==0&&GetInnerTmp1Flag()>0)
		SetOutpTmpToRef(gCodeId,gParcode[gCodeId].Item.InnerTemp);
#endif
}

void SetInnerTemp2(void)
{
#if (TempCtrlType==TempCtrlWK02)
	if(gCodeId==1&&GetInnerTmp2Flag()>0)
		SetOutpTmpToRef(gCodeId,gParcode[gCodeId].Item.InnerTemp2);
#endif
}

void SetUpLmtWarn(void)
{
	
}

void SetDnLmtWarn(void)
{
	
}

void SetUpErrWarn(void)
{
	SetUpDnErrWarn(gCodeId);
}

void SetDnErrWarn(void)
{
	SetUpDnErrWarn(gCodeId);
}

void SetWarnReset(void)
{
	
}

void SetWarnSwitch(void)
{
	
}

void SetCtrlStyle(void)
{
	//-----added at 2025.09.25 xts------------------------
	if(gParcode[gCodeId].Item.CtrlStyle==3)
	{	//ERROR 12
		if(gParcode[gCodeId].Item.HeatOutput==gParcode[gCodeId].Item.CoolOutput)
		{
			stMenu.uSetError = 1;
			return;
		}
		else if(gParcode[gCodeId].Item.HeatOutput<3&&gParcode[gCodeId].Item.CoolOutput<3)
		{
			stMenu.uSetError = 1;
			return;
		}
	}
}

void SetHeatCoolErr(void)
{
	
}

//-------------------------------------------
void SetHeatOutput(void)
{
	//-----added at 2025.09.25 xts------------------------
	if(gParcode[gCodeId].Item.CtrlStyle==3)
	{	//ERROR 12
		if(gParcode[gCodeId].Item.HeatOutput==gParcode[gCodeId].Item.CoolOutput)
		{
			stMenu.uSetError = 1;
			return;
		}
		else if(gParcode[gCodeId].Item.HeatOutput<3&&gParcode[gCodeId].Item.CoolOutput<3)
		{
			stMenu.uSetError = 1;
			return;
		}
	}
	
	if(gParcode[gCodeId].Item.HeatOutput==3)
	{
		if(gParcode[gCodeId].Item.CtrlStyle<3)
			SetOutxDACxV(gCodeId,0);
		
		if(gParcode[gCodeId].Item.HeatPeriod<20)
			gParcode[gCodeId].Item.HeatPeriod=20;
	}
	else
	{
		if(gParcode[gCodeId].Item.CtrlStyle<3)
			SetOutxRelay(gCodeId,0);
	}
	//------------------------------------------------
}

void SetHeatPeriod(void)
{
	if(gParcode[gCodeId].Item.HeatOutput==3)
	{
		if(gParcode[gCodeId].Item.HeatPeriod<20)
			gParcode[gCodeId].Item.HeatPeriod=20;
	}
	
	InitTempRamp(gCodeId,1);
}

void SetHeatAccRate(void)
{
	InitTempRamp(gCodeId,1);
}

void SetHeatDecRate(void)
{
	InitTempRamp(gCodeId,1);
}

void SetHeatAnlgMax(void)
{
	
}

void SetHeatAnlgMin(void)
{
	
}

void SetHeatAnlgErr(void)
{
	
}

//-------------------------------------------
void SetCoolOutput(void)
{
	if(gParcode[gCodeId].Item.CtrlStyle==3)
	{	//ERROR 12
		if(gParcode[gCodeId].Item.HeatOutput==gParcode[gCodeId].Item.CoolOutput)
		{
			stMenu.uSetError = 1;
			return;
		}
		else if(gParcode[gCodeId].Item.HeatOutput<3&&gParcode[gCodeId].Item.CoolOutput<3)
		{
			stMenu.uSetError = 1;
			return;
		}
	}
	
	if(gParcode[gCodeId].Item.CoolOutput==3)
	{
		if(gParcode[gCodeId].Item.CtrlStyle<3)
		{
			SetOutxDACxV(gCodeId,0);
		}
		if(gParcode[gCodeId].Item.CoolPeriod<20)
			gParcode[gCodeId].Item.CoolPeriod=20;
	}
	else
	{
		if(gParcode[gCodeId].Item.CtrlStyle<3)
		{
			SetOutxRelay(gCodeId,0);
		}
	}
}

void SetCoolPeriod(void)
{
	if(gParcode[gCodeId].Item.CoolOutput==3)
	{
		if(gParcode[gCodeId].Item.CoolPeriod<20)
			gParcode[gCodeId].Item.CoolPeriod=20;
	}
	
	InitTempRamp(gCodeId,0);
}

void SetCoolAccRate(void)
{
	InitTempRamp(gCodeId,0);
}

void SetCoolDecRate(void)
{
	InitTempRamp(gCodeId,0);
}

void SetCoolAnlgMax(void)
{
	
}

void SetCoolAnlgMin(void)
{
	
}

void SetCoolAnlgErr(void)
{
	
}

//-----------------------------------------
void SetCascadeSwon(void)
{
	LHA7918_Init();
}

void SetCscdT2Limit(void)
{
	
}

void SetErrCorrectedV(void)
{
	
}

void SetTemperatxUnit(void)
{
	
}
//-----------------------------------------
void SetCommAddr(void)
{
	
}

void SetCommSpeed(void)
{
	SetCommBaudrate();
}

void SetCommFormat(void)
{
	SetCommXXFormat();
}

void SetCommMode(void)
{
	
}

void SetCommTimer(void)
{
	
}
//-----------------------------------------
void SetRstDefault(void)
{
	if(gParcode[gCodeId].Item.uRstDefault==2)
		SetParaDefault();
}

void SetSwVertion(void)
{
	
}

void SetMnVertion(void)
{
	
}
//-----------------------------------------
void SetqPID01Kp(void)
{
	InitPidParm();
}

void SetqPID01Ki(void)
{
	InitPidParm();
}

void SetqPID01Kd(void)
{
	InitPidParm();
}

void SetqPID02Kp(void)
{
	InitPidParm();
}

void SetqPID02Ki(void)
{
	InitPidParm();
}

void SetqPID02Kd(void)
{
	InitPidParm();
}

void SetqPID11Kp(void)
{
	InitPidParm();
}

void SetqPID11Ki(void)
{
	InitPidParm();
}

void SetqPID11Kd(void)
{
	InitPidParm();
}

void SetqPID12Kp(void)
{
	InitPidParm();
}

void SetqPID12Ki(void)
{
	InitPidParm();
}

void SetqPID12Kd(void)
{
	InitPidParm();
}


/************************************************************
description	: Menu Setting functions
Parameters	: none.
default		: none
************************************************************/
void *MenuSettingFunc[]=
{
	(void *)SetControlMode,
	(void *)SetCtrlMethod,
	(void *)SetXRunSwitch,
	(void *)SetTmpSetLock,
	(void *)SetSensorType,
	(void *)SetTmpUpLimit,
	(void *)SetTmpDnLimit,
	(void *)SetInnerTemp,
	(void *)SetInnerTemp2,
	(void *)SetUpLmtWarn,
	(void *)SetDnLmtWarn,
	(void *)SetUpErrWarn,
	(void *)SetDnErrWarn,
	(void *)SetWarnReset,
	(void *)SetWarnSwitch,
	(void *)SetCtrlStyle,
	(void *)SetHeatCoolErr,
	
	(void *)SetHeatOutput,
	(void *)SetHeatPeriod,
	(void *)SetHeatAccRate,
	(void *)SetHeatDecRate,
	(void *)SetHeatAnlgMax,
	(void *)SetHeatAnlgMin,
	(void *)SetHeatAnlgErr,
	
	(void *)SetCoolOutput,
	(void *)SetCoolPeriod,
	(void *)SetCoolAccRate,
	(void *)SetCoolDecRate,
	(void *)SetCoolAnlgMax,
	(void *)SetCoolAnlgMin,
	(void *)SetCoolAnlgErr,
	
	(void *)SetCascadeSwon,
	(void *)SetCscdT2Limit,
	(void *)SetErrCorrectedV,
	(void *)SetTemperatxUnit,
	
	(void *)SetCommAddr,
	(void *)SetCommSpeed,
	(void *)SetCommFormat,
	(void *)SetCommMode,
	(void *)SetCommTimer,
	
	(void *)SetRstDefault,
	(void *)SetSwVertion,
	(void *)SetMnVertion,
	
	(void *)SetqPID01Kp,
	(void *)SetqPID01Ki,
	(void *)SetqPID01Kd,
	(void *)SetqPID02Kp,
	(void *)SetqPID02Ki,
	(void *)SetqPID02Kd,
	(void *)SetqPID11Kp,
	(void *)SetqPID11Ki,
	(void *)SetqPID11Kd,
	(void *)SetqPID11Kp,
	(void *)SetqPID11Ki,
	(void *)SetqPID11Kd
};

