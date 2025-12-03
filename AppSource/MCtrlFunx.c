

/*---------------------------------------------------------------------
;Functional prototype: void DoMainCtrlLoop(void)
;
;description:
;
;On Entry:   OutpSwitch,Calc Heat/Cool TmpOutput;
;
;On Exit:    Output Duty Ratio .
---------------------------------------------------------------------*/
void DoMainCtrlFunx(uint8_t id)
{
	if(tCtrlOutParm[id].OutpSwitch>0)
	{
//-------------------------------------------------------
		if(gParcode[id].Item.CtrlStyle==1)
		{
			tCtrlOutParm[id].HeatCoolSw=1;
			tCtrlOutParm[id].PeriodTime++;
			
			if(tCtrlOutParm[id].PeriodTime>=tCtrlOutParm[id].TempPeriod)
			{
				tCtrlOutParm[id].PeriodTime = 0;
				CalcHeatTmpOutput(id);
			}
		}
		else if(gParcode[id].Item.CtrlStyle==2)
		{
			tCtrlOutParm[id].HeatCoolSw=2;
			tCtrlOutParm[id].PeriodTime++;
			
			if(tCtrlOutParm[id].PeriodTime>=tCtrlOutParm[id].TempPeriod)
			{
				tCtrlOutParm[id].PeriodTime = 0;
				CalcCoolTmpOutput(id);
			}
		}
		else if(gParcode[id].Item.CtrlStyle==3)
		{
			int16_t tmpErr;

			tmpErr = tTempRamp[id].qRefTmp - tTempRamp[id].qFedTmp;
			
			if(tmpErr > gParcode[id].Item.HeatCoolErr)
			{//start to heat...
				if(tCtrlOutParm[id].HeatCoolSw==0)
				{
					tCtrlOutParm[id].HeatCoolSw = 1;

					tCtrlOutParm[id].TempPeriod = gParcode[id].Item.HeatPeriod;

					tCtrlOutParm[id].PeriodTime = tCtrlOutParm[id].TempPeriod;
					//initial the current output temperature value...
					tTempRamp[id].qOutTmp = tTempRamp[id].qFedTmp;

					InitTempRamp(id,1);

					tTempPid[id].qOutput= 0;
					tTempPid[id].qErrP0 = 0;
					tTempPid[id].qErrD0 = 0;
					tTempPid[id].qErrD1 = 0;
				}
			}
			else if(tmpErr < -gParcode[id].Item.HeatCoolErr)
			{//start to Cool...
				if(tCtrlOutParm[id].HeatCoolSw==0)
				{
					tCtrlOutParm[id].HeatCoolSw = 2;

					tCtrlOutParm[id].TempPeriod = gParcode[id].Item.CoolPeriod;
					tCtrlOutParm[id].PeriodTime = tCtrlOutParm[id].TempPeriod;
					//initial the current output temperature value...
					tTempRamp[id].qOutTmp = tTempRamp[id].qFedTmp;

					InitTempRamp(id,0);

					tTempPid[id].qOutput= 0;
					tTempPid[id].qErrP0 = 0;
					tTempPid[id].qErrD0 = 0;
					tTempPid[id].qErrD1 = 0;
				}
			}

			if(tCtrlOutParm[id].HeatCoolSw==1)
			{
				tCtrlOutParm[id].PeriodTime++;
		
				if(tCtrlOutParm[id].PeriodTime>=tCtrlOutParm[id].TempPeriod)
				{
					tCtrlOutParm[id].PeriodTime = 0;
					CalcHeatTmpOutput(id);

					if(tTempRamp[id].Equation==1)
					{ //close to heat...
						if(tTempRamp[id].qFedTmp>=tTempRamp[id].qRefTmp)
							tCtrlOutParm[id].HeatCoolSw=0;
					}
				}
			}
			else if(tCtrlOutParm[id].HeatCoolSw==2)
			{
				tCtrlOutParm[id].PeriodTime++;
			
				if(tCtrlOutParm[id].PeriodTime>=tCtrlOutParm[id].TempPeriod)
				{
					tCtrlOutParm[id].PeriodTime = 0;
					CalcCoolTmpOutput(id);

					if(tTempRamp[id].Equation==1)
					{//close to Cool...
						if(tTempRamp[id].qFedTmp<=tTempRamp[id].qRefTmp)
							tCtrlOutParm[id].HeatCoolSw=0;
					}
				}
			}
		}
	}
}
/*---------------------------------------------------------------------
;Functional prototype: void CalcHeatTmpOutput(void)
;
;description:
;
;On Entry:	 tHeatRamp structure and tPICParm structure;
;
;On Exit: 	 Heat Output Duty Ratio .
---------------------------------------------------------------------*/
void CalcHeatTmpOutput(uint8_t id)
{
	int16_t tmpErr;

	tTempRamp[id].qSetTmp=tTempRamp[id].qRefTmp;

	if(tTempRamp[id].Equation==1)
	{
		tmpErr = tTempRamp[id].qFedTmp - tTempRamp[id].qOutTmp;

		if(tmpErr > tCtrlOutParm[id].qUpErrWarn)
		{//ERROR 3
			SetErrorCode(id,4);
		}
		else if(tmpErr < tCtrlOutParm[id].qDnErrWarn)
		{//ERROR 4
			SetErrorCode(id,5);
		}
	}
		
	CalcTempRamp(&tTempRamp[id]);

	tmpErr = tTempRamp[id].qOutTmp - tTempRamp[id].qFedTmp;

	if(tmpErr>tCtrlOutParm[id].TempErrMax)
	{
		tCtrlOutParm[id].TempErrMax = 200;
		
		tTempRamp[id].NearFlag = 0;

		tTempRamp[id].dTAccMax = tTempRamp[id].qAccTmp;
	}
	else if(tmpErr<-tCtrlOutParm[id].TempErrMax)
	{
		tCtrlOutParm[id].TempErrMax = 200;

		tTempRamp[id].dTAccMax = tTempRamp[id].qAccTmp;
	}
	else
	{
		tCtrlOutParm[id].TempErrMax = 300;

		if(tTempRamp[id].NearFlag==0)
		{
			tTempRamp[id].NearFlag = 1;
			
			tTempRamp[id].qOutTmp = tTempRamp[id].qFedTmp;
			
			tTempRamp[id].dTAccMax = 6;
		}
	}

	tTempPid[id].qRef = tTempRamp[id].qOutTmp;
	tTempPid[id].qFdb = tTempRamp[id].qFedTmp;

	CalcPidPar1(&tTempPid[id]);
	
	CalcPidFunc(&tTempPid[id]);
	
#if(TempCtrlType==TempCtrlWK04)
	if(gParcode[id].Item.CascadeSwon==2)
#else
	if(gParcode[id].Item.CascadeSwon==2)
#endif
	{
		int32_t tmpdata;
		
		if(id<2)
		{
			tSubTPid[0].qRef = tTempRamp[id].qOutTmp;
			tSubTPid[0].qFdb = tCtrlOutParm[id].qTempT2Value;

			CalcPidPar3(&tSubTPid[0]);
			CalcPidFunc(&tSubTPid[0]);
			
			tmpdata = tTempPid[id].qOutput+tSubTPid[1].qOutput;

			if(tmpdata<=0)
				tCtrlOutParm[id].TempOutPut = 0;
			else
				tCtrlOutParm[id].TempOutPut = tmpdata>>12;
		}
		else
		{
			tSubTPid[1].qRef = tTempRamp[id].qOutTmp;
			tSubTPid[1].qFdb = tCtrlOutParm[id].qTempT2Value;

			CalcPidPar3(&tSubTPid[1]);
			CalcPidFunc(&tSubTPid[1]);
			
			tmpdata = tTempPid[id].qOutput+tSubTPid[1].qOutput;

			if(tmpdata<=0)
				tCtrlOutParm[id].TempOutPut = 0;
			else
				tCtrlOutParm[id].TempOutPut = tmpdata>>12;
		}
	}
	else
	{
		tCtrlOutParm[id].TempOutPut = tTempPid[id].qOutput>>12;
	}

	if(gParcode[id].Item.HeatOutput==2)
	{
		uint16_t tmpdata;

		tmpdata = (100UL*tCtrlOutParm[id].TempOutPut)>>12;
		
		if(tmpdata > (gParcode[id].Item.HeatAnlgMax*10))
			tmpdata = gParcode[id].Item.HeatAnlgMax*10;
		else if(tmpdata < (gParcode[id].Item.HeatAnlgMin*10))
			tmpdata = gParcode[id].Item.HeatAnlgMin*10;
		
		SetOutxDACxV(id,tmpdata);
	}
	else
	{
		tCtrlOutParm[id].TmpPwmOnCnt = ((uint32_t)tTempRamp[id].MaxOutPU*tCtrlOutParm[id].TempOutPut)>>12;

		if(gParcode[id].Item.HeatOutput==1)
		{
			tCtrlOutParm[id].TmpPwmSwOn = 1;
		}
		else
		{
			tCtrlOutParm[id].TmpPwmSwOn = 2;
		}
	}
}
/*---------------------------------------------------------------------
;Functional prototype: void CalcCoolTmpOutput(void)
;
;description:
;
;On Entry:	 tCoolRamp structure and tPICParm structure;
;
;On Exit: 	 Cool Output Duty Ratio .
---------------------------------------------------------------------*/
void CalcCoolTmpOutput(uint8_t id)
{
	int16_t tmpErr;
	
	tTempRamp[id].qSetTmp=tTempRamp[id].qRefTmp;

	if(tTempRamp[id].Equation==1)
	{
		tmpErr = tTempRamp[id].qFedTmp - tTempRamp[id].qOutTmp;

		if(tmpErr > tCtrlOutParm[id].qUpErrWarn)
		{//ERROR 3
			SetErrorCode(id,4);
		}
		else if(tmpErr < tCtrlOutParm[id].qDnErrWarn)
		{//ERROR 4
			SetErrorCode(id,5);
		}
	}
	
	CalcTempRamp(&tTempRamp[id]);

	tmpErr =	tTempRamp[id].qFedTmp - tTempRamp[id].qOutTmp;

	if(tmpErr>tCtrlOutParm[id].TempErrMax)
	{
		tCtrlOutParm[id].TempErrMax = 200;
		
		tTempRamp[id].NearFlag = 0;

		tTempRamp[id].dTDecMax = tTempRamp[id].qDecTmp;
	}
	else if(tmpErr<-tCtrlOutParm[id].TempErrMax)
	{
		tCtrlOutParm[id].TempErrMax = 200;

		tTempRamp[id].dTDecMax = tTempRamp[id].qDecTmp;
	}
	else
	{
		tCtrlOutParm[id].TempErrMax = 300;

		if(tTempRamp[id].NearFlag==0)
		{
			tTempRamp[id].NearFlag = 1;
			
			tTempRamp[id].qOutTmp = tTempRamp[id].qFedTmp;
			
			tTempRamp[id].dTDecMax = 6;
		}
	}

	tTempPid[id].qRef = tTempRamp[id].qFedTmp;
	tTempPid[id].qFdb = tTempRamp[id].qOutTmp;

	CalcPidPar2(&tTempPid[id]);
	CalcPidFunc(&tTempPid[id]);
	
#if(TempCtrlType==TempCtrlWK04)
	if(gParcode[id].Item.CascadeSwon==2)
#else
	if(gParcode[id].Item.CascadeSwon==2)
#endif
	{
		int32_t tmpdata;
		
		if(id<2)
		{
			tSubTPid[0].qRef = tTempRamp[id].qOutTmp;
			tSubTPid[0].qFdb = tCtrlOutParm[id].qTempT2Value;

			CalcPidPar3(&tSubTPid[0]);
			CalcPidFunc(&tSubTPid[0]);
			
			tmpdata = tTempPid[id].qOutput+tSubTPid[1].qOutput;

			if(tmpdata<=0)
				tCtrlOutParm[id].TempOutPut = 0;
			else
				tCtrlOutParm[id].TempOutPut = tmpdata>>12;
		}
		else
		{
			tSubTPid[1].qRef = tTempRamp[id].qOutTmp;
			tSubTPid[1].qFdb = tCtrlOutParm[id].qTempT2Value;

			CalcPidPar3(&tSubTPid[1]);
			CalcPidFunc(&tSubTPid[1]);
			
			tmpdata = tTempPid[id].qOutput+tSubTPid[1].qOutput;

			if(tmpdata<=0)
				tCtrlOutParm[id].TempOutPut = 0;
			else
				tCtrlOutParm[id].TempOutPut = tmpdata>>12;
		}
	}
	else
	{
		tCtrlOutParm[id].TempOutPut = (tTempPid[id].qOutput>>12);
	}
	//-------------------added at 2025.08.22-xts---------------------
	//-------------------revised at 2025.10.14-tjh---------------------

	if(gParcode[id].Item.CoolOutput==2)
	{
		uint16_t tmpdata;

		tmpdata = (100UL*tCtrlOutParm[id].TempOutPut)>>12;

		if(tmpdata > (gParcode[id].Item.CoolAnlgMax*10))
			tmpdata = gParcode[id].Item.CoolAnlgMax*10;
		else if(tmpdata < (gParcode[id].Item.CoolAnlgMin*10))
			tmpdata = gParcode[id].Item.CoolAnlgMin*10;
		
		SetOutxDACxV(id,tmpdata);
	}
	else
	{
		tCtrlOutParm[id].TmpPwmOnCnt = ((uint32_t)tTempRamp[id].MaxOutPU*tCtrlOutParm[id].TempOutPut)>>12;

		if(gParcode[id].Item.CoolOutput==1)
		{
			tCtrlOutParm[id].TmpPwmSwOn = 1;
		}
		else
		{
			tCtrlOutParm[id].TmpPwmSwOn = 2;
		}
	}
}


