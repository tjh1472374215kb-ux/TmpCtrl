#include "MappTest.h"
#include "MappShow.h"
#include "MappCode.h"
#include "MCtrlRxIN.h"      //2025.9.26 by


TestData tTestData;
TestPara tTestPara;

void MappMTestFunc(void)
{
	if(tTestPara.MTestStep==1)
	{
		SCAN_SEL2_H;
		
		tTestPara.uDelayCnt=2;
		while(tTestPara.uDelayCnt--);
		if(P_KEY_ET>0)
			tTestPara.MTestStep=2;
		else
			tTestPara.MTestStep=0;

		tTestPara.uDelayCnt = 6000;

		SCAN_SEL2_L;
	}
	else if(tTestPara.MTestStep==2)
	{
		SCAN_SEL2_H;
		if(tTestPara.uDelayCnt>0)
		{
			tTestPara.uDelayCnt--;

			if(P_KEY_ET>0)
			{
				if(tTestData.Item.CtrlFlag>0)
				{
					uint16_t ui;
					
					for(ui=0;ui<16;ui++)
						tTestData.strBuf[ui] = 0;
					tTestData.Item.SwVersion = SofeWareVer;
					DispShowFrc2(0,SofeWareVer,2);
				}
			}
			else
			{
				if(tTestData.Item.CtrlFlag>0)
				{
					tTestPara.MTestStep=3;
					tTestPara.IOoutStep=1;

					tTestPara.M1State=1;
					tTestPara.M2State=1;
					tTestPara.M3State=1;

					tTestPara.AdcSum[0] = 0;
					tTestPara.AdcSum[1] = 0;
					tTestPara.AdcSum[2] = 0;
					tTestPara.AdcCnt = 0;

					PORT->PM0 &= 0x30;

					ADC_Start();
				}
				else
				{
					tTestPara.MTestStep=0;
				}
			}
		}
		else
		{
			tTestPara.MTestStep=0;
		}

		SCAN_SEL2_L;
	}
	else if(tTestPara.MTestStep==3)
	{
		if(tTestData.Item.CtrlFlag>0)
		{
			MappIOOutFunc();
			MappIOAdcFunc();
			MappIOLedFunc();
		}
	}
}


void MappIOOutFunc(void)
{
	switch(tTestPara.IOoutStep)
	{
		case 1:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				P_RELAY1_H;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep ++;
			}
			break;
		case 2:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				P_RELAY1_L;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep ++;
			}
			break;
		case 3:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				P_RELAY2_H;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep ++;
			}
			break;
		case 4:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				P_RELAY2_L;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep ++;
			}
			break;
		case 5:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				P_TEST02_H;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep ++;
			}
			break;
		case 6:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				P_TEST02_L;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep ++;
			}
			break;
		case 7:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				P_TEST03_H;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep ++;
			}
			break;
		case 8:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				P_TEST03_L;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep ++;
			}
			break;
		case 9:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				P_TEST06_H;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep ++;
			}
			break;
		case 10:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				P_TEST06_L;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep ++;
			}
			break;
		case 11:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				LHA_MOSI_H;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep ++;
			}
			break;
		case 12:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				LHA_MOSI_L;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep ++;
			}
			break;
		case 13:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				LHA_SCLK_H;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep ++;
			}
			break;
		case 14:
			if(tTestPara.uDelayCnt>0)
				tTestPara.uDelayCnt--;
			else
			{
				LHA_SCLK_L;
				tTestPara.uDelayCnt=20;
				tTestPara.IOoutStep =1;
			}
			break;
		default:
			break;
	}
}

void MappIOCntFunc(void)
{
	if(tTestData.Item.CtrlFlag>0)
	{
		if(LHA_MISO_I>0)
		{
			if(tTestPara.M1State==0)
			{
				tTestData.Item.M1Count++;
			}
			tTestPara.M1State=1;
		}
		else
		{
			tTestPara.M1State=0;
		}

		if(P_X1_IN>0)
		{
			if(tTestPara.M2State==0)
			{
				tTestData.Item.M2Count++;
			}
			tTestPara.M2State=1;
		}
		else
		{
			tTestPara.M2State=0;
		}

		if(P_X2_IN>0)
		{
			if(tTestPara.M3State==0)
			{
				tTestData.Item.M3Count++;
			}
			tTestPara.M3State=1;
		}
		else
		{
			tTestPara.M3State=0;
		}
	}
}

