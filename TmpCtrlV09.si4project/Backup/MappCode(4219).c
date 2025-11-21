/******************************************************************************
* @file  MappCode.c
* @author Of JSCC
* @version  V1.0.0
* @date  05/06/2025
* @brief  This file provides all the Code firmware functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 
#include "MappCode.h"
#include "MappMenu.h"


ParCode gParcode1,gParcode2,gParcode3,gParcode4;


Encryption gEncryption;
/************************************************************
*function		: ParaCodeTAB
*description	: parameter code table.
*On Entry	: default value & min/max value.
*On Exit		: none
************************************************************/
int16_t ParaCodeTAB[][4]={
//default//Min//Max  //Flag
	{1, 		1,		6,		0x00},//F-01
	{2,			1, 		3,		0x00},//F-02
#if(TempCtrlType==TempCtrlWF96||TempCtrlType==TempCtrlWF96R||\
		TempCtrlType==TempCtrlWF49||TempCtrlType==TempCtrlWF49R)
	{1, 		1,		2,		0x00},//F-03
#else
	{1, 		1,		1,		0x00},//F-03
#endif
	{1, 		1,		2,		0x00},//F-04
	{1, 		1,		11,		0x00},//F-05
	{1300, -200,	1800,	0x00},//F-06
	{-200, -200,	1800,	0x00},//F-07
	{250, 	-200,	1800,	0x01},//F-08
	{250, 	-200,	1800,	0x01},//F-09
	{1999,	-199, 1999,	0x00},//F-10
	{-199, 	-199,	1999,	0x00},//F-11
	{999, 	-999,	999,	0x00},//F-12
	{-999, 	-999,	999,	0x00},//F-13
	{1, 		1,		2,		0x00},//F-14
	{8,			0, 		15,		0x00},//F-15
	{1, 		1,		3,		0x00},//F-16
	{3, 		2,		50,		0x00},//F-17
//----------------------------------------
#if(TempCtrlType==TempCtrlWF48)
	{1, 		1,		2,		0x00},//F-20
#elif (TempCtrlType==TempCtrlWF48C)
	{3, 		3,		3,		0x00},//F-20
#else
	{1, 		1,		3,		0x00},//F-20
#endif
	{2,			2, 		120,	0x00},//F-21
	{100, 	1,		500,	0x00},//F-22
	{100, 	1,		500,	0x00},//F-23
	{10, 		2,		10,		0x00},//F-24
	{0, 		0,		7,		0x00},//F-25
	{0, 		0,		10,		0x00},//F-26
//----------------------------------------
#if(TempCtrlType==TempCtrlWF48)
	{1, 		1,		2,		0x00},//F-30
#elif (TempCtrlType==TempCtrlWF48C)
	{3, 		3,		3,		0x00},//F-30
#else
	{3, 		1,		3,		0x00},//F-30
#endif
	{2, 		2,		120,	0x00},//F-31
	{100, 	1,		500,	0x00},//F-32
	{100, 	1,		500,	0x00},//F-33
	{10,		2,		10, 	0x00},//F-34
	{0, 		0,		7,		0x00},//F-35
	{0, 		0,		10, 	0x00},//F-36
//----------------------------------------
#if(TempCtrlType==TempCtrlWF96||TempCtrlType==TempCtrlWF96R||\
		TempCtrlType==TempCtrlWF49||TempCtrlType==TempCtrlWF49R)
	{1,			1, 		2,		0x00},//F-40
#else
	{1,			1, 		1,		0x00},//F-40
#endif
	{1000,	-199, 1999,	0x00},//F-41
//----------------------------------------
	{0, 		-500,	500,	0x01},//F-50
	{1, 		1,		2,		0x00},//F-51
//----------------------------------------
	{1,			1, 		247,	0x00},//F-60
	{1, 		1,		6,		0x00},//F-61
	{1, 		1,		6,		0x00},//F-62
	{1, 		1,		2,		0x00},//F-63
	{50, 		0,		100,	0x01},//F-64
//----------------------------------------
	{1,			1, 		2,		0x00},//F-70
	{SofeWareVer, 1,100,0x12},//F-71
	{MenuVersion, 1,100,0x12},//F-72
