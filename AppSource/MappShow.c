/******************************************************************************
* @file  MappShow.c
* @author Of JSCC
* @version  V1.0.0
* @date  05/06/2025
* @brief  This file provides all the LED Showing firmware functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 

#include "MappShow.h"
#include "MappCode.h"

#define CH_A 	0x00
#define CH_b 	0x01
#define CH_C 	0x02
#define CH_d 	0x03
#define CH_E 	0x04
#define CH_F 	0x05
#define CH_n 	0x06
#define CH_r 	0x07
#define CH_H 	0x08
#define CH__ 	0x09
#define CH_P 	0x0a

//#define CH_DOT 	0x80
#define CH_DOT 	0x01

//-------------------------0,---1,---2,---3,---4,---5,---6,---7,---8,---9--
//const uint8_t strNo[10]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};
const uint8_t strNo[10]={0xfc,0x60,0xda,0xf2,0x66,0xb6,0xbe,0xe0,0xfe,0xf6};

//------------------------A,---b,---C,---d,---E,---F,---n,---r,--'-'---'_'---P--
//const uint8_t strCh[11]={0x77,0x7c,0x39,0x5e,0x79,0x71,0x54,0x50,0x40,0x08,0x73};
const uint8_t strCh[11]={0xee,0x3e,0x9c,0x7a,0x9e,0x8e,0x2a,0x0a,0x02,0x10,0xce};

extern uint8_t uLedBuff[8][4];

ShowBit tShowBit[4];
/************************************************************
*function		: DoLedBitScan
*description	: Scan for bIT led light.
*On Entry	: none
*On Exit		: none
************************************************************/
void DoLedBitScan(void)
{
	uint8_t ui;
	
	for(ui=0;ui<4;ui++)
	{
		if(tShowBit[ui].BitDot1>0)
			uLedBuff[2][ui] |= CH_DOT;

		if(tShowBit[ui].BitDot2>0)
			uLedBuff[6][ui] |= CH_DOT;

		if(tShowBit[ui].BitAlrm>0)
			uLedBuff[0][ui] |= CH_DOT;
		else
			uLedBuff[0][ui] &= 0xfe;
		
		if(tShowBit[ui].BitOutp>0)
			uLedBuff[1][ui] |= CH_DOT;
		else
			uLedBuff[1][ui] &= 0xfe;
	}
}
/************************************************************
*function		: SetOutpFlag
*description	: light out1 Flag led.
*On Entry	: flag.
*On Exit		: none
************************************************************/
void SetTempFlag(uint8_t id,uint8_t flag)
{
	tShowBit[id].BitTemp = flag;
}

/************************************************************
*function		: SetOutpFlag
*description	: light out1 Flag led.
*On Entry	: flag.
*On Exit		: none
************************************************************/
void SetOutpFlag(uint8_t id,uint8_t flag)
{
	tShowBit[id].BitOutp = flag;
}
/************************************************************
*function		: SetAlamFlag
*description	: light alam Flag led.
*On Entry	: flag.
*On Exit		: none
************************************************************/
void SetAlamFlag(uint8_t id,uint8_t flag)
{
	tShowBit[id].BitAlrm = flag;
}

/************************************************************
*function		: DispShowNo1
*description	: light number data.
*On Entry	: number data.
*On Exit		: none
************************************************************/
void DispShowNum1(uint8_t id,long num)
{
	uLedBuff[3][id] = strNo[num%10];
	
	if(num>=10)
		uLedBuff[2][id] = strNo[(num%100)/10];
	else
		uLedBuff[2][id] = 0x00;

	if(num>=100)
		uLedBuff[1][id] = strNo[(num%1000)/100];
	else
		uLedBuff[1][id] = 0x00;
	
	if(num>=1000)
		uLedBuff[0][id] = strNo[num/1000];
	else
		uLedBuff[0][id] = 0x00;
}

