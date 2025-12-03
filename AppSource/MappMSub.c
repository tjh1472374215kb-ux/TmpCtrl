
/************************************************************
*function		: GetParaChkSum
*description	: Count the checksum...
************************************************************/
uint16_t GetParaChkSum(int16_t *strbuf)
{
	uint16_t u8cnt,uChkSum;
	
	uChkSum = 0x1234;
	
	for(u8cnt=0;u8cnt<emuRstDefault;u8cnt++)
	{
		uChkSum^=strbuf[u8cnt];

		if(uChkSum==0)
			uChkSum=0x1234;
		else
			uChkSum <<= 1;
	}

	return uChkSum;
}
/************************************************************
*function		: SetParameterCode
*description	: Save the parameter to rom...
************************************************************/
void SetParameterCode(uint16_t uitem)
{
	if(GetIfRWFlag(uitem)&0x10) 
	{
		stMenu.uSetError = 1;
		return;
	}

	if(stMenu.u16Para!=gParcode[gCodeId].u16Buff[uitem])
	{
		int16_t tmpParm;
		
		stMenu.u8DatSave = 1;

		tmpParm = gParcode[gCodeId].u16Buff[uitem];

		gParcode[gCodeId].u16Buff[uitem] = stMenu.u16Para;
		
		((void(*)(void))(MenuSettingFunc[uitem]))();

		if(stMenu.uSetError>0)
			gParcode[gCodeId].u16Buff[uitem] = tmpParm;
			
		gParcode[gCodeId].Item.uCheckSum0=GetParaChkSum(gParcode[gCodeId].u16Buff);
	}
}
/************************************************************
*function		: DoSave1Para
*description	: save one parameter from other comm.
************************************************************/
uint8_t DoSave1FromComm(uint8_t uitem,uint16_t uPara)
{
	stMenu.uSetError = 0;
	stMenu.u16Para = uPara;

	if(GetIfRWFlag(uitem)&0x20)
	{
		stMenu.uSetError = 1;
		return 1;
	}

	if(stMenu.u16Para<ParaCodeTAB[uitem][1]||
		stMenu.u16Para>ParaCodeTAB[uitem][2])
	{
		stMenu.uSetError = 3;
		return 3;
	}
		
	if(stMenu.u16Para!=gParcode[gCodeId].u16Buff[uitem])
	{
		int16_t tmpParm;
		
		stMenu.u8DatSave = 1;

		tmpParm = gParcode[gCodeId].u16Buff[uitem];

		gParcode[gCodeId].u16Buff[uitem] = stMenu.u16Para;
		
		((void(*)(void))(MenuSettingFunc[uitem]))();

		if(stMenu.uSetError>0)
			gParcode[gCodeId].u16Buff[uitem] = tmpParm;
			
		gParcode[gCodeId].Item.uCheckSum0=GetParaChkSum(gParcode[gCodeId].u16Buff);
	}
	
	return stMenu.uSetError;
}
/************************************************************
*function		: DoSavenParas
*description	: save n parameters from other comm.
************************************************************/
uint8_t DoSavenFromComm(uint8_t u8Item,uint8_t ulen,uint16_t* buf)
{
	uint8_t u8i,u8j;
	
	stMenu.uSetError = 0;
	
	for(u8i=0,u8j=u8Item;u8i<ulen;u8i++,u8j++){
		stMenu.u16Para = buf[u8i];

		if(GetIfRWFlag(u8j)&0x20)
		{
			stMenu.uSetError = 1;
			return 1;
		} 
			
		if(stMenu.u16Para<ParaCodeTAB[u8j][1]||
			stMenu.u16Para>ParaCodeTAB[u8j][2]){
			stMenu.uSetError = 3;
			return 3;
		}

		if(stMenu.u16Para!=gParcode[gCodeId].u16Buff[u8j])
		{
			int16_t tmpParm;
			
			stMenu.u8DatSave = 1;

			tmpParm = gParcode[gCodeId].u16Buff[u8j];

			gParcode[gCodeId].u16Buff[u8j] = stMenu.u16Para;
			
			((void(*)(void))(MenuSettingFunc[u8j]))();

			if(stMenu.uSetError>0)
			{
				gParcode[gCodeId].u16Buff[u8j] = tmpParm;

				gParcode[gCodeId].Item.uCheckSum0=GetParaChkSum(gParcode[gCodeId].u16Buff);
				
				return 3;
			}
		}
	}

	gParcode[gCodeId].Item.uCheckSum0=GetParaChkSum(gParcode[gCodeId].u16Buff);

	return stMenu.uSetError;
}

/************************************************************
*function:SetParaDefault
*description: 
************************************************************/
void SetParaDefault(void)
{
	SetCodeDefault();
	
	gParcode[gCodeId].Item.uCheckSum0=GetParaChkSum(gParcode[gCodeId].u16Buff);

	gParcode[gCodeId].Item.TempSetVal = 1000;
	
	SetCodeInitial();
}
/************************************************************
*function		: MainPara_Init
*description	: set parameter code to initial value.
*On Entry	: none.
*On Exit		: noe
************************************************************/
void SetCodeInitial(void)
{
	SetTempFlag(gCodeId,1);
	
	SetUpDnErrWarn(gCodeId);
	
	InitTempRamp(gCodeId,1);
	
	SetOutpTmpToRef(gCodeId,gParcode[gCodeId].Item.TempSetVal);

	//Auto to run...
	if(gParcode[gCodeId].Item.CtrlMethod==1)
	{
		SetOutputSwitch(gCodeId,1);
	}
	else
	{
		SetOutputSwitch(gCodeId,0);
	}
	
	if(gCodeId==0)
	{
		SetCommBaudrate();
		SetCommXXFormat();
	}
}

/************************************************************
*function:SaveParaToRom
*description: 
************************************************************/
void SaveParaToRom(void)
{
	if(stMenu.u8DatSave>0)
	{
		stMenu.u8DatSave=0;

		GPIOResetOutput();
		
		SaveCodeAtRom0(gParcode[0].u32Buff);
	}
}