//----------------------------------------
	{1000,	1, 		9999,	0x00},//F-80
	{10, 		1,		9999,	0x00},//F-81
	{999, 	1,		9999,	0x00},//F-82
	{1000,	1, 		9999,	0x00},//F-83
	{10, 		1,		9999,	0x00},//F-84
	{999, 	1,		9999,	0x00},//F-85
	{1000,	1, 		9999,	0x00},//F-86
	{0, 		1,		9999,	0x00},//F-87
	{999, 	1,		9999,	0x00},//F-88
	{1000,	1, 		9999,	0x00},//F-89
	{10, 		1,		9999,	0x00},//F-90
	{999, 	1,		9999,	0x00},//F-91
};
/************************************************************
*function		: WarnOutSwTab
************************************************************/

const int16_t WarnOutSwTab[16] = {
	0,1,10,11,100,101,110,111,1000,
	1001,1010,1011,1100,1101,1110,1111
};

/************************************************************
*function		: GetDotBitno
*description	: get data flag if it has dots?.
*On Entry	: item.
*On Exit		: dot bits
************************************************************/
int16_t GetDotBitno(uint16_t item)
{
	return (ParaCodeTAB[item][3]&0x0f);
}
/************************************************************
*function		: GetIfRWFlag
*description	: get data flag if it can writes?.
*On Entry	: item.
*On Exit		: r/w flag
************************************************************/
int16_t GetIfRWFlag(uint16_t item)
{
	return (ParaCodeTAB[item][3]&0x10);
}
/************************************************************
*function		: GetMaxPara
*description	: get data max limit.
*On Entry	: item.
*On Exit		: max data
************************************************************/
int16_t GetMaxPara(uint16_t item)
{
	return ParaCodeTAB[item][2];
}
/************************************************************
*function		: GetMinPara
*description	: get data min limit.
*On Entry	: item.
*On Exit		: min data
************************************************************/
int16_t GetMinPara(uint16_t item)
{
	return ParaCodeTAB[item][1];
}
/************************************************************
*function		: GetMenuIndex
*description	: get the parcode index.
*On Entry	: uaddr.
*On Exit		: index
************************************************************/
uint16_t GetMenuIndex(uint16_t uaddr)
{
	uint16_t tmpAddr;
	
	if(uaddr>=1&&uaddr<=16)
	{
		tmpAddr = uaddr - 1;
	}
	else if(uaddr>=20&&uaddr<=26)
	{
		tmpAddr = uaddr-20+emHeatOutput;
	}
	else if(uaddr>=30&&uaddr<=36)
	{
		tmpAddr = uaddr-30+emCoolOutput;
	}
	else if(uaddr>=40&&uaddr<=41)
	{
		tmpAddr = uaddr-40+emCascadeSwon;
	}
	else if(uaddr>=50&&uaddr<=51)
	{
		tmpAddr = uaddr-50+emErrCorrectedV;
	}
	else if(uaddr>=60&&uaddr<=64)
	{
		tmpAddr = uaddr-60+emuCommAddr;
	}
	else if(uaddr>=70&&uaddr<=73)
	{
		tmpAddr = uaddr-70+emuRstDefault;
	}
	else if(uaddr>=80&&uaddr<=91)
	{
		tmpAddr = uaddr-80+emqPID01Kp;
	}
	else //error address..
	{
		tmpAddr = 0xffff;
	}
	
	return tmpAddr;
}
/************************************************************
*function		: SetCodeDefault
*description	: set parameter code to default value.
*On Entry	: none.
*On Exit		: noe
************************************************************/
void SetCodeDefault(void)
{
	uint16_t ui;
	
	for(ui=0;ui<ParmMaxItem;ui++)
		gParcode.u16Buff[ui]=ParaCodeTAB[ui][0];
}
/******************************************************************************
*Function 		: void ReadCodeAtRom0(void)
*Description	: It reads datas from flash:
							: 1.parameter code
*******************************************************************************/
//void ReadCodeAtRom0(uint32_t *u32Buff)
//{
//	uint16_t	ui;
//	uint32_t 	address = FMC_Address0;
//
//	for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
//	{
//		u32Buff[ui] = *(__IO uint32_t *)address;
//	}
//}