void DispShowNum2(uint8_t id,long num)
{
	uLedBuff[7][id] = strNo[num%10];
	
	if(num>=10)
		uLedBuff[6][id] = strNo[(num%100)/10];
	else
		uLedBuff[6][id] = 0x00;

	if(num>=100)
		uLedBuff[5][id] = strNo[(num%1000)/100];
	else
		uLedBuff[5][id] = 0x00;
	
	if(num>=1000)
		uLedBuff[4][id] = strNo[num/1000];
	else
		uLedBuff[4][id] = 0x00;
}
/************************************************************
*function		: DispShowFrac
*description	: light number data.
*On Entry	: number data,bits.
*On Exit		: none
************************************************************/
void DispShowFrc1(uint8_t id,long num,uint8_t Bit)
{
	uint16_t uSign;

	if(num<0){
		uSign = 1;
		num = -num;

		if(num>=1000){
			num = num/10;
			Bit = Bit - 1;
		}
	}
	else{
		uSign = 0;
		if(num>=10000){
			num = num/10;
			Bit = Bit - 1;
		}
	}
	
	DispShowNum1(id,num);
	
	tShowBit[id].BitDot1 = Bit;

	if(Bit==1)
	{
		if(num < 10)
			uLedBuff[2][id] = strNo[0];
	}
	
	if(uSign>0)
		uLedBuff[0][id] = strCh[CH_H];

	
}

void DispShowFrc2(uint8_t id,long num,uint8_t Bit)
{
	uint16_t uSign;

	if(num<0){
		uSign = 1;
		num = -num;

		if(num>=1000){
			num = num/10;
			Bit = Bit - 1;
		}
	}
	else{
		uSign = 0;
		if(num>=10000){
			num = num/10;
			Bit = Bit - 1;
		}
	}
	
	DispShowNum2(id,num);
	
	tShowBit[id].BitDot2 = Bit;

	if(Bit==1)
	{
		if(num < 10)
			uLedBuff[6][id] = strNo[0];
	}
	
	if(uSign>0)
		uLedBuff[4][id] = strCh[CH_H];
}
/************************************************************
*function		: DispMenuNum1
*description	: light number data.
*On Entry	: number data.
*On Exit		: none
************************************************************/
void DispMenuNum1(uint8_t id,long num)
{
	tShowBit[id].BitDot1 = 0;
	
	uLedBuff[3][id] = strNo[num%10];
	
	uLedBuff[2][id] = strNo[(num%100)/10];

	uLedBuff[1][id] = strNo[(num%1000)/100];
	
	uLedBuff[0][id] = strNo[num/1000];
}

void DispMenuNum2(uint8_t id,long num)
{
	tShowBit[id].BitDot2 = 0;
	
	uLedBuff[7][id] = strNo[num%10];
	
	uLedBuff[6][id] = strNo[(num%100)/10];

	uLedBuff[5][id] = strNo[(num%1000)/100];
	
	uLedBuff[4][id] = strNo[num/1000];
}

