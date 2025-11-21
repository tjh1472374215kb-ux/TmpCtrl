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
	
	//2025.10.18 tjh
	switch(stMenu.u8MenuID){
#if TempCtrlType<TempCtrlWK02
		case MENU_MAINSHOW:
			Menu_MainShow();
			break;
#else
		case MENU_MAINSHOW:
			Menu_WKMainShow();
			break;
		case MENU_CHANSEL:
			Menu_ChannelSel();
			break;
#endif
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
			if(GetMsgKeyCnt()>LongKey_50)
			{
				stMenu.u8MenuID=MENU_MAINPSWD;
				stMenu.u16Pswd=100;
				stMenu.u8Timeout = 20;
				DispMenuPswd(100);
			}
			break;
		case KEY_UP:
			if(dtMain.uError>0) break;
			//run for InnerTemp...
			if(GetInnerTempFlag()>0)
				break;
			if(gParcode.Item.TmpSetLock==2)
			{
				long temSet,temMax;
					
				stMenu.TempFlag = 1;
				stMenu.TempTmr = 60;

				temSet = gParcode.Item.TempSetVal;
				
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

				if(gParcode.Item.TemperatxUnit==2)
				{
					temMax = gParcode.Item.TmpUpLimit*18+320;

					if(temSet>temMax)
						temSet=temMax;

					gParcode.Item.TempSetVal = temSet;

					temSet = (temSet-320)*5/9;
				}
				else
				{
					temMax=gParcode.Item.TmpUpLimit*10;

					if(temSet>temMax)
						temSet=temMax;

					gParcode.Item.TempSetVal = temSet;
				}

				stMenu.u8DatSave = 1;
				SetOutpTmpToRef(temSet);
				DispShowFrc2(gParcode.Item.TempSetVal,1);
			}
			else if(stMenu.LockFlag > 0)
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
					DispMenuNum1(stMenu.LockNum);
			}
			else
			{
				if(stMenu.LockNum==0)
				{
					long temSet,temMax;
					
					stMenu.TempFlag = 1;
					stMenu.TempTmr = 60;
					stMenu.LockTmr = 60;
					
					temSet = gParcode.Item.TempSetVal;
				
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

					if(gParcode.Item.TemperatxUnit==2)
					{
						temMax = gParcode.Item.TmpUpLimit*18+320;

						if(temSet>temMax)
							temSet=temMax;

						gParcode.Item.TempSetVal = temSet;

						temSet = (temSet-320)*5/9;
					}
					else
					{
						temMax=gParcode.Item.TmpUpLimit*10;

						if(temSet>temMax)
							temSet=temMax;

						gParcode.Item.TempSetVal = temSet;
					}

					stMenu.u8DatSave = 1;
					
					SetOutpTmpToRef(temSet);
					if(stMenu.TempHTmr<20)
						DispShowFrc2(gParcode.Item.TempSetVal,1);
				}
				else
				{
					stMenu.LockFlag = 1;
					stMenu.LockNum =123;
					stMenu.LockTmr = 60;
					DispMenuNum1(stMenu.LockNum);
				}
			}
			break;
		case KEY_DOWN:
			if(dtMain.uError>0) break;
			//run for InnerTemp...
			if(GetInnerTempFlag()>0)
				break;
			
			if(gParcode.Item.TmpSetLock==2)
			{
				long temSet,temMin;
					
				stMenu.TempFlag = 1;
				stMenu.TempTmr = 60;

				if(GetMsgKeyCnt()>LongKey_50)
				{
					if(gParcode.Item.TempSetVal>-1500)
						gParcode.Item.TempSetVal-=500;
				}
				else if(GetMsgKeyCnt()>LongKey_05){
					if(gParcode.Item.TempSetVal>-1950)
						gParcode.Item.TempSetVal-=50;
				}
				else
				{
					if(gParcode.Item.TempSetVal>-1000)
						gParcode.Item.TempSetVal-=5;
					else
						gParcode.Item.TempSetVal-=10;
				}

				temSet = gParcode.Item.TempSetVal;
				
				if(gParcode.Item.TemperatxUnit==2)
				{
					temMin = gParcode.Item.TmpDnLimit*18+320;

					if(temSet<temMin)
						temSet=temMin;

					gParcode.Item.TempSetVal = temSet;

					temSet = (temSet-320)*5/9;
				}
				else
				{
					temMin=gParcode.Item.TmpDnLimit*10;

					if(temSet<temMin)
						temSet=temMin;

					gParcode.Item.TempSetVal = temSet;
				}

				stMenu.u8DatSave = 1;
				SetOutpTmpToRef(temSet);
				DispShowFrc2(gParcode.Item.TempSetVal,1);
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
					DispMenuNum1(stMenu.LockNum);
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
						if(gParcode.Item.TempSetVal>-1500)
							gParcode.Item.TempSetVal-=500;
					}
					else if(GetMsgKeyCnt()>LongKey_05)
					{
						if(gParcode.Item.TempSetVal>-1950)
							gParcode.Item.TempSetVal-=50;
					}
					else
					{
						if(gParcode.Item.TempSetVal>-1000)
							gParcode.Item.TempSetVal-=5;
						else
							gParcode.Item.TempSetVal-=10;
					}
				
					temSet = gParcode.Item.TempSetVal;
				
					if(gParcode.Item.TemperatxUnit==2)
					{
						temMin = gParcode.Item.TmpDnLimit*18+320;

						if(temSet<temMin)
							temSet=temMin;

						gParcode.Item.TempSetVal = temSet;

						temSet = (temSet-320)*5/9;
					}
					else
					{
						temMin=gParcode.Item.TmpDnLimit*10;

						if(temSet<temMin)
							temSet=temMin;

						gParcode.Item.TempSetVal = temSet;
					}

					stMenu.u8DatSave = 1;
					SetOutpTmpToRef(temSet);
					if(stMenu.TempHTmr<20)
						DispShowFrc2(gParcode.Item.TempSetVal,1);
				}
				else
				{
					stMenu.LockFlag = 1;
					stMenu.LockNum =123;
					stMenu.LockTmr = 60;
					DispMenuNum1(stMenu.LockNum);
				}
			}
			break;
		case KEY_ENTER:
			//added at 2025.09.18 xts
			if(GetMsgKeyCnt()!=4) break;
			
			if(stMenu.LockFlag>0&&stMenu.LockNum==0)
			{
				stMenu.LockFlag = 0;

				stMenu.TempFlag = 1;
				stMenu.TempTmr = 60;
				
				DispMenuNum1(stMenu.LockNum);
				
				//SetOutpTmpToRef(gParcode.Item.TempSetVal);
				DispShowFrc2(gParcode.Item.TempSetVal,1);
			}
			else
			{	//Manual Control
				if(gParcode.Item.XRunSwitch==1&&gParcode.Item.CtrlMethod==2)
				{
					if(GetOutputFlag()>0)
						SetOutputSwitch(0);
					else
						SetOutputSwitch(1);
				}
			}
			break;
		default:
			break;
	}
}