//void SaveCodeAtRom0(uint32_t *u32Buff)
//{
//	FMC_ErasePage(FMC_Address0);
//	FMC_Program(FMC_Address0,ParmMaxBuff,u32Buff);
//}


void ReadCodeAtRom10(uint32_t *u32Buff)
{
	uint16_t	ui;
	uint32_t 	address = FMC_Address10;

	for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
	{
		u32Buff[ui] = *(__IO uint32_t *)address;
	}
}

void ReadCodeAtRom20(uint32_t *u32Buff)
{
	uint16_t	ui;
	uint32_t 	address = FMC_Address20;

	for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
	{
		u32Buff[ui] = *(__IO uint32_t *)address;
	}
}

void ReadCodeAtRom30(uint32_t *u32Buff)
{
	uint16_t	ui;
	uint32_t 	address = FMC_Address30;

	for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
	{
		u32Buff[ui] = *(__IO uint32_t *)address;
	}
}

void ReadCodeAtRom11(uint32_t *u32Buff)
{
	uint16_t	ui;
	uint32_t 	address = FMC_Address11;

	for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
	{
		u32Buff[ui] = *(__IO uint32_t *)address;
	}
}

void ReadCodeAtRom21(uint32_t *u32Buff)
{
	uint16_t	ui;
	uint32_t 	address = FMC_Address21;

	for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
	{
		u32Buff[ui] = *(__IO uint32_t *)address;
	}
}

void ReadCodeAtRom31(uint32_t *u32Buff)
{
	uint16_t	ui;
	uint32_t 	address = FMC_Address31;

	for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
	{
		u32Buff[ui] = *(__IO uint32_t *)address;
	}
}
/******************************************************************************
*Function 		: void ReadCodeAtRom1(void)
*Description	: It reads datas from flash:
							: 1.parameter code
*******************************************************************************/
//void ReadCodeAtRom1(uint32_t *u32Buff)
//{
//	uint16_t	ui;
//	uint32_t 	address = FMC_Address1;
//
//	for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
//	{
//		u32Buff[ui] = *(__IO uint32_t *)address;
//	}
//}
//
//void SaveCodeAtRom1(uint32_t *u32Buff)
//{
//	FMC_ErasePage(FMC_Address1);
//	
//	FMC_Program(FMC_Address1,ParmMaxBuff,u32Buff);
//}



//tjh
void SaveCodeAtRom(void)
{
//	FMC_ErasePage(FMC_Address0);
//	FMC_ErasePage(FMC_Address10);
////	FMC_ErasePage(FMC_Address20);
////	FMC_ErasePage(FMC_Address30);
//
//	FMC_Program(FMC_Address0,ParmMaxBuff,gParcode1.u32Buff);
//	FMC_Program(FMC_Address10,ParmMaxBuff,gParcode2.u32Buff);
////	FMC_Program(FMC_Address20,ParmMaxBuff,gParcode3.u32Buff);
////	FMC_Program(FMC_Address30,ParmMaxBuff,gParcode4.u32Buff);
}

void SaveCodeAtRom222(void)
{
//	FMC_ErasePage(FMC_Address1);
//	FMC_ErasePage(FMC_Address11);
////	FMC_ErasePage(FMC_Address21);
////	FMC_ErasePage(FMC_Address31);
//
//	FMC_Program(FMC_Address1,ParmMaxBuff,gParcode1.u32Buff);
//	FMC_Program(FMC_Address11,ParmMaxBuff,gParcode2.u32Buff);
////	FMC_Program(FMC_Address21,ParmMaxBuff,gParcode3.u32Buff);
////	FMC_Program(FMC_Address31,ParmMaxBuff,gParcode4.u32Buff);
}

void ReadCodeAtRom(void)
{
//	ReadCodeAtRom0(gParcode1.u32Buff);
//	ReadCodeAtRom10(gParcode2.u32Buff);
////	ReadCodeAtRom20(gParcode3.u32Buff);
////	ReadCodeAtRom30(gParcode4.u32Buff);
}

void ReadCodeAtRom222(void)
{
//	ReadCodeAtRom1(gParcode1.u32Buff);
//	ReadCodeAtRom11(gParcode2.u32Buff);
////	ReadCodeAtRom21(gParcode3.u32Buff);
////	ReadCodeAtRom31(gParcode4.u32Buff);
}

