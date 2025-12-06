/******************************************************************************
* @file  MappMain.c
* @author Of JSCC
* @version  V1.0.0
* @date  05/06/2025
* @brief  This file provides all the main loop firmware functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 

#include "MappMain.h"
#include "MappShow.h"
#include "MappMenu.h"
#include "MappCode.h"
#include "MappComm.h"
#include "MappTest.h"

#include "MCtrlMain.h"

tSysTime dtSysTime;

tMainPara dtMain;

int main(void)
{	
	uint16_t delayCnt;

	delayCnt = 0x0fff;
	while(delayCnt--);

	SYSConfiguration();
	
	TMRConfiguration();
	
	GPIOConfiguration();
	UARTConfiguration();
	
	ADCConfiguration();
	CCPConfiguration();

	NVICConfiguration();

	dtMain.U8PwrOn = 0;
	dtMain.U8InitStp=0;
	dtMain.U8InitDly=500;
	
//-------------------------Test Function----------------------------------
	/*
	tTestPara.MTestStep = 1;

	while(1)
	{
		if(tTestPara.MTestStep==0)
		{
			break;
		}
		else
		{
			if(tTestPara.MTestStep>1)
				DoModbusScan();

			if(tTestPara.MTestStep>2)
				MappIOCntFunc();
			
			if(dtSysTime.uTimeTick>0)
			{
				dtSysTime.uTimeTick=0;
				dtSysTime.uTimeStep++;

				MappUxComTime();
				
				MappMTestFunc();
				
				if(dtSysTime.uTimeStep==1)
					MappTimeCnt();
				else if(dtSysTime.uTimeStep==2)
					DoLedKeyScan();
				else if(dtSysTime.uTimeStep==3)
				{
					//MappUxComTime();
				}
				else
				{
					dtSysTime.uTimeStep = 0;
				}
			}
		}
	}
	*/
//--------------------------Power on----------------------------------
	while(1)
	{
		if(dtMain.U8PwrOn==0) //power on
		{
			if(dtSysTime.uTimeTick>0)
			{
				dtSysTime.uTimeTick=0;
				dtSysTime.uTimeStep++;
				
				if(dtSysTime.uTimeStep&0x01)
				{
					MappPowerOn();
					DoLedKeyScan();
				}

				if(dtSysTime.uTimeStep&0x03)
					MappTimeCnt();
				
				if(dtSysTime.uTimeStep>3)
					dtSysTime.uTimeStep=0;
			}
		}
		else
		{
			break;
		}
	}