void Menu_WKMainShow(void)
{
	switch(GetMsgKeyData())
	{
		case KEY_MODE:
			if(GetMsgKeyCnt()==4)
			{
				stMenu.SVSelFlag=1;
				stMenu.MenuSelFlag=0;
				stMenu.MenuNum=0;
				//stMenu.u8Timeout = 20;
				stMenu.u8MenuID=MENU_CHANSEL;
			}
			break;
		case KEY_UP:
		{
			if(stMenu.SVValFlag)
			{
				stMenu.TempFlag = 1;
	 			stMenu.TempTmr = 60;	
	 			long temSet,temMax;
 			
	 			temSet = gParcode.Item.TempSetVal;
	 			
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
				
			
				temMax=gParcode.Item.TmpUpLimit*10;
				
				if(temSet>temMax)
					temSet=temMax;
				
				gParcode.Item.TempSetVal = temSet;
				
				stMenu.u8DatSave = 1;
			
				SetOutpTmpToRef(temSet);
				DispWKxxFrc2(gParcode.Item.TempSetVal,1,stMenu.MenuNum);
				}
			break;
		}
		case KEY_DOWN:
		{
			if(stMenu.SVValFlag)
			{	
				stMenu.TempFlag = 1;
				stMenu.TempTmr = 60;

				long temSet,temMin;
				
				if(GetMsgKeyCnt()>LongKey_50)
				{
					if(gParcode.Item.TempSetVal>-1500)
						gParcode.Item.TempSetVal-=500;
				}
				else if(GetMsgKeyCnt()>LongKey_05)
				{
					if(gParcode.Item.TempSetVal>-1950)
						gParcode.Item.TempSetVal-=50;
				}
				else
				{
					if(gParcode.Item.TempSetVal>-1000)
						gParcode.Item.TempSetVal-=5;
					else
						gParcode.Item.TempSetVal-=10;
				}
				
				temSet = gParcode.Item.TempSetVal;
				
				if(gParcode.Item.TemperatxUnit==2)
				{
					temMin = gParcode.Item.TmpDnLimit*18+320;
				
					if(temSet<temMin)
						temSet=temMin;
				
					gParcode.Item.TempSetVal = temSet;
				
					temSet = (temSet-320)*5/9;
				}
				else
				{
					temMin=gParcode.Item.TmpDnLimit*10;
				
					if(temSet<temMin)
						temSet=temMin;
				
					gParcode.Item.TempSetVal = temSet;
				}
				
				stMenu.u8DatSave = 1;
				SetOutpTmpToRef(temSet);
				DispWKxxFrc2(gParcode.Item.TempSetVal,1,stMenu.MenuNum);
				}
			}
			break;
			
		case KEY_ENTER:
			if(stMenu.SVValFlag)
			{
				stMenu.SVValFlag=0;
				stMenu.TempFlag = 0;
			}
			break;

		default:
			break;
	}
}

