/******************************************************************************
* @file  MappMenu.c
* @author Of JSCC
* @version  V1.0.0
* @date  05/06/2025
* @brief  This file provides all the Menu firmware functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 

#include "MappMain.h"
#include "MappMenu.h"
#include "MappShow.h"
#include "MappCode.h"
#include "MappComm.h"

#include "MCtrlMain.h"

MainMenu stMenu;

#include "MappMSet.c"
#include "MappMSub.c"

/************************************************************
*function		: MappMainMenu
*description	: deal with the key event and parameter setting.
*On Entry	: key value
*On Exit		: none
************************************************************/
void MappMainMenu(void)
{
	 //no key in.
	if(!GetMsgIfKeyIn()) 
		return;
	
	//waiting for time.
	if(stMenu.u8Wait1S) 
		return;
	
	/**/
	//tjh
	if(!stMenu.PreKeyFlag)
		PreKeyCheck();
	
	if(stMenu.PreKeyFlag)
	{
		switch(stMenu.MenuID[gCodeId])
		{
			case MENU_MAINSHOW:
				Menu_MainShow();
				break;
			case MENU_MAINPSWD:
				Menu_MainPswd();
				break;
			case MENU_MAINFUNC:
				Menu_MainFunc();
				break;
			case MENU_SUBFUNC:
				Menu_SubFunc();
				break;
			default:
				break;
		}
	}
	/**/
}
/************************************************************
*function		: Menu_MainShow
*description	: the menu for main show events
*On Entry	: key value
*On Exit		: none
************************************************************/
void Menu_MainShow(void)
{
	switch(GetMsgKeyData()){
		case KEY_MODE:
			//situation 1:When Change SetValue Temperature
				//Back to Show All
			if(GetMsgKeyCnt()==4)
			{
				stMenu.u8SelFlag=0;
				stMenu.PreKeyFlag=0;
			}
			break;
		case KEY_UP:
		{
			if(dtMain.uError[gCodeId]>0) break;
		#if (TempCtrlType==TempCtrlWK02)
			//run for InnerTemp...
			if(gCodeId==0&&GetInnerTmp1Flag()>0)
				break;
			if(gCodeId==1&&GetInnerTmp2Flag()>0)
				break;
		#endif
					long temSet,temMax;
					
					stMenu.TempFlag = 1;
					stMenu.TempTmr = 60;
					stMenu.LockTmr = 60;
					
					temSet = gParcode[gCodeId].Item.TempSetVal;
				
					if(GetMsgKeyCnt()>LongKey_50)
					{
						temSet+=500;
					}
					else if(GetMsgKeyCnt()>LongKey_05)
					{
						temSet+=50;
					}
					else
					{
						if(temSet<10000)
							temSet+=5;
						else
							temSet+=10;
					}

					temMax=gParcode[gCodeId].Item.TmpUpLimit*10;

					if(temSet>temMax)
						temSet=temMax;

					gParcode[gCodeId].Item.TempSetVal = temSet;

					stMenu.u8DatSave = 1;
					
					SetOutpTmpToRef(gCodeId,temSet);
					if(stMenu.TempHTmr<20)
						DispShowFrc2(gCodeId,temSet,1);
			/*		
			if(stMenu.LockFlag > 0)
			{
				stMenu.LockTmr=60;
				
				if(GetMsgKeyCnt()>LongKey_50)
				{
					stMenu.LockNum +=100;
				}
				else if(GetMsgKeyCnt()>LongKey_05)
				{
					stMenu.LockNum +=10;
				}
				else
				{
					stMenu.LockNum ++;
				}

				if(stMenu.LockNum>9999)
					stMenu.LockNum=9999;
				
				if(stMenu.LockHTmr<20)
					DispMenuNum1(gCodeId,stMenu.LockNum);
			}
			else
			{
				if(stMenu.LockNum==0)
				{
					long temSet,temMax;
					
					stMenu.TempFlag = 1;
					stMenu.TempTmr = 60;
					stMenu.LockTmr = 60;
					
					temSet = gParcode[gCodeId].Item.TempSetVal;
				
					if(GetMsgKeyCnt()>LongKey_50)
					{
						temSet+=500;
					}
					else if(GetMsgKeyCnt()>LongKey_05)
					{
						temSet+=50;
					}
					else
					{
						if(temSet<10000)
							temSet+=5;
						else
							temSet+=10;
					}

					temMax=gParcode[gCodeId].Item.TmpUpLimit*10;

					if(temSet>temMax)
						temSet=temMax;

					gParcode[gCodeId].Item.TempSetVal = temSet;

					stMenu.u8DatSave = 1;
					
					SetOutpTmpToRef(gCodeId,temSet);
					if(stMenu.TempHTmr<20)
						DispShowFrc2(gCodeId,temSet,1);
				}
				else
				{
					stMenu.LockFlag = 1;
					stMenu.LockNum =123;
					stMenu.LockTmr = 60;
					DispMenuNum1(gCodeId,stMenu.LockNum);
				}
			}
			*/
			break;
		}
		case KEY_DOWN:
		{
			if(dtMain.uError[gCodeId]>0) break;
		#if (TempCtrlType==TempCtrlWK02)
			//run for InnerTemp...
			if(gCodeId==0&&GetInnerTmp1Flag()>0)
				break;
			if(gCodeId==1&&GetInnerTmp2Flag()>0)
				break;
		#endif
		
					long temSet,temMin;
					
					stMenu.TempFlag = 1;
					stMenu.TempTmr = 60;
					stMenu.LockTmr = 0;
					
					if(GetMsgKeyCnt()>LongKey_50)
					{
						if(gParcode[gCodeId].Item.TempSetVal>-1500)
							gParcode[gCodeId].Item.TempSetVal-=500;
					}
					else if(GetMsgKeyCnt()>LongKey_05)
					{
						if(gParcode[gCodeId].Item.TempSetVal>-1950)
							gParcode[gCodeId].Item.TempSetVal-=50;
					}
					else
					{
						if(gParcode[gCodeId].Item.TempSetVal>-1000)
							gParcode[gCodeId].Item.TempSetVal-=5;
						else
							gParcode[gCodeId].Item.TempSetVal-=10;
					}
				
					temSet = gParcode[gCodeId].Item.TempSetVal;
				
					temMin=gParcode[gCodeId].Item.TmpDnLimit*10;

					if(temSet<temMin)
						temSet=temMin;

					gParcode[gCodeId].Item.TempSetVal = temSet;

					stMenu.u8DatSave = 1;
					SetOutpTmpToRef(gCodeId,temSet);
					if(stMenu.TempHTmr<20)
						DispShowFrc2(gCodeId,temSet,1);		
			/*
			if(gParcode[gCodeId].Item.TmpSetLock==2)
			{
				long temSet,temMin;
					
				stMenu.TempFlag = 1;
				stMenu.TempTmr = 60;

				if(GetMsgKeyCnt()>LongKey_50)
				{
					if(gParcode[gCodeId].Item.TempSetVal>-1500)
						gParcode[gCodeId].Item.TempSetVal-=500;
				}
				else if(GetMsgKeyCnt()>LongKey_05){
					if(gParcode[gCodeId].Item.TempSetVal>-1950)
						gParcode[gCodeId].Item.TempSetVal-=50;
				}
				else
				{
					if(gParcode[gCodeId].Item.TempSetVal>-1000)
						gParcode[gCodeId].Item.TempSetVal-=5;
					else
						gParcode[gCodeId].Item.TempSetVal-=10;
				}

				temSet = gParcode[gCodeId].Item.TempSetVal;
				
				temMin=gParcode[gCodeId].Item.TmpDnLimit*10;

				if(temSet<temMin)
					temSet=temMin;

				gParcode[gCodeId].Item.TempSetVal = temSet;

				stMenu.u8DatSave = 1;
				SetOutpTmpToRef(gCodeId,temSet);
				DispShowFrc2(gCodeId,temSet,1);
			}
			else if(stMenu.LockFlag > 0)
			{
				stMenu.LockTmr=60;
				
				if(GetMsgKeyCnt()>LongKey_50)
				{
					if(stMenu.LockNum>100)
						stMenu.LockNum -=100;
					else
						stMenu.LockNum = 0;
				}
				else if(GetMsgKeyCnt()>LongKey_05)
				{
					if(stMenu.LockNum>10)
						stMenu.LockNum -=10;
					else
						stMenu.LockNum = 0;
				}
				else
				{
					if(stMenu.LockNum>0)
						stMenu.LockNum --;
				}
				
				if(stMenu.LockHTmr<20)
					DispMenuNum1(gCodeId,stMenu.LockNum);
			}
			else
			{
				if(stMenu.LockNum==0)
				{
					long temSet,temMin;
					
					stMenu.TempFlag = 1;
					stMenu.TempTmr = 60;
					stMenu.LockTmr = 0;
					
					if(GetMsgKeyCnt()>LongKey_50)
					{
						if(gParcode[gCodeId].Item.TempSetVal>-1500)
							gParcode[gCodeId].Item.TempSetVal-=500;
					}
					else if(GetMsgKeyCnt()>LongKey_05)
					{
						if(gParcode[gCodeId].Item.TempSetVal>-1950)
							gParcode[gCodeId].Item.TempSetVal-=50;
					}
					else
					{
						if(gParcode[gCodeId].Item.TempSetVal>-1000)
							gParcode[gCodeId].Item.TempSetVal-=5;
						else
							gParcode[gCodeId].Item.TempSetVal-=10;
					}
				
					temSet = gParcode[gCodeId].Item.TempSetVal;
				
					temMin=gParcode[gCodeId].Item.TmpDnLimit*10;

					if(temSet<temMin)
						temSet=temMin;

					gParcode[gCodeId].Item.TempSetVal = temSet;

					stMenu.u8DatSave = 1;
					SetOutpTmpToRef(gCodeId,temSet);
					if(stMenu.TempHTmr<20)
						DispShowFrc2(gCodeId,temSet,1);
				}
				else
				{
					stMenu.LockFlag = 1;
					stMenu.LockNum =123;
					stMenu.LockTmr = 60;
					DispMenuNum1(gCodeId,stMenu.LockNum);
				}
			}
			*/
			break;
		}
		case KEY_ENTER:
			/*
			//added at 2025.09.18 xts
			if(GetMsgKeyCnt()!=4) break;
			
			if(stMenu.LockFlag>0&&stMenu.LockNum==0)
			{
				stMenu.LockFlag = 0;

				stMenu.TempFlag = 1;
				stMenu.TempTmr = 60;
				
				DispMenuNum1(gCodeId,stMenu.LockNum);
				
				DispShowFrc2(gCodeId,gParcode[gCodeId].Item.TempSetVal,1);
			}
			else
			{	//Manual Control
				if(gParcode[gCodeId].Item.XRunSwitch==1&&gParcode[gCodeId].Item.CtrlMethod==2)
				{
					if(GetOutputFlag(gCodeId)>0)
						SetOutputSwitch(gCodeId,0);
					else
						SetOutputSwitch(gCodeId,1);
				}
			}
			*/
			
			/**/
			if(GetMsgKeyCnt()==4)
			{
				//Set Value change
				if(stMenu.SVChange)
				{
					stMenu.u8SelFlag=0;
					stMenu.PreKeyFlag=0;
					stMenu.SVChange=0;
				}
				
				if(stMenu.u8SelFlag==1)
				{
					stMenu.SVChange=1;
				}
				
				//Menu Select change
				else if(stMenu.u8SelFlag==2)
				{
					stMenu.MenuID[gCodeId]=MENU_MAINPSWD;
					stMenu.u16Pswd=100;
					stMenu.u8Timeout = 20;
					DispMenuPswd(gCodeId,100);	
					stMenu.SVChange=0;					
				}
			}

			/**/	
			break;
		default:
			break;
	}
}
/************************************************************
*function		: Menu_MainShow
*description	: the menu for main show events
*On Entry	: key value
*On Exit		: none
************************************************************/
void Menu_MainPswd(void)
{
	stMenu.u8Timeout = 10;
	
	switch(GetMsgKeyData())
	{
		case KEY_MODE:
			if(GetMsgKeyCnt()==4)
			{
				stMenu.u8Timeout = 0;
				stMenu.MenuID[gCodeId]=MENU_MAINSHOW;
				/**/
				//tjh
				stMenu.u8SelFlag=2;
				stMenu.TempFlag=0;
				/**/
			}
			break;
		case KEY_ENTER:
			//check if real password?
			if(stMenu.u16Pswd==123)
			{
				stMenu.MenuID[gCodeId]=MENU_MAINFUNC;
				
				//added at 2025.12.03
				if(gCodeId==0)
					stMenu.u8FuncID = 0;
				else
					stMenu.u8FuncID = 1;
				
				DispMenuFunc(gCodeId,stMenu.u8FuncID);
			}
			else if(stMenu.u16Pswd==789)
			{
				stMenu.MenuID[gCodeId]=MENU_MAINFUNC;
				stMenu.u8FuncID = emqPID01Kp;
				DispMenuFunc(gCodeId,stMenu.u8FuncID);
			}
			break;
		case KEY_UP:
			if(GetMsgKeyCnt()>LongKey_05){
				if(stMenu.u16Pswd<989)
					stMenu.u16Pswd+=10;
				else
					stMenu.u16Pswd=999;
			}
			else{
				if(stMenu.u16Pswd<999)
					stMenu.u16Pswd++;
				else
					stMenu.u16Pswd=999;
			}
			DispMenuPswd(gCodeId,stMenu.u16Pswd);
			break;
		case KEY_DOWN:
			if(GetMsgKeyCnt()>LongKey_05){
				if(stMenu.u16Pswd>10)
					stMenu.u16Pswd-=10;
				else
					stMenu.u16Pswd=0;
			}
			else{
				if(stMenu.u16Pswd>0)
					stMenu.u16Pswd--;
			}
			DispMenuPswd(gCodeId,stMenu.u16Pswd);
			break;
		default:
			break;
	}
}
/************************************************************
*function 	: Menu_MainFunc
*description	: the menu for function item show event
*On Entry : key value
*On Exit		: none
************************************************************/
void Menu_MainFunc(void)
{
	stMenu.u8Timeout = 10;
	
	switch(GetMsgKeyData()){
		case KEY_MODE:
			if(GetMsgKeyCnt()!=4) break;
			stMenu.u8Timeout = 0;
			stMenu.MenuID[gCodeId]=MENU_MAINSHOW;
			break;
		case KEY_ENTER:
			if(GetMsgKeyCnt()!=4) break;
			
			stMenu.MenuID[gCodeId]=MENU_SUBFUNC;
		
			stMenu.u16Para = gParcode[gCodeId].u16Buff[stMenu.u8FuncID];
	
			stMenu.u16DatMin = RxTempRange[gParcode[gCodeId].Item.SensorType-1][0];
			stMenu.u16DatMax = RxTempRange[gParcode[gCodeId].Item.SensorType-1][1];

			ParaCodeTAB[emTmpUpLimit][1]=stMenu.u16DatMin;
			ParaCodeTAB[emTmpUpLimit][2]=stMenu.u16DatMax;
			ParaCodeTAB[emTmpDnLimit][1]=stMenu.u16DatMin;
			ParaCodeTAB[emTmpDnLimit][2]=stMenu.u16DatMax;
		
			stMenu.u8DatDot = GetDotBitno(stMenu.u8FuncID);
			stMenu.u16DatMax = GetMaxPara(stMenu.u8FuncID);
			stMenu.u16DatMin = GetMinPara(stMenu.u8FuncID);

			if(stMenu.u8FuncID==emInnerTemp)
			{
				stMenu.u16DatMin=gParcode[gCodeId].u16Buff[emTmpDnLimit];
				stMenu.u16DatMax=gParcode[gCodeId].u16Buff[emTmpUpLimit];
			}
			else if(stMenu.u8FuncID==emTmpUpLimit)
			{
				if(stMenu.u16DatMin<gParcode[gCodeId].u16Buff[emTmpDnLimit])
					stMenu.u16DatMin=gParcode[gCodeId].u16Buff[emTmpDnLimit];
			}
			else if(stMenu.u8FuncID==emTmpDnLimit)
			{
				if(stMenu.u16DatMax>gParcode[gCodeId].u16Buff[emTmpUpLimit])
					stMenu.u16DatMax=gParcode[gCodeId].u16Buff[emTmpUpLimit];
			}
			else if(stMenu.u8FuncID==emUpLmtWarn)
			{
				if(stMenu.u16DatMin<gParcode[gCodeId].u16Buff[emDnLmtWarn])
					stMenu.u16DatMin=gParcode[gCodeId].u16Buff[emDnLmtWarn];
			}
			else if(stMenu.u8FuncID==emDnLmtWarn)
			{
				if(stMenu.u16DatMax>gParcode[gCodeId].u16Buff[emUpLmtWarn])
					stMenu.u16DatMax=gParcode[gCodeId].u16Buff[emUpLmtWarn];
			}
			else if(stMenu.u8FuncID==emUpErrWarn)
			{
				if(stMenu.u16DatMin<gParcode[gCodeId].u16Buff[emDnErrWarn])
					stMenu.u16DatMin=gParcode[gCodeId].u16Buff[emDnErrWarn];
			}
			else if(stMenu.u8FuncID==emDnErrWarn)
			{
				if(stMenu.u16DatMax>gParcode[gCodeId].u16Buff[emUpErrWarn])
					stMenu.u16DatMax=gParcode[gCodeId].u16Buff[emUpErrWarn];
			}
			else if(stMenu.u8FuncID==emHeatAnlgMax)
			{
				if(stMenu.u16DatMin<gParcode[gCodeId].u16Buff[emHeatAnlgMin])
					stMenu.u16DatMin=gParcode[gCodeId].u16Buff[emHeatAnlgMin];
			}
			else if(stMenu.u8FuncID==emHeatAnlgMin)
			{
				if(stMenu.u16DatMax>gParcode[gCodeId].u16Buff[emHeatAnlgMax])
					stMenu.u16DatMax=gParcode[gCodeId].u16Buff[emHeatAnlgMax];
			}
			else if(stMenu.u8FuncID==emCoolAnlgMax)
			{
				if(stMenu.u16DatMin<gParcode[gCodeId].u16Buff[emCoolAnlgMin])
					stMenu.u16DatMin=gParcode[gCodeId].u16Buff[emCoolAnlgMin];
			}
			else if(stMenu.u8FuncID==emCoolAnlgMin)
			{
				if(stMenu.u16DatMax>gParcode[gCodeId].u16Buff[emCoolAnlgMax])
					stMenu.u16DatMax=gParcode[gCodeId].u16Buff[emCoolAnlgMax];
			}

			if(stMenu.u8FuncID==emWarnSwitch)
				DispMenuNum2(gCodeId,WarnOutSwTab[stMenu.u16Para]);
			else
				DispShowFrc2(gCodeId,stMenu.u16Para,stMenu.u8DatDot);
			break;
		case KEY_UP:
			if(stMenu.u16Pswd==123)
			{
				if(stMenu.u8FuncID<emuMnVertion)
					stMenu.u8FuncID++;
	#if(TempCtrlType<TempCtrlWK02)
				if(stMenu.u8FuncID==emInnerTemp2)
					stMenu.u8FuncID++;
	#endif
			}
			else if(stMenu.u16Pswd==789)
			{
				if(stMenu.u8FuncID<emqPID12Kd)
					stMenu.u8FuncID++;
			}

			//added at 2025.12.03 xts
			if(gCodeId>0)
			{
				if(stMenu.u8FuncID>=emuCommAddr&&stMenu.u8FuncID<=emuCommTimer)
					stMenu.u8FuncID = emuRstDefault;
			}
			
			DispMenuFunc(gCodeId,stMenu.u8FuncID);
			break;
		case KEY_DOWN:
			if(stMenu.u16Pswd==123)
			{
				if(gCodeId==0&&stMenu.u8FuncID>0)
					stMenu.u8FuncID--;
				else if(stMenu.u8FuncID>1)
					stMenu.u8FuncID--;
				
	#if(TempCtrlType<TempCtrlWK02)
				if(stMenu.u8FuncID==emInnerTemp2)
					stMenu.u8FuncID--;
	#endif
			}
			else if(stMenu.u16Pswd==789)
			{
				if(stMenu.u8FuncID>emqPID01Kp)
					stMenu.u8FuncID--;
			}
			//added at 2025.12.03 xts
			if(gCodeId>0)
			{
				if(stMenu.u8FuncID>=emuCommAddr&&stMenu.u8FuncID<=emuCommTimer)
					stMenu.u8FuncID = emErrCorrectedV;
			}
			DispMenuFunc(gCodeId,stMenu.u8FuncID);
			break;
		default:
			break;
	}
}
/************************************************************
*function		: Menu_SubFunc
*description	: the menu for parameter setting event
*On Entry	: key value
*On Exit		: none
************************************************************/
void Menu_SubFunc(void)
{
	stMenu.u8Timeout = 10;
	
	switch(GetMsgKeyData()){
		case KEY_MODE:
			if(GetMsgKeyCnt()!=4) break;
			stMenu.MenuID[gCodeId]=MENU_MAINFUNC;
			DispMenuFunc(gCodeId,stMenu.u8FuncID);
			break;
		case KEY_ENTER:
			if(GetMsgKeyCnt()!=4) break;
			
			stMenu.u8Wait1S = 10;
		  stMenu.uSetError = 0;
		
			SetParameterCode(stMenu.u8FuncID);

			if(stMenu.uSetError)
				DispMenuEnd(gCodeId,0);
			else
				DispMenuEnd(gCodeId,1);

			if(stMenu.u16Pswd==123)
			{
				if(stMenu.u8FuncID<emuMnVertion)
					stMenu.u8FuncID++;
			}
			else if(stMenu.u16Pswd==789)
			{
				if(stMenu.u8FuncID<emqPID12Kd)
					stMenu.u8FuncID++;
			}

			//added at 2025.12.03 xts
			if(gCodeId>0)
			{
				if(stMenu.u8FuncID>=emuCommAddr&&stMenu.u8FuncID<=emuCommTimer)
					stMenu.u8FuncID = emuRstDefault;
			}
			break;
		case KEY_UP:
			if(GetIfRWFlag(stMenu.u8FuncID)) 
				break;

			if(GetMsgKeyCnt()>LongKey_50)
			{
				stMenu.u16Para+=100;
			}
			else if(GetMsgKeyCnt()>LongKey_05)
			{
				stMenu.u16Para+=10;
			}
			else
			{
				stMenu.u16Para++;
			}

			if(stMenu.u16Para>stMenu.u16DatMax)
				stMenu.u16Para=stMenu.u16DatMax;

			if(stMenu.u8FuncID==emWarnSwitch)
				DispMenuNum2(gCodeId,WarnOutSwTab[stMenu.u16Para]);
			else
				DispShowFrc2(gCodeId,stMenu.u16Para,stMenu.u8DatDot);
			break;
		case KEY_DOWN:
			if(GetIfRWFlag(stMenu.u8FuncID)) 
				break;

			if(GetMsgKeyCnt()>LongKey_50)
			{
				if(stMenu.u16Para>(stMenu.u16DatMin+100))
					stMenu.u16Para-=100;
				else
					stMenu.u16Para = stMenu.u16DatMin;
			}
			else if(GetMsgKeyCnt()>LongKey_05){
				if(stMenu.u16Para>(stMenu.u16DatMin+10))
					stMenu.u16Para-=10;
				else
					stMenu.u16Para = stMenu.u16DatMin;
			}
			else
			{
				if(stMenu.u16Para>stMenu.u16DatMin)
					stMenu.u16Para--;
			}

			if(stMenu.u16Para<stMenu.u16DatMin)
				stMenu.u16Para=stMenu.u16DatMin;
			
			if(stMenu.u8FuncID==emWarnSwitch)
				DispMenuNum2(gCodeId,WarnOutSwTab[stMenu.u16Para]);
			else
				DispShowFrc2(gCodeId,stMenu.u16Para,stMenu.u8DatDot);
			break;
		default:
 			break;
	}
}
/************************************************************
*function		: MenuTime100MS
*description	: supply 100ms for menu events.
*On Entry	: none
*On Exit		: none
************************************************************/
void MappMenu100MS(void)
{
	if(stMenu.u8Wait1S>0)
	{
		stMenu.u8Wait1S--;
		
		if(stMenu.u8Wait1S==0)
		{
			stMenu.MenuID[gCodeId]=MENU_MAINFUNC;
			DispMenuFunc(gCodeId,stMenu.u8FuncID);
		}
	}

		
	if(stMenu.u8SelFlag>0)
	{
		if(stMenu.MenuID[gCodeId]==1
			&&dtMain.uError[gCodeId]==0)
		{
			//change SV
			if(stMenu.u8SelFlag==1)
			{
				/*
				//make sure other SV have been lit
				if(stMenu.SVtemp)
				{
					stMenu.SVtemp=0;

#if TempCtrlType==TempCtrlWK02
					DispShowFrc2(0,gParcode[0].Item.TempSetVal,1);
					if(gParcode[0].Item.ControlMode==1)
					{
						DispShowFrc2(1,gParcode[1].Item.TempSetVal,1);
					}
#else //TempCtrlType==TempCtrlWK04
					DispShowFrc2(0,gParcode[0].Item.TempSetVal,1);
					if(gParcode[0].Item.ControlMode<4)
						DispShowFrc2(1,gParcode[1].Item.TempSetVal,1);
					if(gParcode[0].Item.ControlMode!=3)
						DispShowFrc2(2,gParcode[2].Item.TempSetVal,1);
					if(gParcode[0].Item.ControlMode==1 || gParcode[0].Item.ControlMode==4)
						DispShowFrc2(3,gParcode[3].Item.TempSetVal,1);
#endif	
				}
				*/			
				if(stMenu.TempHTmr<5)
				{
					stMenu.TempHTmr++;
					if(stMenu.TempHTmr==5)
					{
						stMenu.TempLTmr=0;
					}
					DispShowFrc2(gCodeId,gParcode[gCodeId].Item.TempSetVal,1);
				}
				else if(stMenu.TempLTmr<5)
				{
					stMenu.TempLTmr++;
					if(stMenu.TempLTmr==5)
					{
						stMenu.TempHTmr=0;
					}
					DispMenuOff2(gCodeId);
				}		
			}
			
			else if(stMenu.u8SelFlag==2)
			{
				//other channel dispeare
				for(uint8_t i=0;i<4;i++)
				{
					if(gCodeId-i)
					{
						DispMenuOff1(i);
						DispMenuOff2(i);				
					}
				}			
				if(stMenu.MenuSelHTmr<20)
				{
					stMenu.MenuSelHTmr++;
					if(stMenu.MenuSelHTmr==20)
					{
						stMenu.MenuSelLTmr=0;
					}
					DispShowFrc1(gCodeId,tCtrlOutParm[gCodeId].GetTempT1Val,1);
					DispShowFrc2(gCodeId,gParcode[gCodeId].Item.TempSetVal,1);
				}
				else if(stMenu.MenuSelLTmr<5)
				{
					stMenu.MenuSelLTmr++;
					if(stMenu.MenuSelLTmr==5)
					{
						stMenu.MenuSelHTmr=0;
					}
					DispMenuOff1(gCodeId);
					DispMenuOff2(gCodeId);
				}		
			}
		}
	}			////
	else if(stMenu.u8SelFlag==0)
	{
		if(stMenu.SVChange==1)
		{
			if(stMenu.TempHTmr<20)
			{
				stMenu.TempHTmr++;
				if(stMenu.TempHTmr==20)
				{
					stMenu.TempLTmr=0;
				}
				DispShowFrc2(gCodeId,gParcode[gCodeId].Item.TempSetVal,1);
			}
			else if(stMenu.TempLTmr<5)
			{
				stMenu.TempLTmr++;
				if(stMenu.TempLTmr==5)
				{
					stMenu.TempHTmr=0;
				}
				DispMenuOff2(gCodeId);
			}					
		}
		else
		{
			DispShowFrc1(0,T1TempValue(),1);
			DispShowFrc1(1,T2TempValue(),1);
			DispShowFrc1(2,T3TempValue(),1);
			DispShowFrc1(3,T4TempValue(),1);
			
			DispShowFrc2(0,gParcode[0].Item.TempSetVal,1);
			DispShowFrc2(1,gParcode[1].Item.TempSetVal,1);
			DispShowFrc2(2,gParcode[2].Item.TempSetVal,1);
			DispShowFrc2(3,gParcode[3].Item.TempSetVal,1);
			/*
			for(uint8_t i=0;i<4;i++)
			{
				DispShowFrc1(i,T1TempValue(),1);
				DispShowFrc2(i,gParcode[i].Item.TempSetVal,1);
			}	
			*/			
		}		
	}
}