//-----------------------MainLoop----------------------------------------
	while(1)
	{
		DoModbusScan();
		
		if(dtSysTime.uTimeTick>0)
		{
			dtSysTime.uTimeTick=0;
			dtSysTime.uTimeStep++;

			MappUxComTime();

			//tjh
			if(dtMain.uError[0]==0&&dtMain.uError[1]==0)
				DoXnScanLoop();
			
			if(dtSysTime.uTimeStep&0x01)
			{
				DoLedKeyScan();
			}
			else
			{
				DoLedBitScan();
			}

			if(dtSysTime.uTimeStep==1)
			{
				MappTimeCnt();
			}
			else if(dtSysTime.uTimeStep==2)
			{
				//if(dtMain.uError<2)
				MappMainMenu();
			}
			else if(dtSysTime.uTimeStep==3)
			{
			
			}
			else 
			{
				dtSysTime.uTimeStep = 0;
			}
		}
		
		if(dtMain.uError[0]>0)
		{
			DoWarnAutoReset();

			if(dtSysTime.u81000MS>0)
			{
				dtSysTime.u81000MS=0;
                
				if(stMenu.MenuID[0]==1)
				{
					if(dtMain.U8ErrSlip)
					{
						dtMain.U8ErrSlip=0;
						DispErrorCode(0,dtMain.uError[0]-1);
					}
					else{
						dtMain.U8ErrSlip=1;
						DispErrorCode(0,0xefff);
					}
				}
			}
			//Press Reset Key
			if(GetMsgKeyData()==KEY_ENTER&&GetMsgKeyCnt()>100)
			{
				if(gParcode[0].Item.WarnReset==2)
					SetErrorCode(0,0);
			}
		}
		
		if(dtMain.uError[1]>0)
		{
			DoWarnAutoReset();

			if(dtSysTime.u81000MS>0)
			{
				dtSysTime.u81000MS=0;
                
				if(stMenu.MenuID[1]==1)
				{
					if(dtMain.U8ErrSlip)
					{
						dtMain.U8ErrSlip=0;
						DispErrorCode(1,dtMain.uError[1]-1);
					}
					else{
						dtMain.U8ErrSlip=1;
						DispErrorCode(1,0xefff);
					}
				}
			}
			//Press Reset Key
			if(GetMsgKeyData()==KEY_ENTER&&GetMsgKeyCnt()>100)
			{
				if(gParcode[1].Item.WarnReset==2)
					SetErrorCode(1,0);
			}
		}

		if(dtMain.uError[2]>0)
		{
			DoWarnAutoReset();

			if(dtSysTime.u81000MS>0)
			{
				dtSysTime.u81000MS=0;
                
				if(stMenu.MenuID[2]==1)
				{
					if(dtMain.U8ErrSlip)
					{
						dtMain.U8ErrSlip=0;
						DispErrorCode(2,dtMain.uError[2]-1);
					}
					else{
						dtMain.U8ErrSlip=1;
						DispErrorCode(2,0xefff);
					}
				}
			}
			//Press Reset Key
			if(GetMsgKeyData()==KEY_ENTER&&GetMsgKeyCnt()>100)
			{
				if(gParcode[2].Item.WarnReset==2)
					SetErrorCode(2,0);
			}
		}

		if(dtMain.uError[3]>0)
		{
			DoWarnAutoReset();

			if(dtSysTime.u81000MS>0)
			{
				dtSysTime.u81000MS=0;
                
				if(stMenu.MenuID[3]==1)
				{
					if(dtMain.U8ErrSlip)
					{
						dtMain.U8ErrSlip=0;
						DispErrorCode(3,dtMain.uError[3]-1);
					}
					else{
						dtMain.U8ErrSlip=1;
						DispErrorCode(3,0xefff);
					}
				}
			}
			//Press Reset Key
			if(GetMsgKeyData()==KEY_ENTER&&GetMsgKeyCnt()>100)
			{
				if(gParcode[3].Item.WarnReset==2)
					SetErrorCode(3,0);
			}
		}
		{
			if(dtSysTime.u810MS)
			{
				dtSysTime.u810MS=0;

				Do485Time10MS();

				/* ADC数据更新 */
				ADCPanelUpdate();       //2025.9.19 by
			}

			if(dtSysTime.u8100MS)
			{
				dtSysTime.u8100MS=0;
				
				MappMenu100MS();

				/* 计算温度值 */
				CalcTempValue();       //2025.9.19 by
				
				SetRxINTmpToFed(0,T1TempValue());
				SetRxINTmpToFed(1,T2TempValue());
				SetRxINTmpToFed(2,T3TempValue());
				SetRxINTmpToFed(3,T4TempValue());
			}

			if(dtSysTime.u81000MS)
			{
				dtSysTime.u81000MS=0;
				DoMainCtrlLoop();
				MenuTime1000MS();

				if(LHAData.LHAInitTmr<10)       //2025.9.19 by
					LHAData.LHAInitTmr++;
			}
		}
	}
}
/************************************************************
*function 	: MappTimerCnt
*description	: It supplys the times to system application.
*On Entry : 2ms
*On Exit		: none
************************************************************/
void MappTimeCnt(void)
{
	if(dtSysTime.u8Tm1Cnt<4)
		dtSysTime.u8Tm1Cnt++;
	else{
		dtSysTime.u8Tm1Cnt=0;
		dtSysTime.u810MS =1;
		if(dtSysTime.u8Tm2Cnt<9)
			dtSysTime.u8Tm2Cnt++;
		else{
			dtSysTime.u8Tm2Cnt=0; 
			dtSysTime.u8100MS =1;
			if(dtSysTime.u8Tm3Cnt<9)
				dtSysTime.u8Tm3Cnt++;
			else{
				dtSysTime.u8Tm3Cnt=0;
				dtSysTime.u81000MS =1;
			}
		}
	}
}