void Menu_ChannelSel(void)
{
	switch(GetMsgKeyData())
	{
		case KEY_MODE:
			//press MODE to return the MAINSHOW Menu
			if(GetMsgKeyCnt()==4)
			{
				stMenu.MenuSelFlag=0; 	
				stMenu.SVSelFlag=0;
				stMenu.MenuClr=1;	
				stMenu.u8MenuID=MENU_MAINSHOW;
			}
			//to judge press MODE for long or short 
			if(GetMsgKeyCnt()>LongKey_50)
			{
				stMenu.MenuSelFlag=1;
				stMenu.SVSelFlag=0;
				stMenu.MenuNum=0;
			}		
			break;

		case KEY_UP:
			if(GetMsgKeyCnt()==4)
			{
				stMenu.SVtemp=1;
				//2025.10.25-tjh
				if(TempCtrlType==TempCtrlWK02)
				{
					if(gParcode1.Item.ControlMode==1)
					{
						stMenu.MenuNumMax=2;
					}
					else 
					{
						stMenu.MenuNumMax=1;
					}
				}
				else//TempCtrlType==TempCtrlWK04
				{
					switch(gParcode1.Item.ControlMode)
					{
						case 1:stMenu.MenuNumMax=4;break;
						case 2:stMenu.MenuNumMax=3;break;
						case 3:stMenu.MenuNumMax=2;break;
						case 4:stMenu.MenuNumMax=4;break;
						case 5:stMenu.MenuNumMax=3;break;
						case 6:stMenu.MenuNumMax=4;break;
						default:break;
					}
				}			
				if(TempCtrlType==TempCtrlWK02)
				{
					if(stMenu.MenuNum>0 && stMenu.MenuNum<=stMenu.MenuNumMax)
					{
						stMenu.MenuNum--;
					}
					else
					{
						stMenu.MenuNum=stMenu.MenuNumMax-1;
					}
				}
				else	//TempCtrlType==TempCtrlWK04
				{
					if(stMenu.MenuNum>0 && stMenu.MenuNum<=stMenu.MenuNumMax)
					{
						stMenu.MenuNum--;
					}
					else
					{
						stMenu.MenuNum=stMenu.MenuNumMax-1;
					}
				}

				if(gParcode1.Item.ControlMode>=4)
				{
					if(stMenu.MenuNum==1)
					{
						stMenu.MenuNum--;
					}		
					if(gParcode1.Item.ControlMode==6)
					{
						if(stMenu.MenuNum==3)
						{
							stMenu.MenuNum--;
						}
							
					}
				}
				break;
			}
		case KEY_DOWN:
			if(GetMsgKeyCnt()==4)
			{
				stMenu.SVtemp=1;
				//2025.10.25-tjh	
				if(TempCtrlType==TempCtrlWK02)
				{
					if(gParcode1.Item.ControlMode==1)
					{
						stMenu.MenuNumMax=2;
					}
					else
					{
						stMenu.MenuNumMax=1;
					}
				}
				else	//TempCtrlType==TempCtrlWK04
				{ 
					switch(gParcode1.Item.ControlMode)
					{
						case 1:stMenu.MenuNumMax=4;break;
						case 2:stMenu.MenuNumMax=3;break;
						case 3:stMenu.MenuNumMax=2;break;
						case 4:stMenu.MenuNumMax=4;break;
						case 5:stMenu.MenuNumMax=3;break;
						case 6:stMenu.MenuNumMax=4;break;
						default:break;
					}
				}
				
				stMenu.MenuNum++;
				if(gParcode1.Item.ControlMode>=4)
				{
					if(stMenu.MenuNum==1)
					{
						stMenu.MenuNum++;
					}
					
					if(gParcode1.Item.ControlMode==6)
					{
						if(stMenu.MenuNum==3)	
						{
							stMenu.MenuNum++;
						}
					}
				}
				if(stMenu.MenuNum==stMenu.MenuNumMax)
				{
					stMenu.MenuNum=0;
				}
			}
			break;

		case KEY_ENTER:
			if(stMenu.MenuSelFlag)
			{
				stMenu.u8MenuID=MENU_MAINPSWD;
				stMenu.MenuSelFlag=0;
				stMenu.u16Pswd=100;
				stMenu.u8Timeout = 20;
				DispWKxxMenuPswd(100,stMenu.MenuNum);		
				break;
			}
			else		//stMenu.SV SEL
			{
				stMenu.SVSelFlag=0;
				stMenu.MenuSelFlag=0;
				stMenu.SVValFlag=1;
				stMenu.TempFlag = 1;
				stMenu.u8MenuID=MENU_MAINSHOW;
			}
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
				stMenu.MenuSelFlag=0;
				//tjh
				if(TempCtrlType<TempCtrlWK02)
				{
					stMenu.u8MenuID=MENU_MAINSHOW;
				}
				else
				{
					stMenu.MenuSelFlag=1;
					stMenu.u8MenuID=MENU_CHANSEL;
				}
			}
			break;
		case KEY_ENTER:
			//check if real password?
			if(stMenu.u16Pswd==123)
			{
				stMenu.u8MenuID=MENU_MAINFUNC;

				if(TempCtrlType<TempCtrlWK02)
				{
					stMenu.u8FuncID = 1;
					DispMenuFunc(stMenu.u8FuncID);
				}
				else	//TempCtrlType==TempCtrlWK02/WK04
				{
					//to judge which menu shows F-01/F-02 at start
					if(stMenu.MenuNum==0)
					{
						stMenu.u8FuncID = 0;
					}
					else
					{
						stMenu.u8FuncID = 1;
					}

					DispWKxxMenuFunc(stMenu.u8FuncID,stMenu.MenuNum);
				}					
			}
			else if(stMenu.u16Pswd==789)
			{
				stMenu.u8MenuID=MENU_MAINFUNC;
				stMenu.u8FuncID = emqPID01Kp;

				if(TempCtrlType<TempCtrlWK02)
				{
					DispMenuFunc(stMenu.u8FuncID);
				}
				else
				{
					DispWKxxMenuFunc(stMenu.u8FuncID,stMenu.MenuNum);
				}	
			}
			break;
			
		case KEY_UP:
			if(GetMsgKeyCnt()>LongKey_05)
			{
				if(stMenu.u16Pswd<989)
					stMenu.u16Pswd+=10;
				else
					stMenu.u16Pswd=999;
			}
			else
			{
				if(stMenu.u16Pswd<999)
					stMenu.u16Pswd++;
				else
					stMenu.u16Pswd=999;
			}

			if(TempCtrlType<TempCtrlWK02)
			{
				DispMenuPswd(stMenu.u16Pswd);
			}
			else
			{
				DispWKxxMenuPswd(stMenu.u16Pswd,stMenu.MenuNum);
			}
			break;
			
		case KEY_DOWN:
			if(GetMsgKeyCnt()>LongKey_05)
			{
				if(stMenu.u16Pswd>10)
					stMenu.u16Pswd-=10;
				else
					stMenu.u16Pswd=0;
			}
			else
			{
				if(stMenu.u16Pswd>0)
					stMenu.u16Pswd--;
			}

			if(TempCtrlType<TempCtrlWK02)
			{
				DispMenuPswd(stMenu.u16Pswd);
			}
			else
			{
				DispWKxxMenuPswd(stMenu.u16Pswd,stMenu.MenuNum);
			}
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

			//tjh
			if(TempCtrlType<TempCtrlWK02)
			{
				stMenu.u8MenuID=MENU_MAINSHOW;
			}
			else
			{
				stMenu.MenuSelFlag=1;
				stMenu.u8MenuID=MENU_CHANSEL;		
			}
			break;
			
		case KEY_ENTER:
			if(GetMsgKeyCnt()!=4) break;
			
			stMenu.u8MenuID=MENU_SUBFUNC;
		
			stMenu.u16Para = gParcode.u16Buff[stMenu.u8FuncID];

			stMenu.u8DatDot = GetDotBitno(stMenu.u8FuncID);
			stMenu.u16DatMax = GetMaxPara(stMenu.u8FuncID);
			stMenu.u16DatMin = GetMinPara(stMenu.u8FuncID);

			if(stMenu.u8FuncID==emInnerTemp)
			{
				stMenu.u16DatMin=gParcode.u16Buff[emTmpDnLimit];
				stMenu.u16DatMax=gParcode.u16Buff[emTmpUpLimit];
			}
			else if(stMenu.u8FuncID==emTmpUpLimit)
			{
				if(stMenu.u16DatMin<gParcode.u16Buff[emTmpDnLimit])
					stMenu.u16DatMin=gParcode.u16Buff[emTmpDnLimit];
			}
			else if(stMenu.u8FuncID==emTmpDnLimit)
			{
				if(stMenu.u16DatMax>gParcode.u16Buff[emTmpUpLimit])
					stMenu.u16DatMax=gParcode.u16Buff[emTmpUpLimit];
			}
			else if(stMenu.u8FuncID==emUpLmtWarn)
			{
				if(stMenu.u16DatMin<gParcode.u16Buff[emDnLmtWarn])
					stMenu.u16DatMin=gParcode.u16Buff[emDnLmtWarn];
			}
			else if(stMenu.u8FuncID==emDnLmtWarn)
			{
				if(stMenu.u16DatMax>gParcode.u16Buff[emUpLmtWarn])
					stMenu.u16DatMax=gParcode.u16Buff[emUpLmtWarn];
			}
			else if(stMenu.u8FuncID==emUpErrWarn)
			{
				if(stMenu.u16DatMin<gParcode.u16Buff[emDnErrWarn])
					stMenu.u16DatMin=gParcode.u16Buff[emDnErrWarn];
			}
			else if(stMenu.u8FuncID==emDnErrWarn)
			{
				if(stMenu.u16DatMax>gParcode.u16Buff[emUpErrWarn])
					stMenu.u16DatMax=gParcode.u16Buff[emUpErrWarn];
			}
			else if(stMenu.u8FuncID==emHeatAnlgMax)
			{
				if(stMenu.u16DatMin<gParcode.u16Buff[emHeatAnlgMin])
					stMenu.u16DatMin=gParcode.u16Buff[emHeatAnlgMin];
			}
			else if(stMenu.u8FuncID==emHeatAnlgMin)
			{
				if(stMenu.u16DatMax>gParcode.u16Buff[emHeatAnlgMax])
					stMenu.u16DatMax=gParcode.u16Buff[emHeatAnlgMax];
			}
			else if(stMenu.u8FuncID==emCoolAnlgMax)
			{
				if(stMenu.u16DatMin<gParcode.u16Buff[emCoolAnlgMin])
					stMenu.u16DatMin=gParcode.u16Buff[emCoolAnlgMin];
			}
			else if(stMenu.u8FuncID==emCoolAnlgMin)
			{
				if(stMenu.u16DatMax>gParcode.u16Buff[emCoolAnlgMax])
					stMenu.u16DatMax=gParcode.u16Buff[emCoolAnlgMax];
			}

			//tjh
			if(TempCtrlType<TempCtrlWK02)
			{
				if(stMenu.u8FuncID==emWarnSwitch)
				{
					DispMenuNum2(WarnOutSwTab[stMenu.u16Para]);
				}
				else
				{
					DispShowFrc2(stMenu.u16Para,stMenu.u8DatDot);
				}
			}
			else
			{
				if(stMenu.u8FuncID==emWarnSwitch)
				{
					DispWKxxMenuNum2(WarnOutSwTab[stMenu.u16Para],stMenu.MenuNum);
				}
				else
				{
					DispWKxxFrc2(stMenu.u16Para,stMenu.u8DatDot,stMenu.MenuNum);
				}
			}		
			break;	
			
		case KEY_UP:
			if(stMenu.u16Pswd==123)
			{
				//to select which FuncID cannot choose according to the series
				if(stMenu.u8FuncID<emuMnVertion)
				{
					stMenu.u8FuncID++;
				}
				
				//tjh
				if(TempCtrlType<TempCtrlWK02)
				{
					if(stMenu.u8FuncID==emInnerTemp2)
					{
						stMenu.u8FuncID++;
					}
				}
				else	//TempCtrlType==TempCtrlWK02/WK04
				{
					if(stMenu.u8FuncID==emXRunSwitch)
					{
						stMenu.u8FuncID+=2;
					}
					if(stMenu.u8FuncID==emCascadeSwon)
					{
						stMenu.u8FuncID++;
					}
					if(stMenu.u8FuncID==emTemperatxUnit)
					{
						stMenu.u8FuncID++;
					}

					if(TempCtrlType==TempCtrlWK04)
					{
						if(stMenu.u8FuncID==emInnerTemp)
						{
							stMenu.u8FuncID+=2;
						}
					}
				}
			}
			else if(stMenu.u16Pswd==789)
			{
				if(stMenu.u8FuncID<emqPID12Kd)
					stMenu.u8FuncID++;
			}
			if(TempCtrlType<TempCtrlWK02)
			{
				DispMenuFunc(stMenu.u8FuncID);
			}
			else
			{
				DispWKxxMenuFunc(stMenu.u8FuncID,stMenu.MenuNum);
			}
			break;
			
		case KEY_DOWN:
			if(stMenu.u16Pswd==123)
			{
				if(stMenu.u8FuncID>0)
				{
					stMenu.u8FuncID--;
				}

				if(TempCtrlType<TempCtrlWK02)
				{
					if(stMenu.u8FuncID==emControlMode)
					{
						stMenu.u8FuncID++;
					}
					if(stMenu.u8FuncID==emInnerTemp2)
					{
						stMenu.u8FuncID--;
					}
				}
				else	//TempCtrlType==TempCtrlWK02/WK04
				{
					if(stMenu.MenuNum)
					{
						if(stMenu.u8FuncID==emControlMode)
						{
							stMenu.u8FuncID++;
						}
					}
					if(stMenu.u8FuncID==emTmpSetLock)
					{
						stMenu.u8FuncID-=2;
					}
					if(stMenu.u8FuncID==emCascadeSwon)
					{
						stMenu.u8FuncID--;
					}
					if(stMenu.u8FuncID==emTemperatxUnit)
					{
						stMenu.u8FuncID--;
					}

					if(TempCtrlType==TempCtrlWK04)
					{
						if(stMenu.u8FuncID==emInnerTemp2)
						{
							stMenu.u8FuncID-=2;
						}
					}
				}
			}
			
			else if(stMenu.u16Pswd==789)
			{
				if(stMenu.u8FuncID>emqPID01Kp)
				{
					stMenu.u8FuncID--;
				}
			}

			if(TempCtrlType<TempCtrlWK02)
			{
				DispMenuFunc(stMenu.u8FuncID);
			}
			else
			{
				DispWKxxMenuFunc(stMenu.u8FuncID,stMenu.MenuNum);
			}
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
	
	switch(GetMsgKeyData())
	{
		case KEY_MODE:
			if(GetMsgKeyCnt()!=4) break;
			stMenu.u8MenuID=MENU_MAINFUNC;

			if(TempCtrlType<TempCtrlWK02)
			{
				DispMenuFunc(stMenu.u8FuncID);
			}
			else
			{
				DispWKxxMenuFunc(stMenu.u8FuncID,stMenu.MenuNum);
			}	
			break;
			
		case KEY_ENTER:
			if(GetMsgKeyCnt()!=4) break;		
			stMenu.u8Wait1S = 10;
		  	stMenu.uSetError = 0;
		
			SetParameterCode(stMenu.u8FuncID);

			//tjh
			if(TempCtrlType<TempCtrlWK02)
			{
				if(stMenu.uSetError)
				{
					DispMenuEnd(0);
				}
				else
				{
					DispMenuEnd(1);
				}
			}
			else
			{
				if(stMenu.uSetError)
				{
					DispWKxxMenuEnd(0,stMenu.MenuNum);
				}
				else
				{
					DispWKxxMenuEnd(1,stMenu.MenuNum);
				}
			}
				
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
			
			//tjh
			//to make sure it can save to ROM whether WF or WK
			SaveParaToRom();			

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

			if(TempCtrlType<TempCtrlWK02)
			{
				if(stMenu.u8FuncID==emWarnSwitch)
				{
					DispMenuNum2(WarnOutSwTab[stMenu.u16Para]);
				}
				else
				{
					DispShowFrc2(stMenu.u16Para,stMenu.u8DatDot);
				}
			}
			else
			{
				if(stMenu.u8FuncID==emCtrlMethod)
				{
					if(stMenu.u16Para==2)
					{
						stMenu.u16Para=3;
					}
				}

				if(stMenu.u8FuncID==emWarnSwitch)
				{
					DispWKxxMenuNum2(WarnOutSwTab[stMenu.u16Para],stMenu.MenuNum);
				}
				else
				{
					DispWKxxFrc2(stMenu.u16Para,stMenu.u8DatDot,stMenu.MenuNum);
				}
			}			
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
			else if(GetMsgKeyCnt()>LongKey_05)
			{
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

			if(TempCtrlType<TempCtrlWK02)
			{
				if(stMenu.u8FuncID==emWarnSwitch)
				{
					DispMenuNum2(WarnOutSwTab[stMenu.u16Para]);
				}
				else
				{
					DispShowFrc2(stMenu.u16Para,stMenu.u8DatDot);
				}
			}
			else
			{
				if(stMenu.u8FuncID==emCtrlMethod)
				{
					if(stMenu.u16Para==2)
					{
						stMenu.u16Para=1;
					}
				}

				if(stMenu.u8FuncID==emWarnSwitch)
				{
					DispWKxxMenuNum2(WarnOutSwTab[stMenu.u16Para],stMenu.MenuNum);
				}
				else
				{
					DispWKxxFrc2(stMenu.u16Para,stMenu.u8DatDot,stMenu.MenuNum);
				}
			}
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
			stMenu.u8MenuID=MENU_MAINFUNC;
			
			if(TempCtrlType<TempCtrlWK02) 
				DispMenuFunc(stMenu.u8FuncID);
			else		
				DispWKxxMenuFunc(stMenu.u8FuncID,stMenu.MenuNum);
		}
	}

	if((stMenu.u8MenuID==1 || stMenu.u8MenuID==5)
		&&dtMain.uError==0)		
	{
		//This is For WF Series
		if(stMenu.LockFlag>0)
		{
			if(stMenu.LockHTmr<20)
			{
				stMenu.LockHTmr++;
				if(stMenu.LockHTmr==20)
					stMenu.LockLTmr=0;

				DispMenuNum1(stMenu.LockNum);
			}
			else if(stMenu.LockLTmr<5)
			{
				stMenu.LockLTmr++;
				if(stMenu.LockLTmr==5)
					stMenu.LockHTmr=0;
				DispMenuOff1();
			}
		}

		else if(stMenu.TempFlag>0)
		{
			if(stMenu.TempHTmr<20)
			{
				stMenu.TempHTmr++;
				if(stMenu.TempHTmr==20)
				{
					stMenu.TempLTmr=0;
				}
				if(TempCtrlType<TempCtrlWK02)
				{
					DispShowFrc2(gParcode.Item.TempSetVal,1);
				}
				else
				{
					DispWKxxFrc2(gParcode.Item.TempSetVal,1,stMenu.MenuNum);
				}
			}
			else if(stMenu.TempLTmr<5)
			{
				stMenu.TempLTmr++;
				if(stMenu.TempLTmr==5)
				{
					stMenu.TempHTmr=0;
				}
				if(TempCtrlType<TempCtrlWK02)
				{
					DispMenuOff2();
					//added at 2025.07.30
					SetLockFlag(0);
				}
				else
				{
					DispWKxxMenuOff2(stMenu.MenuNum);	
				}
			}
		}
		//This is For WK Series--choose which menu do we select
		else if(stMenu.MenuSelFlag>0)
		{
			for(uint8_t i=0;i<4;i++)
			{
				if(stMenu.MenuNum-i)
				{
					DispWKxxMenuOff1(i);
					DispWKxxMenuOff2(i);				
				}
			}	
			
			if(stMenu.MenuSelHTmr<20)
			{
				stMenu.MenuSelHTmr++;
				if(stMenu.MenuSelHTmr==20)
				{
					stMenu.MenuSelLTmr=0;
				}
				
				switch(stMenu.MenuNum)
				{
					case 0:DispWKxxFrc1(T1TempValue(),1,stMenu.MenuNum);break;
					case 1:DispWKxxFrc1(T2TempValue(),1,stMenu.MenuNum);break;
					case 2:DispWKxxFrc1(T3TempValue(),1,stMenu.MenuNum);break;
					default:DispWKxxFrc1(T4TempValue(),1,stMenu.MenuNum);break;
				}
				DispWKxxFrc2(gParcode.Item.TempSetVal,1,stMenu.MenuNum);				
			}	
			else if(stMenu.MenuSelLTmr<5)
			{
				stMenu.MenuSelLTmr++;
				if(stMenu.MenuSelLTmr==5)
				{
					stMenu.MenuSelHTmr=0;
				}
				DispWKxxMenuOff1(stMenu.MenuNum);
				DispWKxxMenuOff2(stMenu.MenuNum);
			}			
		}		
		//This is For WK Series--choose which Set Value was selected
		else if(stMenu.SVSelFlag>0&&stMenu.uKeySV==0)
		{	
			if(stMenu.SVtemp)
			{
				stMenu.SVtemp=0;

				DispFrc1WFWK();
			}
								
			if(stMenu.SVSelHTmr<5)
			{
				stMenu.SVSelHTmr++;
				if(stMenu.SVSelHTmr==5)
				{
					stMenu.SVSelLTmr=0;
				}
				DispWKxxFrc2(gParcode.Item.TempSetVal,1,stMenu.MenuNum);	
			}	
			else if(stMenu.SVSelLTmr<5)
			{
				stMenu.SVSelLTmr++;
				if(stMenu.SVSelLTmr==5)
				{
					stMenu.SVSelHTmr=0;
				}
				DispWKxxMenuOff2(stMenu.MenuNum);
			}				
		}
		
		else
		{
			if(gParcode.Item.TemperatxUnit==2)
			{
				long tmpdata;

				tmpdata = (long)tCtrlOutParm.GetTempT1Val*9/5 + 320;
				
				if(gParcode.Item.CtrlMethod==2&&
					 gParcode.Item.XRunSwitch==1&&
						GetOutputFlag()==0)
				{
					//added at 2025.07.30
					if(stMenu.StopHTmr<20)
					{
						stMenu.StopHTmr++;
						if(stMenu.StopHTmr==20)
						{
							stMenu.StopLTmr=0;
						}
						DispShowFrc1(tmpdata,1);
					}
					else if(stMenu.StopLTmr<5)
					{
						stMenu.StopLTmr++;
						if(stMenu.StopLTmr==5)
						{
							stMenu.StopHTmr=0;
						}
						DispMenuOff1();
					}
				}
				else
				{
					DispShowFrc1(tmpdata,1);
				}

				if(GetInnerTempFlag()>0)
				{
					tmpdata = (long)gParcode.Item.InnerTemp*9/5 + 320;

					//added at 2025.07.30
					if(stMenu.TempHTmr<20)
					{
						stMenu.TempHTmr++;
						if(stMenu.TempHTmr==20)
						{
							stMenu.TempLTmr=0;
						}
						DispShowFrc2(tmpdata,1);
						
					}
					else if(stMenu.TempLTmr<5)
					{
						stMenu.TempLTmr++;
						if(stMenu.TempLTmr==5)
						{
							stMenu.TempHTmr=0;
						}
						DispMenuOff2();
					}
				}
				else
				{
					DispShowFrc2(gParcode.Item.TempSetVal,1);
				}
			}
			else
			{
				if(stMenu.MenuClr)
				{
					stMenu.MenuClr=0;
					for(uint8_t i=0;i<4;i++)
					{
						DispWKxxMenuOff1(i);
						DispWKxxMenuOff2(i);				
					}
				}
				if(gParcode.Item.CtrlMethod==2&&
					 gParcode.Item.XRunSwitch==1&&
						GetOutputFlag()==0)
				{
					//added at 2025.07.30
					if(stMenu.StopHTmr<20)
					{
						stMenu.StopHTmr++;
						if(stMenu.StopHTmr==20)
						{
							stMenu.StopLTmr=0;
						}
						
						DispShowFrc1(tCtrlOutParm.GetTempT1Val,1);		
					}
					else if(stMenu.StopLTmr<5)
					{
						stMenu.StopLTmr++;
						if(stMenu.StopLTmr==5)
						{
							stMenu.StopHTmr=0;
						}
						DispMenuOff1();
					}
				}
				else	//MAINSHOW
				{
					if(TempCtrlType<TempCtrlWK02)
					{
						DispShowFrc1(tCtrlOutParm.GetTempT1Val,1);
					}
					else if(TempCtrlType==TempCtrlWK02)
					{
						DispWKxxFrc1(T1TempValue(),1,0);
						if(gParcode1.Item.ControlMode!=2)
						{
							DispWKxxFrc1(T2TempValue(),1,1);
						}
					}
					else
					{
						DispWKxxFrc1(T1TempValue(),1,0);
						DispWKxxFrc1(T2TempValue(),1,1);
						if(gParcode1.Item.ControlMode!=3)
						{
							DispWKxxFrc1(T3TempValue(),1,2);
						}
						if(gParcode1.Item.ControlMode!=2 && gParcode1.Item.ControlMode!=3
							&& gParcode1.Item.ControlMode!=5)
						{
							DispWKxxFrc1(T4TempValue(),1,3);
						}
					}
				}
				
				if(GetInnerTempFlag()>0)
				{
					//added at 2025.07.30
					if(stMenu.TempHTmr<20)
					{
						stMenu.TempHTmr++;
						if(stMenu.TempHTmr==20)
						{
							stMenu.TempLTmr=0;
						}
		
						if(TempCtrlType<TempCtrlWK02)
						{
							DispShowFrc2(gParcode.Item.InnerTemp,1);
						}
						else if(TempCtrlType==TempCtrlWK02)
						{
							if(GetInnerTempFlag()==1)
							{
								DispWKxxFrc2(gParcode1.Item.InnerTemp,1,0);
							}
							if(GetInnerTempFlag()==2)
							{
								DispWKxxFrc2(gParcode2.Item.InnerTemp,1,1);
							}
							if(GetInnerTempFlag()==3)
							{
								DispWKxxFrc2(gParcode1.Item.InnerTemp,1,0);
								DispWKxxFrc2(gParcode2.Item.InnerTemp,1,1);
							}
						}
					}
					else if(stMenu.TempLTmr<5)
					{
						stMenu.TempLTmr++;
						if(stMenu.TempLTmr==5)
						{
							stMenu.TempHTmr=0;
						}

						if(TempCtrlType<TempCtrlWK02)
						{
							DispMenuOff2();
						}
						else if(TempCtrlType==TempCtrlWK02)
						{
							if(GetInnerTempFlag()==1)
							{
								DispWKxxMenuOff2(0);
							}
							if(GetInnerTempFlag()==2)
							{
								DispWKxxMenuOff2(1);
							}
							if(GetInnerTempFlag()==3)
							{
								DispWKxxMenuOff2(0);
								DispWKxxMenuOff2(1);

							}
						}
					}
				}
				else
				{
					DispFrc2WFWK();
				}
			}
		}
	}
	/*判断是否error
		1.Yes:判断是否是菜单选择-->Yes:菜单选择闪烁
				-->判断是否返回主显示-->YES:
		2.
	 */
	else
	{
		if(dtMain.uError>0)
		{
			if(stMenu.MenuSelFlag>0)
			{
				for(uint8_t i=0;i<4;i++)
				{
					if(stMenu.MenuNum-i)
					{
						DispWKxxMenuOff1(i);
						DispWKxxMenuOff2(i);				
					}
				}		
				if(stMenu.MenuSelHTmr<20)
				{
					stMenu.MenuSelHTmr++;
					if(stMenu.MenuSelHTmr==20)
					{
						stMenu.MenuSelLTmr=0;
					}
					
					switch(stMenu.MenuNum)
					{
						case 0:DispWKxxFrc1(T1TempValue(),1,stMenu.MenuNum);break;
						case 1:DispWKxxFrc1(T2TempValue(),1,stMenu.MenuNum);break;
						case 2:DispWKxxFrc1(T3TempValue(),1,stMenu.MenuNum);break;
						default:DispWKxxFrc1(T4TempValue(),1,stMenu.MenuNum);break;
					}
					DispWKxxFrc2(gParcode.Item.TempSetVal,1,stMenu.MenuNum);				
				}	
				else if(stMenu.MenuSelLTmr<5)
				{
					stMenu.MenuSelLTmr++;
					if(stMenu.MenuSelLTmr==5)
					{
						stMenu.MenuSelHTmr=0;
					}
					DispWKxxMenuOff1(stMenu.MenuNum);
					DispWKxxMenuOff2(stMenu.MenuNum);
				}			
			}	
			if(stMenu.u8MenuID==MENU_MAINSHOW)
			{		
				if(TempCtrlType==TempCtrlWK02)
				{
					//PV
					if((stMenu.ErrorNum&1)==0)
					{
						DispWKxxFrc1(T1TempValue(),1,0);
					}
					
					if(gParcode1.Item.ControlMode!=2)
					{
						if((stMenu.ErrorNum>>1&1)==0)
						{
							DispWKxxFrc1(T2TempValue(),1,1);
						}
					}
					//SV
					if((stMenu.ErrorNum&1)==0)
					{
						DispWKxxFrc2(gParcode1.Item.TempSetVal,1,0);
					}
					if(gParcode1.Item.ControlMode==1)
					{
						if((stMenu.ErrorNum>>1&1)==0)
						{
							DispWKxxFrc2(gParcode2.Item.TempSetVal,1,1);
						}
					}
				}

				if(TempCtrlType==TempCtrlWK04)
				{
					//PV
					if((stMenu.ErrorNum&1)==0)
					{
						DispWKxxFrc1(T1TempValue(),1,0);
					}
					if((stMenu.ErrorNum>>1&1)==0)
					{
						DispWKxxFrc1(T2TempValue(),1,1);
					}
					
					if(gParcode1.Item.ControlMode!=3)
					{
						if((stMenu.ErrorNum>>2&1)==0)
						{
							DispWKxxFrc1(T3TempValue(),1,2);
						}
					}
					if(gParcode1.Item.ControlMode!=2 && gParcode1.Item.ControlMode!=3 
						&& gParcode1.Item.ControlMode!=5)
					{
						if((stMenu.ErrorNum>>3&1)==0)
						{
							DispWKxxFrc1(T4TempValue(),1,3);
						}
					}

					//SV
					if((stMenu.ErrorNum&1)==0)
					{
						DispWKxxFrc2(gParcode1.Item.TempSetVal,1,0);
					}
					if(gParcode1.Item.ControlMode<4)
					{
						if((stMenu.ErrorNum>>1&1)==0)
						{
							DispWKxxFrc2(gParcode2.Item.TempSetVal,1,1);

						}
					}
					if(gParcode1.Item.ControlMode!=3)
					{
						if((stMenu.ErrorNum>>2&1)==0)
						{
							DispWKxxFrc2(gParcode3.Item.TempSetVal,1,2);
						}
					}
					if(gParcode1.Item.ControlMode==1 || gParcode1.Item.ControlMode==4)
					{
						if((stMenu.ErrorNum>>3&1)==0)
						{
							DispWKxxFrc2(gParcode4.Item.TempSetVal,1,3);
						}
					}
				}
			}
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
			
			stMenu.u8MenuID=1;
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
			
			if(gParcode.Item.TemperatxUnit==2)
			{
				long tmpdata;
			
				tmpdata = (long)tCtrlOutParm.GetTempT1Val*9/5 + 320;

				DispShowFrc1(tmpdata,1);
			}
			else
			{
				DispShowFrc1(tCtrlOutParm.GetTempT1Val,1);
			}
		}
	}

	if(stMenu.TempTmr>0)
	{
		stMenu.TempTmr--;

		if(stMenu.TempTmr==0)
		{
			stMenu.TempFlag = 0;

			if(TempCtrlType<TempCtrlWK02)
			{
				DispShowFrc2(gParcode.Item.TempSetVal,1);
				//added at 2025.09.18 xts
				if(gParcode.Item.TmpSetLock==1)
					SetLockFlag(1);
				else
					SetLockFlag(0);	
			}
			else
			{
				DispWKxxFrc2(gParcode.Item.TempSetVal,1,stMenu.MenuNum);
				stMenu.SVValFlag=0;
				stMenu.u8MenuID=MENU_MAINSHOW;
			}
		}
	}
}