void SaveCodeAtRom0(void)
{
	FMC_ErasePage(FMC_Address0);
	FMC_Program(FMC_Address0,ParmMaxBuff,gParcode1.u32Buff);
	
	#if TempCtrlType>=TempCtrlWK02 
		FMC_ErasePage(FMC_Address10);	
		FMC_Program(FMC_Address10,ParmMaxBuff,gParcode2.u32Buff);	
		FMC_ErasePage(FMC_Address20);	
		FMC_Program(FMC_Address20,ParmMaxBuff,gParcode3.u32Buff);
		FMC_ErasePage(FMC_Address30);	
		FMC_Program(FMC_Address30,ParmMaxBuff,gParcode4.u32Buff);		
	#endif
}

//void SaveCodeAtRom1(void)
//{
//	FMC_ErasePage(FMC_Address1);
//	FMC_Program(FMC_Address1,ParmMaxBuff,gParcode1.u32Buff);
//	
//	#if TempCtrlType>=TempCtrlWK02 
//		FMC_ErasePage(FMC_Address11);	
//		FMC_Program(FMC_Address11,ParmMaxBuff,gParcode2.u32Buff);	
//		FMC_ErasePage(FMC_Address21);	
//		FMC_Program(FMC_Address21,ParmMaxBuff,gParcode3.u32Buff);	
//		FMC_ErasePage(FMC_Address31);	
//		FMC_Program(FMC_Address31,ParmMaxBuff,gParcode4.u32Buff);	
//	#endif
//}
//


void ReadCodeAtRom0(void)
{
	uint16_t	ui;
	uint32_t 	address = FMC_Address0;

	for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
	{
		
		gParcode1.u32Buff[ui] = *(__IO uint32_t *)address;
	}	

	#if TempCtrlType>=TempCtrlWK02 
		ui=0;
		address = FMC_Address10;
		for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
		{
			gParcode2.u32Buff[ui] = *(__IO uint32_t *)address;
		}

		ui=0;
		address = FMC_Address20;
		for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
		{
			gParcode3.u32Buff[ui] = *(__IO uint32_t *)address;
		}

		ui=0;
		address = FMC_Address30;
		for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
		{
			gParcode4.u32Buff[ui] = *(__IO uint32_t *)address;
		}		
	#endif
}

//void ReadCodeAtRom1(void)
//{
//	uint16_t	ui;
//	uint32_t 	address = FMC_Address1;
//
//	for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
//	{
//		
//		gParcode1.u32Buff[ui] = *(__IO uint32_t *)address;
//	}	
//
//	#if TempCtrlType>=TempCtrlWK02 
//		ui=0;
//		address = FMC_Address11;
//		for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
//		{
//			gParcode2.u32Buff[ui] = *(__IO uint32_t *)address;
//		}
//
//		ui=0;
//		address = FMC_Address21;
//		for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
//		{
//			gParcode3.u32Buff[ui] = *(__IO uint32_t *)address;
//		}
//
//		ui=0;
//		address = FMC_Address31;
//		for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
//		{
//			gParcode4.u32Buff[ui] = *(__IO uint32_t *)address;
//		}		
//	#endif
//}

void ReadCodeAtRom1(uint32_t *u32Buff,uint32_t Add)
{
	uint16_t	ui;
	uint32_t 	address = Add;

	for(ui=0;ui<ParmMaxBuff;ui++,address+=4)
	{
		u32Buff[ui] = *(__IO uint32_t *)address;
	}		
}

void SaveCodeAtRom1(uint32_t *u32Buff,uint32_t Add)
{
	FMC_ErasePage(Add);
	FMC_Program(Add,ParmMaxBuff,u32Buff);
}




/******************************************************************************
*Function 		: void InitPar2Code(void)
*Description	: It reads datas from flash:
							: 1.parameter code
*******************************************************************************/
void ReadCHIPID0Code(void)
{
	gEncryption.u32Buff[0]=FMC_Read(0x00500894);
	gEncryption.u32Buff[1]=FMC_Read(0x00500898);
	gEncryption.u32Buff[2]=FMC_Read(0x0050089C);
}