/************************************************************
*function 	:MappPowerOn
*description	: Set the setting parameter for default value.
*On Entry : none
*On Exit		: none
************************************************************/
void MappPowerOn(void)
{
	switch(dtMain.U8InitStp)
	{
		case 0:
			if(dtMain.U8InitDly>0)
				dtMain.U8InitDly--;
			else{
				MappMenu_Init();
				
				gCodeId = 0;
				SetParaDefault();
				gCodeId = 1;
				SetParaDefault();
				gCodeId = 2;
				SetParaDefault();
				gCodeId = 3;
				SetParaDefault();
				gCodeId = 0;
				dtMain.U8InitStp=4;
				
			}
			break;
		case 1:
		{
			uint16_t tmpdata;

			dtMain.u8CheckER = 0;
			
			ReadCodeAtRom0(0,gParcode[0].u32Buff);

			tmpdata=GetParaChkSum(gParcode[0].u16Buff);
			
			if(tmpdata!=gParcode[0].Item.uCheckSum0)
				dtMain.u8CheckER |= 1;

			ReadCodeAtRom0(1,gParcode[1].u32Buff);

			tmpdata=GetParaChkSum(gParcode[1].u16Buff);
			
			if(tmpdata!=gParcode[1].Item.uCheckSum0)
				dtMain.u8CheckER |= 2;

#if (TempCtrlType==TempCtrlWK04)
			ReadCodeAtRom0(2,gParcode[2].u32Buff);

			tmpdata=GetParaChkSum(gParcode[2].u16Buff);
			
			if(tmpdata!=gParcode[2].Item.uCheckSum0)
				dtMain.u8CheckER |= 4;

			ReadCodeAtRom0(3,gParcode[3].u32Buff);

			tmpdata=GetParaChkSum(gParcode[3].u16Buff);
			
			if(tmpdata!=gParcode[3].Item.uCheckSum0)
				dtMain.u8CheckER |= 8;
#endif
			if(dtMain.u8CheckER==0)
			{
				dtMain.U8InitStp=2;
			}
			else
			{
				dtMain.U8InitStp=3;
			}
		}
			break;
		case 2:
		{
			uint16_t ui;
			
			ParCode tmpcode;

			dtMain.u8CheckER = 0;
			
			ReadCodeAtRom1(0,tmpcode.u32Buff);

			for(ui=0;ui<ParmMaxBuff;ui++)
			{
				if(gParcode[0].u32Buff[ui]!=tmpcode.u32Buff[ui])
					break;
			}

			if(ui<ParmMaxBuff)
			{
				dtMain.u8CheckER++;
			}

			ReadCodeAtRom1(1,tmpcode.u32Buff);

			for(ui=0;ui<ParmMaxBuff;ui++)
			{
				if(gParcode[1].u32Buff[ui]!=tmpcode.u32Buff[ui])
					break;
			}

			if(ui<ParmMaxBuff)
			{
				dtMain.u8CheckER++;
			}

#if (TempCtrlType==TempCtrlWK04)

			ReadCodeAtRom1(2,tmpcode.u32Buff);

			for(ui=0;ui<ParmMaxBuff;ui++)
			{
				if(gParcode[2].u32Buff[ui]!=tmpcode.u32Buff[ui])
					break;
			}

			if(ui<ParmMaxBuff)
			{
				dtMain.u8CheckER++;
			}

			ReadCodeAtRom1(3,tmpcode.u32Buff);

			for(ui=0;ui<ParmMaxBuff;ui++)
			{
				if(gParcode[3].u32Buff[ui]!=tmpcode.u32Buff[ui])
					break;
			}

			if(ui<ParmMaxBuff)
			{
				dtMain.u8CheckER++;
			}
#endif

			if(dtMain.u8CheckER>0)
				SaveCodeAtRom1(gParcode[0].u32Buff);
			
			dtMain.U8InitStp=4;
		}
			break;
		case 3:
		{
			uint16_t tmpdata;
			
			if(dtMain.u8CheckER&0x01)
			{
				ReadCodeAtRom1(0,gParcode[0].u32Buff);

				tmpdata=GetParaChkSum(gParcode[0].u16Buff);

				if(tmpdata!=gParcode[0].Item.uCheckSum0)
				{
					SetErrorCode(0,1);
				}
			}

			if(dtMain.u8CheckER&0x02)
			{
				ReadCodeAtRom1(1,gParcode[1].u32Buff);

				tmpdata=GetParaChkSum(gParcode[1].u16Buff);

				if(tmpdata!=gParcode[1].Item.uCheckSum0)
				{
					SetErrorCode(1,1);
				}
			}
#if (TempCtrlType==TempCtrlWK04)
			if(dtMain.u8CheckER&0x04)
			{
				ReadCodeAtRom1(2,gParcode[2].u32Buff);

				tmpdata=GetParaChkSum(gParcode[2].u16Buff);

				if(tmpdata!=gParcode[2].Item.uCheckSum0)
				{
					SetErrorCode(2,1);
				}
			}

			if(dtMain.u8CheckER&0x08)
			{
				ReadCodeAtRom1(3,gParcode[3].u32Buff);

				tmpdata=GetParaChkSum(gParcode[3].u16Buff);

				if(tmpdata!=gParcode[3].Item.uCheckSum0)
				{
					SetErrorCode(3,1);
				}
			}
#endif
			SaveCodeAtRom0(gParcode[0].u32Buff);

			dtMain.U8InitStp=4;
		}
			break;
		case 4:
			NVICConfiguration();
			dtMain.U8InitStp++;
			break;
		case 5:
			dtMain.U8InitStp++;
			break;
		case 6:
			dtMain.U8InitStp++;
			break;
		case 7:
			gCodeId = 0;
			SetCodeInitial();
			gCodeId = 1;
			SetCodeInitial();
			gCodeId = 2;
			SetCodeInitial();
			gCodeId = 3;
			SetCodeInitial();
			gCodeId = 0;
			dtMain.U8InitStp++;
			break;
		case 8:
			dtMain.U8InitStp++;
			break;
		case 9:
			dtMain.U8InitStp++;
			break;
		case 10:
			dtMain.U8InitStp++;
			break;
		case 11:
			LVDConfiguration();
			dtMain.U8InitStp++;
			break;
		case 12:							//2025.8.22
			InitPidParm();
			dtMain.U8InitStp++;
			break;
		case 13:
			LHA7918_Init();
			dtMain.U8PwrOn=1;
			dtMain.U8InitStp++;
			dtMain.LHAInitTmr=0;
			break;
		default:
			break;
	}
}
/************************************************************
*function 	: SetErrorCode
*description	: Set the setting parameter for default value.
*On Entry : Error Code
*On Exit		: none
************************************************************/
void SetErrorCode(uint8_t id,uint8_t uError)
{
	dtMain.uError[id] = uError;

	if(dtMain.uError[id]>0)
	{
		uint16_t BitError;//,BakupOut;

		if(stMenu.MenuID[id]==1)
			DispErrorCode(id,uError-1);

		SetAlamFlag(id,1);
		
		if(dtMain.uError[id]==6||dtMain.uError[id]==7)
		{
			if(GetOutputFlag(id)>0)
			{
				if(gParcode[id].Item.HeatOutput==2&&gParcode[id].Item.CtrlStyle==1)
				{
					SetOutxDACxV(id,gParcode[id].Item.HeatAnlgErr*10);
				}
				else if(gParcode[id].Item.CoolOutput==2&&gParcode[id].Item.CtrlStyle==2)
				{
					SetOutxDACxV(id,gParcode[id].Item.CoolAnlgErr*10);
				}
				else
				{
					SetOutputSwitch(id,0);
				}
			}
		}
		//ERR-1 温度上限报警
		else if(dtMain.uError[id]==2)
		{
			BitError = WarnOutSwTab[gParcode[id].Item.WarnSwitch]/1000;
			
			if(BitError>0)
				P_RELAY1_H;

			SetOutputSwitch(id,0);
		}//ERR-2 温度下限报警
		else if(dtMain.uError[id]==3)
		{
			BitError = (WarnOutSwTab[gParcode[id].Item.WarnSwitch]%1000)/100;
			
			if(BitError>0)
				P_RELAY1_H;

			SetOutputSwitch(id,0);
		}//ERR-3 温度偏差上限报警
		else if(dtMain.uError[id]==4)
		{
			BitError = (WarnOutSwTab[gParcode[id].Item.WarnSwitch]%100)/10;
			
			if(BitError>0)
				P_RELAY1_H;

			SetOutputSwitch(id,0);
		}//ERR-4 温度偏差下限报警
		else if(dtMain.uError[id]==5)
		{
			BitError = WarnOutSwTab[gParcode[id].Item.WarnSwitch]%10;
			
			if(BitError>0)
				P_RELAY1_H;

			SetOutputSwitch(id,0);
		}//ERR-5/6 传感器断线报警/通信超时报警
	}
	else
	{
		P_RELAY1_L;

		SetAlamFlag(id,0);
		
		dtMain.uReset[id] = 0;

		//Auto to run... added at 2025.09.18
		if(gParcode[id].Item.XRunSwitch==1&&gParcode[id].Item.CtrlMethod==1)
		{
			SetOutputSwitch(id,1);
		}
		else
		{
			SetOutputSwitch(id,0);
		}
	}
}

uint16_t GetErrorCode(uint8_t id)
{
	return dtMain.uError[id];
}

void ResetErrCode(void)
{
	dtMain.uReset[0] = 1;
}

/******************************************************************************
*Function 		: void TMR0_IRQHandler(ui08 on)
*Description	: it sets as a regular time:
							: 1.0.5 ms Handler
*******************************************************************************/
void SysTick_Handler(void)
{
	dtSysTime.uTimeTick++;
}
/***********************************************************************************************************************
* Function Name: LVI_IRQHandler
* Description  : LVD Handler
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
void LVI_IRQHandler(void)
{
	SaveParaToRom();
}