void DispFrc1WFWK(void)
{
#if TempCtrlType<TempCtrlWK02 
	DispShowFrc2(gParcode.Item.TempSetVal,1);
#elif TempCtrlType==TempCtrlWK02
	DispWKxxFrc2(gParcode1.Item.TempSetVal,1,0);
	if(gParcode1.Item.ControlMode==1)
		DispWKxxFrc2(gParcode2.Item.TempSetVal,1,1);
#else //TempCtrlType==TempCtrlWK04
	DispWKxxFrc2(gParcode1.Item.TempSetVal,1,0);
	if(gParcode1.Item.ControlMode<4)
		DispWKxxFrc2(gParcode2.Item.TempSetVal,1,1);
	if(gParcode1.Item.ControlMode!=3)
		DispWKxxFrc2(gParcode3.Item.TempSetVal,1,2);
	if(gParcode1.Item.ControlMode==1 || gParcode1.Item.ControlMode==4)
		DispWKxxFrc2(gParcode4.Item.TempSetVal,1,3);
#endif	
}

void DispFrc2WFWK(void)
{
#if TempCtrlType<TempCtrlWK02 
	DispShowFrc2(gParcode.Item.TempSetVal,1);
#elif TempCtrlType==TempCtrlWK02
	DispWKxxFrc2(gParcode1.Item.TempSetVal,1,0);
	if(gParcode1.Item.ControlMode==1)
		DispWKxxFrc2(gParcode2.Item.TempSetVal,1,1);
#else //TempCtrlType==TempCtrlWK04 
	DispWKxxFrc2(gParcode1.Item.TempSetVal,1,0);
	if(gParcode1.Item.ControlMode<4)
		DispWKxxFrc2(gParcode2.Item.TempSetVal,1,1);
	if(gParcode1.Item.ControlMode!=3)
		DispWKxxFrc2(gParcode3.Item.TempSetVal,1,2);
	if(gParcode1.Item.ControlMode==1 || gParcode1.Item.ControlMode==4)
		DispWKxxFrc2(gParcode4.Item.TempSetVal,1,3);
#endif

}
/************************************************************
*function		: MappMenu_Init
*description	: initial data about menu parameters.
*On Entry	: none
*On Exit		: none
************************************************************/
void MappMenu_Init(void)
{
	stMenu.u8MenuID = 1;
	stMenu.u8FuncID = 0;
	stMenu.u8Timeout = 0;
	stMenu.u8Wait1S = 0;
	stMenu.u8DatSave = 0;
	stMenu.LockFlag = 0;
	stMenu.LockNum = 123;
}