void MappIOAdcFunc(void)
{
//    static uint8_t LHA_Init_Flag = 0;
    
	if(tTestPara.AdcCnt<15)
	{
		tTestPara.AdcCnt++;
		
		tTestPara.AdcSum[0] += ADC_GetResult(8);
		tTestPara.AdcSum[1] += ADC_GetResult(16);
		tTestPara.AdcSum[2] += ADC_GetResult(17);
		
	}
	else
	{
		tTestData.Item.ADCVREF = tTestPara.AdcSum[0]>>4;
		tTestData.Item.ADCTEMP = tTestPara.AdcSum[1]>>4;
		tTestData.Item.ADCCOLD = tTestPara.AdcSum[2]>>4;
	}
    
    //2025.9.26 by
    #if (TempCtrlType==TempCtrlWK04 || TempCtrlType==TempCtrlWK02)
    
    /* Update T1,T2,T3 and T4 */
    
/*    if(!LHA_Init_Flag)
    {
        LHAData.WRITE1 = TC1;
        LHAData.WRITE2 = TC2;
        LHAData.WRITE3 = TC1;
        LHAData.WRITE4 = TC2;
        
        Sensor_Mode_Select(TC_MODE);
        
        LHA_CS1_H;
        LHA_CS2_L;
        
        LHA_WR_Data(TC1);
        LHA_WR_Data(0);
        
        LHA_CS1_L;
        LHA_CS2_H;
        
        LHA_WR_Data(TC1);
        LHA_WR_Data(0);
        
        LHA_CS_Flag = 1;
        LHA_Init_Flag = 1;
    }
    
    if(!LHA_MISO_I)
    {
        if(LHA_CS_Flag == 1)
        {
            ReadTC1TC2Data();
        
            tTestData.Item.T1Value = (uint16_t)LHAData.RawDataLB[0];
            tTestData.Item.T2Value = (uint16_t)LHAData.RawDataLB[1];
            
            LHA_CS1_H;
            LHA_CS2_L;
            LHA_CS_Flag = 2;
        }
        else if(LHA_CS_Flag == 2)
        {
            ReadTC3TC4Data();
            
            tTestData.Item.T3Value = (uint16_t)LHAData.RawDataLB[2];
            tTestData.Item.T4Value = (uint16_t)LHAData.RawDataLB[3];
            
            LHA_CS1_L;
            LHA_CS2_H;
            LHA_CS_Flag = 1;
        }
    } */
    
    #elif (TempCtrlType==TempCtrlWF96 || TempCtrlType==TempCtrlWF96R || TempCtrlType==TempCtrlWF49 || TempCtrlType==TempCtrlWF49R)
    
    /* Update T1 and T2 */
    
    if(!LHA_Init_Flag)
    {
        LHAData.WRITE1 = TC1;
        LHAData.WRITE2 = TC2;
        
        Sensor_Mode_Select(TC_MODE);
        
        LHA_WR_Data(TC1);
        LHA_WR_Data(0);
        
        LHA_Init_Flag = 1;
    }
    
    if(!LHA_MISO_I)
    {
        ReadTC1TC2Data();
        
        tTestData.Item.T1Value = (uint16_t)LHAData.RawDataLB[0];
        tTestData.Item.T2Value = (uint16_t)LHAData.RawDataLB[1];
    }
    
    #else /* if (TempCtrlType==TempCtrlWF48 || TempCtrlType==TempCtrlWF48C || TempCtrlType==TempCtrlWF72 || TempCtrlType==TempCtrlWF72R) */
    
    /* Update T1 */
    
    if(!LHA_Init_Flag)
    {
        LHAData.WRITE1 = TC1;
        
        Sensor_Mode_Select(TC_MODE);
        
        LHA_WR_Data(TC1);
        LHA_WR_Data(0);
        
        LHA_Init_Flag = 1;
    }
    
    if(!LHA_MISO_I)
    {
        ReadTC1Data();
        
        tTestData.Item.T1Value = (uint16_t)LHAData.RawDataLB[0];
    }
    
    #endif
    
}

void MappIOLedFunc(void)
{
	 //no key in.
	if(!GetMsgIfKeyIn()) 
	{
		return;
	}

	tTestPara.AdjShow = 0;
	switch(GetMsgKeyData())
	{
		case KEY_MODE:
			DispMenuNum1(0,0123);
			DispMenuNum2(0,4567);
		
			tTestData.Item.KeyMode = 1;
			tTestPara.uKeyFlag |=0x01;
			break;
		case KEY_UP:
			DispShowFrc1(0,1234,1);
			DispShowFrc2(0,5678,1);
			tTestData.Item.KeyUp = 1;
			tTestPara.uKeyFlag |=0x02;
			break;
		case KEY_DOWN:
			DispShowFrc1(0,2345,1);
			DispShowFrc2(0,6789,1);
			tTestData.Item.KeyDown = 1;
			tTestPara.uKeyFlag |=0x04;
			break;
		case KEY_ENTER:
			DispShowFrc1(0,3456,1);
			DispShowFrc2(0,7890,1);
			tTestData.Item.KeyEnter = 1;
			tTestPara.uKeyFlag |=0x08;
			break;
		default:
			tTestPara.AdjShow = 0;
			break;
	}
}


