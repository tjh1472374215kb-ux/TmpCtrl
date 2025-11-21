/******************************************************************************
* @file  drvForLED&KEY.c
* @author Of JSCC
* @version  V1.0.0
* @date  05/06/2025
* @brief  This file provides all the LED&KEY firmware functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 

#include "MainDefine.h"
#include "MappShow.h"
#include "MappMenu.h"

typedef struct{
    uint8_t     u8KeyState;   //2025.10.15 by
	uint8_t 	u8Step;
	uint8_t 	uKeyin;
	uint8_t 	uKeybk;
	uint8_t 	uDatKey;
	uint8_t 	uKeyDly;
	uint8_t 	uKeyBox;
	uint8_t 	uKeyTmr;
	uint16_t 	uKeyCnt;
	uint16_t	uKeyCntTemp;
}SCAN_PARA;

SCAN_PARA dtScan;

extern MainMenu stMenu;
	
uint8_t gLedBuff[9];
uint8_t gLedBuff2[8];
uint8_t gLedBuff3[8];
uint8_t gLedBuff4[8];

void drvLightLed(uint8_t);
void drvWKxxLightLed(uint8_t Buffx);
/************************************************************
*function		: DoLedKeyScan
*description	: Scan for key in?or led light?
*On Entry	: none
*On Exit		: none
************************************************************/
#if TempCtrlType>=TempCtrlWK02
void DoWKxxLedKeyScan(void)
{
    static uint8_t count = 0;
        
    dtScan.u8KeyState = 0;
    dtScan.uKeyin = 0;
    
    switch(dtScan.u8Step)
    {
        case 0:
            SCAN_SEL8_L;
            if(count==0)drvWKxxLightLed(0);
            SCAN_SEL1_H;
            count++;
            if(count>=3)
            {
                count = 0;
                dtScan.u8Step=1;
                break;
            }
            break;
        case 1:
            SCAN_SEL1_L;
            if(count==0)drvWKxxLightLed(1);
            SCAN_SEL2_H;
            count++;
            if(count>=3)
            {
                count = 0;
                dtScan.u8Step=2;
                break;
            }
            break;
        case 2:
            SCAN_SEL2_L;
            if(count==0)drvWKxxLightLed(2);
            SCAN_SEL3_H;
            count++;
            if(count>=3)
            {
                count = 0;
                dtScan.u8Step=3;
                break;
            }
            break;
        case 3:
            SCAN_SEL3_L;
            if(count==0)drvWKxxLightLed(3);
            SCAN_SEL4_H;
            count++;
            if(count>=3)
            {
                count = 0;
                dtScan.u8Step=4;
                break;
            }
            break;
        case 4:
            SCAN_SEL4_L;
            drvWKxxLightLed(4);
            SCAN_SEL5_H;
            dtScan.u8Step=5;
            break;
        case 5:
            SCAN_SEL5_L;
            drvWKxxLightLed(5);
            SCAN_SEL6_H;
            dtScan.u8Step=6;
            break;
        case 6:
            SCAN_SEL6_L;
            drvWKxxLightLed(6);
            SCAN_SEL7_H;
            dtScan.u8Step=7;
            break;
        default:
            SCAN_SEL7_L;
            drvWKxxLightLed(7);
            SCAN_SEL8_H;
            dtScan.u8Step=0;
            break;
    }
    
    if(P_KEYMODE_IN == 0)
    {
        dtScan.u8KeyState |= 0x01;
    }
    else
    {
        dtScan.u8KeyState &= ~0x01;
    }
    if(P_KEYUP_IN == 0)
    {
        dtScan.u8KeyState |= 0x02;
    }
    else
    {
        dtScan.u8KeyState &= ~0x02;
    }
    if(P_KEYDOWN_IN == 0)
    {
        dtScan.u8KeyState |= 0x04;
    }
    else
    {
        dtScan.u8KeyState &= ~0x04;
    }
    if(P_KEYENTER_IN == 0)
    {
        dtScan.u8KeyState |= 0x08;
    }
    else
    {
        dtScan.u8KeyState &= ~0x08;
    }
    
//        /* ÅÐ¶ÏÊäÈëµÄ°´¼ü */
//        (!P_KEYMODE_IN ) ? (dtScan.u8KeyState |= 0x01) : (dtScan.u8KeyState &= ~0x01);
//        (!P_KEYUP_IN   ) ? (dtScan.u8KeyState |= 0x02) : (dtScan.u8KeyState &= ~0x02);
//        (!P_KEYDOWN_IN ) ? (dtScan.u8KeyState |= 0x04) : (dtScan.u8KeyState &= ~0x04);
//        (!P_KEYENTER_IN) ? (dtScan.u8KeyState |= 0x08) : (dtScan.u8KeyState &= ~0x08);
    
    switch(dtScan.u8KeyState)
    {
        case 0x01: dtScan.uKeyin = 1; break;
        case 0x02: dtScan.uKeyin = 2; break;
        case 0x04: dtScan.uKeyin = 3; break;
        case 0x08: dtScan.uKeyin = 4; break;
        default  : dtScan.uKeyin = 0;
    }
    
    if(dtScan.uKeyin>0){ //if key in 
        dtScan.uKeyTmr = 0;
        //check key in.
        if(dtScan.uKeybk==dtScan.uKeyin){
			dtScan.uKeyCntTemp++;
			if(dtScan.uKeyCntTemp>=9){
				dtScan.uKeyCntTemp=0;
				dtScan.uKeyCnt++;
				}
            //make sure the press key.
            if(dtScan.uKeyCnt>3){
                if(dtScan.uKeyDly==0){
                    dtScan.uDatKey=dtScan.uKeyin;
					dtScan.uKeyDly = 150;
                    dtScan.uKeyBox = 1;

					stMenu.uKeySV=1;

                }
            }
        }
        else{//new key in.
            dtScan.uKeybk = dtScan.uKeyin; 
            dtScan.uKeyCnt = 0;
		dtScan.uKeyCntTemp=0;
        }
    }

     // key release ,clear all status.
    if(dtScan.uKeyTmr<15){
        dtScan.uKeyTmr++;
        if(dtScan.uKeyTmr==14){
            dtScan.uKeybk = 0;
            dtScan.uKeyCnt=0;
			dtScan.uKeyCntTemp=0;

			stMenu.uKeySV=0;

        }
    }

    //key delay during the key issue.
    if(dtScan.uKeyDly>0)
        dtScan.uKeyDly--;
}
#endif