/************************************************************
*function		: MenuTime1000MS
*description	: supply 1000ms for menu events.
*On Entry	: none
*On Exit		: none
************************************************************/
void MenuTime1000MS(void)
{
	if(stMenu.u8Timeout>0)
	{
		stMenu.u8Timeout--;
		
		if(stMenu.u8Timeout==0)
		{
			stMenu.MenuID[gCodeId]=1;
		}
	}

	if(stMenu.LockTmr>0)
	{
		stMenu.LockTmr--;

		if(stMenu.LockTmr==0)
		{
			stMenu.LockFlag = 0;
			//added at 2025.07.30
			stMenu.LockNum =123;
			
			DispShowFrc1(gCodeId,tCtrlOutParm[gCodeId].GetTempT1Val,1);
		}
	}

	if(stMenu.TempTmr>0)
	{
		stMenu.TempTmr--;

		if(stMenu.TempTmr==0)
		{
			stMenu.TempFlag = 0;

			DispShowFrc2(gCodeId,gParcode[gCodeId].Item.TempSetVal,1);
		}
	}
}
/************************************************************
*function		: MappMenu_Init
*description	: initial data about menu parameters.
*On Entry	: none
*On Exit		: none
************************************************************/
void MappMenu_Init(void)
{
	gCodeId = 0;
	
	stMenu.MenuID[0] = 1;
	stMenu.MenuID[1] = 1;
	stMenu.MenuID[2] = 1;
	stMenu.MenuID[3] = 1;
	
	stMenu.u8FuncID = 0;
	stMenu.u8Timeout = 0;
	stMenu.u8Wait1S = 0;
	stMenu.u8DatSave = 0;
	stMenu.LockFlag = 0;
	stMenu.LockNum = 123;
}

/**/
void PreKeyCheck(void)
{
	if(GetMsgKeyData()==KEY_MODE)
	{
		/**/
		//short press
		if(GetMsgKeyCnt()==4)
			stMenu.u8SelFlag=1;
		//long press
		if(GetMsgKeyCnt()>LongKey_50)
			stMenu.u8SelFlag=2;		
	}
	/**/
	
	if(!stMenu.u8SelFlag)
		return;
	
	if(GetMsgKeyData()==KEY_DOWN)
	{
		gCodeId++;
		
		if(gCodeId==4)
			gCodeId=0;
		
		stMenu.SVtemp=1;
	}
	else if(GetMsgKeyData()==KEY_UP)
	{
		gCodeId--;
		
		if(gCodeId<0)
			gCodeId=3;
		
		stMenu.SVtemp=1;
	}	
	
	if(GetMsgKeyData()==KEY_ENTER)
		stMenu.PreKeyFlag=1;
	
}
/**/