/************************************************************
*function		: DispMenuPswd
*description	: light number data.
*On Entry	: number data.
*On Exit		: none
************************************************************/
void DispMenuPswd(uint8_t id,uint16_t num)
{
	tShowBit[id].BitDot2 = 0;
	
	uLedBuff[7][id] = strNo[num%10];
	
	if(num>=10)
		uLedBuff[6][id] = strNo[(num%100)/10];
	else
		uLedBuff[6][id] = 0x00;

	if(num>=100)
		uLedBuff[5][id] = strNo[(num%1000)/100];
	else
		uLedBuff[5][id] = 0x00;
	
	uLedBuff[4][id] = strCh[CH_C];
}
/************************************************************
*function		: DispMenuFunc
*description	: light number data.
*On Entry	: number data.
*On Exit		: none
************************************************************/
void DispMenuFunc(uint8_t id,uint16_t func)
{
	tShowBit[id].BitDot2 = 0;
	
	if(func < emHeatOutput)
	{
		func += 1;
	}
	else if(func < emCoolOutput)
	{
		func = func-emHeatOutput+20;
	}
	else if(func < emCascadeSwon)
	{
		func = func-emCoolOutput+30;
	}
	else if(func < emErrCorrectedV)
	{
		func = func-emCascadeSwon+40;
	}
	else if(func < emuCommAddr)
	{
		func = func-emErrCorrectedV+50;
	}
	else if(func < emuRstDefault)
	{
		func = func-emuCommAddr+60;
	}
	else if(func < emqPID01Kp)
	{
		func = func-emuRstDefault+70;
	}
	else if(func < emTempSetVal)
	{
		func = func-emqPID01Kp+80;
	}

	uLedBuff[4][id] = strCh[CH_F];
	uLedBuff[5][id] = strCh[CH_H];
	uLedBuff[6][id] = strNo[func/10];
	uLedBuff[7][id] = strNo[func%10];
}
/************************************************************
*function		: DispMenuEnd
*description	: light number data.
*On Entry	: number data.
*On Exit		: none
************************************************************/
void DispMenuEnd(uint8_t id,uint16_t u8id)
{
	tShowBit[id].BitDot2 = 0;
	
	if(u8id>0){
		uLedBuff[4][id] = 0x00;
		uLedBuff[5][id] = strCh[CH_E];
		uLedBuff[6][id] = strCh[CH_n];
		uLedBuff[7][id] = strCh[CH_d];
	}
	else{
		uLedBuff[4][id] = 0x00;
		uLedBuff[5][id] = strCh[CH_E];
		uLedBuff[6][id] = strCh[CH_r];
		uLedBuff[7][id] = strCh[CH_r];
	}
}

/************************************************************
*function		: DispErrorCode
*description	: light err code.
*On Entry	: err code data.
*On Exit		: none
************************************************************/
void DispErrorCode(uint8_t id,uint16_t u8id)
{
	tShowBit[id].BitDot2 = 0;
	
	if(u8id==0xefff){
		uLedBuff[4][id] = 0x00;
		uLedBuff[5][id] = 0x00;
		uLedBuff[6][id] = 0x00;
		uLedBuff[7][id] = 0x00;
	}
	else if(u8id==0x7fff){
		uLedBuff[4][id] = 0x77;
		uLedBuff[5][id] = 0x1c;
		uLedBuff[6][id] = 0xd4;
		uLedBuff[7][id] = 0x80;
	}
	else{
		uLedBuff[4][id] = strCh[CH_E];
		uLedBuff[5][id] = strCh[CH_r];
		//modified at 2025.09.18 xts
		if(u8id<10)
		{
			uLedBuff[6][id] = strCh[CH__];
			uLedBuff[7][id] = strNo[u8id%10];
		}
		else
		{
			uLedBuff[6][id] = strNo[u8id/10];
			uLedBuff[7][id] = strNo[u8id%10];
		}
	}
}
/************************************************************
*function		: DispLogoCode
*description	: light jscc logo.
*On Entry	: jscc.
*On Exit		: none
************************************************************/
void DispLogoCode(uint8_t id)
{
	tShowBit[id].BitDot1 = 0;
	
	uLedBuff[0][id] = 0x1e;
	uLedBuff[1][id] = 0x6d;
	uLedBuff[2][id] = 0x39;
	uLedBuff[3][id] = 0x39;
}
/************************************************************
*function		: DispMenuOff1
*description	: light Off.
*On Entry	: none.
*On Exit		: none
************************************************************/
void DispMenuOff1(uint8_t id)
{
	tShowBit[id].BitDot1 = 0;
	uLedBuff[0][id] = 0x00;
	uLedBuff[1][id] = 0x00;
	uLedBuff[2][id] = 0x00;
	uLedBuff[3][id] = 0x00;
}

void DispMenuOff2(uint8_t id)
{
	tShowBit[id].BitDot2 = 0;
	uLedBuff[4][id] = 0x00;
	uLedBuff[5][id] = 0x00;
	uLedBuff[6][id] = 0x00;
	uLedBuff[7][id] = 0x00;
}