void DoLedKeyScan(void)
{
	dtScan.uKeyin = 0;
	switch(dtScan.u8Step){
		case 0:
			SCAN_SEL9_L;
			drvLightLed(gLedBuff[1]);
			SCAN_SEL1_H;
			dtScan.u8Step=1;
			return;
		case 1:
			if(P_KEY_IN>0)
				dtScan.uKeyin= KEY_MODE;

			SCAN_SEL1_L;
			drvLightLed(gLedBuff[2]);
			SCAN_SEL2_H;
			dtScan.u8Step=2;
			break;
		case 2:
			if(P_KEY_IN>0)
				dtScan.uKeyin= KEY_ENTER;

			SCAN_SEL2_L;
			drvLightLed(gLedBuff[3]);
			SCAN_SEL3_H;
			dtScan.u8Step=3;
			break;
		case 3:
			if(P_KEY_IN>0)
				dtScan.uKeyin= KEY_UP;

			SCAN_SEL3_L;
			drvLightLed(gLedBuff[4]);
			SCAN_SEL4_H;
			dtScan.u8Step=4;
			break;
		case 4:
			if(P_KEY_IN>0)
				dtScan.uKeyin= KEY_DOWN;
			
			SCAN_SEL4_L;
			drvLightLed(gLedBuff[5]);
			SCAN_SEL5_H;
			dtScan.u8Step=5;
			break;
		case 5:
			SCAN_SEL5_L;
			drvLightLed(gLedBuff[6]);
			SCAN_SEL6_H;
			dtScan.u8Step=6;
			return;
		case 6:
			SCAN_SEL6_L;
			drvLightLed(gLedBuff[7]);
			SCAN_SEL7_H;
			dtScan.u8Step=7;
			return;
		case 7:
			SCAN_SEL7_L;
			drvLightLed(gLedBuff[8]);
			SCAN_SEL8_H;
			dtScan.u8Step=8;
			return;
		default:
			SCAN_SEL8_L;
			drvLightLed(gLedBuff[0]);
			SCAN_SEL9_H;
			dtScan.u8Step=0;
			return;
	}

	if(dtScan.uKeyin>0){ //if key in 
		dtScan.uKeyTmr = 0;
		//check key in.
		if(dtScan.uKeybk==dtScan.uKeyin){ 
			dtScan.uKeyCnt++;
			//make sure the press key.
			if(dtScan.uKeyCnt>3){
				if(dtScan.uKeyDly==0){
					dtScan.uDatKey=dtScan.uKeyin;
					dtScan.uKeyDly = 60;
					dtScan.uKeyBox = 1;
				}
			}
		}
		else{//new key in.
			dtScan.uKeybk = dtScan.uKeyin; 
			dtScan.uKeyCnt = 0;
		}
	}

	 // key release ,clear all status.
	if(dtScan.uKeyTmr<15){
		dtScan.uKeyTmr++;
		if(dtScan.uKeyTmr==14){
			dtScan.uKeybk = 0;
			dtScan.uKeyCnt=0;
		}
	}

	//key delay during the key issue.
	if(dtScan.uKeyDly>0)
		dtScan.uKeyDly--;
}
/************************************************************
*function		: InitialKeyData
*description	: 0
*On Entry	: none
*On Exit		: none
************************************************************/
void InitialKeyData(void)
{
	dtScan.uKeyBox = 0;
	dtScan.uDatKey = 0;
}
/************************************************************
*function		: drvLightLed
*description	: light one led
*On Entry	: none
*On Exit		: none
************************************************************/
void SPI_Delay(void)
{
	uint8_t count=3;
	while(count--);
}
#if TempCtrlType>=TempCtrlWK02
void drvWKxxLightLed(uint8_t Buffx)
{
    uint8_t ui;
    
    for(ui=0; ui<8; ui++)
    {
        tShowPara.LEDx = 0;
        if((gLedBuffx(Buffx)>>(7-ui))&0x01)
            HC_SDI1_H;
        else
            HC_SDI1_L;
        
        tShowPara.LEDx = 1;
        if((gLedBuffx(Buffx)>>(7-ui))&0x01)
            HC_SDI2_H;
        else
            HC_SDI2_L;
        
        tShowPara.LEDx = 2;
        if((gLedBuffx(Buffx)>>(7-ui))&0x01)
            HC_SDI3_H;
        else
            HC_SDI3_L;
        
        tShowPara.LEDx = 3;
        if((gLedBuffx(Buffx)>>(7-ui))&0x01)
            HC_SDI4_H;
        else
            HC_SDI4_L;
        
        HC_SPICK_L;
        SPI_Delay();
        HC_SPICK_H;
        SPI_Delay();
    }
    
    HC_SPICS_H;
    SPI_Delay();
    HC_SPICS_L;
    SPI_Delay();
}
#endif
void drvLightLed(uint8_t u8outs)
{
	uint8_t ui;//Bit; 

	HC_SPICS_H;
	SPI_Delay();
	for(ui=0; ui<8; ui++)
	{  	
		if((u8outs>>(7-ui))&0x01)
			HC_SPIDO_H;
		else
			HC_SPIDO_L;

		SPI_Delay();
		HC_SPICK_H;
		SPI_Delay();
		SPI_Delay();
		HC_SPICK_L;
		SPI_Delay();
	}
	SPI_Delay();
	HC_SPIDO_L;
	SPI_Delay();
	HC_SPICS_L;
}

/************************************************************
*function		: MsgIfKeyIn
*description	: judge if key in?
*On Entry	: none
*On Exit		: none
************************************************************/
uint8_t GetMsgIfKeyIn(void)
{
	if(dtScan.uKeyBox>0){
		
		dtScan.uKeyBox=0;
		return 1;
	}

	return 0;
}
/************************************************************
*function		: MsgKeyData
*description	: Get the key value
*On Entry	: none
*On Exit		: key value
************************************************************/
uint8_t GetMsgKeyData(void)
{
	return dtScan.uDatKey;
}
/************************************************************
*function		: MsgKeyCnt
*description	: Get the key in time for long key?
*On Entry	: none
*On Exit		: none
************************************************************/
uint16_t GetMsgKeyCnt(void)
{
	return dtScan.uKeyCnt;
}