void ReadCHIPID1Code(void)
{
	gEncryption.u32Buff[3]=*(__IO uint32_t *)(FMC_Address2+12);
	gEncryption.u32Buff[4]=*(__IO uint32_t *)(FMC_Address2+16);
	gEncryption.u32Buff[5]=*(__IO uint32_t *)(FMC_Address2+20);
	gEncryption.u32Buff[6]=*(__IO uint32_t *)(FMC_Address2+24);
}

/******************************************************************************
*Function 		: void SavePar2Code(void)
*Description	: It seves datas to data flash:
							: 1.parameter code
*******************************************************************************/
void SaveCHIPID1Code(void)
{
	FMC_ErasePage(FMC_Address2);

	FMC_Program(FMC_Address2,7,gEncryption.u32Buff);
}

/******************************************************************************
*Function 		: void GetPassWord(void)
*Description	: It seves datas to data flash:
							: 1.parameter code
*******************************************************************************/
uint16_t GetPassWord(uint16_t id,uint16_t pw)
{
	uint16_t uchgpw;

	switch(id)
	{
		case 1:
			uchgpw = (pw-357)/11;
			break;
		case 2:
			uchgpw = (pw-153)/7;
			break;
		case 3:
			uchgpw = pw - 31527;
			break;
		case 4:
			uchgpw = pw - 25713;
			break;
		case 5:
			uchgpw = pw - 17375;
			break;
		case 6:
			uchgpw = pw + 21937;
			break;
		case 7:
			uchgpw = pw + 39713;
			break;
		default:
			uchgpw = 12345;
			break;
	}

	return uchgpw;
}


// added at 2023.04.18
void GetEncryptionCode(void)
{
	uint16_t chkid;
	
	chkid = gEncryption.Item.tPassWordt[6]&0x000f;
	gEncryption.Item.tPassWordc[0] = GetPassWord(chkid,gEncryption.Item.tPassWordt[0]);

	chkid = (gEncryption.Item.tPassWordt[6]>>4)&0x000f;
	gEncryption.Item.tPassWordc[1] = GetPassWord(chkid,gEncryption.Item.tPassWordt[1]);

	chkid = (gEncryption.Item.tPassWordt[6]>>8)&0x000f;
	gEncryption.Item.tPassWordc[2] = GetPassWord(chkid,gEncryption.Item.tPassWordt[2]);

	chkid = (gEncryption.Item.tPassWordt[6]>>12)&0x000f;
	gEncryption.Item.tPassWordc[3] = GetPassWord(chkid,gEncryption.Item.tPassWordt[3]);

	chkid = gEncryption.Item.tPassWordt[7]&0x000f;
	gEncryption.Item.tPassWordc[4] = GetPassWord(chkid,gEncryption.Item.tPassWordt[4]);

	chkid = (gEncryption.Item.tPassWordt[7]>>4)&0x000f;
	gEncryption.Item.tPassWordc[5] = GetPassWord(chkid,gEncryption.Item.tPassWordt[5]);
}

/******************************************************************************
*Function 		: void CheckPassWord(void)
*Description	: it check password if correct:
							: 1.on or off parameter
*******************************************************************************/
uint16_t CheckPassWord(void)
{
	uint16_t iError = 0;

	GetEncryptionCode();
		
	if(gEncryption.Item.tPassWordr[0]!=gEncryption.Item.tPassWordc[0])
		iError++;

	if(gEncryption.Item.tPassWordr[1]!=gEncryption.Item.tPassWordc[1])
		iError++;

	if(gEncryption.Item.tPassWordr[2]!=gEncryption.Item.tPassWordc[2])
		iError++;

	if(gEncryption.Item.tPassWordr[3]!=gEncryption.Item.tPassWordc[3])
		iError++;

	if(gEncryption.Item.tPassWordr[4]!=gEncryption.Item.tPassWordc[4])
		iError++;

	if(gEncryption.Item.tPassWordr[5]!=gEncryption.Item.tPassWordc[5])
		iError++;

	return iError;
}

ParCode* GetgParcode(void)
{
	switch(stMenu.MenuNum){
		case 0: return &gParcode1;break;
		case 1: return &gParcode2;break;
		case 2: return &gParcode3;break;
		default: return &gParcode4;break;
	}
}

