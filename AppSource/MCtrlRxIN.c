#include "MCtrlMain.h"
#include "MappCode.h"

int16_t RxTempRange[][2]={
	{-200,1300},//K
	{-200, 800},//E
	{-200,1100},//J
	{-200, 400}, //T
	{-200,1300},//N
	{0,	  1700},//S
	{0,   1700},//R
	{100, 1800},//B
	{0, 	 0},//nc
	{-200, 600},//PT100
	{-80,  300} //Ni120
};


/* arrPlenth[] 和 arrNlenth[] 分别保存正、负分度表的长度 */

/*                      nc  K   E    J   T    N    S    R    B   nc  Pt100  Ni120	 */
uint16_t arrPlenth[] = {0,1373,801,1101,401,1301,1701,1701,1771, 0,   601,   301};
uint16_t arrNlenth[] = {0, 201,  0, 101,201, 201,   0,   0,   0, 0,   201,    80};



#include "MCtrlRxTab.c"

tLHAData LHAData;
tADCData ADCData;
tCALData CALData;
tCONVData CONVData;



float Cold_Vol_Calc(void);
uint8_t GetLHAFSR(uint16_t LHA_CONFIG);
uint8_t GetLHAMUX(uint16_t LHA_CONFIG);
uint16_t TcrCorrectFactor(uint8_t LHA_PGA);
int8_t LHA_ZERO_OFFSET(uint8_t LHA_PGA);
uint16_t LHA7918_CAL(uint8_t LHA_PGA);


void LHA7918_Init(void)
{
    LHAData.thermotype  = gParcode.Item.SensorType;
    LHAData.CascadeSwon = gParcode.Item.CascadeSwon;
    
    
    if(LHAData.thermotype < 9)
    {
        /* 选择热电偶模式 */
        Sensor_Mode_Select(TC_MODE);
        
        #if (TempCtrl_WF48x || TempCtrl_WF72x)
        
        LHAData.WRITE0 = TC1V2;
        LHAData.WRITE1 = TC1;
        LHAData.WRITE2 = LHACOLD;
        
        #else /* if (TempCtrl_WF96x || TempCtrl_WF49x || TempCtrl_WT03 || TempCtrl_WT07) */
        
        LHAData.WRITE0 = TC1V2;
        LHAData.WRITE1 = TC1;
        if(LHAData.CascadeSwon == 2) LHAData.WRITE2 = TC2;
        
        #endif
        
        LHAData.TC1MeasTemp = 0;
        LHAData.TC2MeasTemp = 0;
        LHAData.TCInit = 0;
        LHAData.TC_V2_Flg = 0;
        LHAData.LHA_Step = 0;
    }
    else
    {
        /* 选择热电阻模式 */
        Sensor_Mode_Select(RTD_MODE);
        
        #if(TempCtrl_WF48x || TempCtrl_WF72x)
        
        LHAData.WRITE1 = RTD1P;
        LHAData.WRITE2 = RTD1N;
        LHAData.WRITE3 = LHACOLD;
        
        #else /* if(TempCtrl_WF96x || TempCtrl_WF49x || TempCtrl_WT03 || TempCtrl_WT07) */
        
        LHAData.WRITE1 = RTD1P;
        LHAData.WRITE2 = RTD1N;
        if(LHAData.CascadeSwon == 2)
        {
            LHAData.WRITE3 = RTD2P;
            LHAData.WRITE4 = RTD2N;
        }
        
        #endif
        
        LHAData.RTD1MeasTemp = 0;
        LHAData.RTD2MeasTemp = 0;
        LHAData.RTDInit = 0;
        LHAData.LHA_Step = 2;
    }
    /*-----------------------------------------------*/
    
    CALData.cold_temp_offset = 0;
    CALData.LHA7918_ZERO_OFFSET1 = 0;
    CALData.LHA7918_ZERO_OFFSET2 = 0;
    CALData.LHA7918_ZERO_OFFSET3 = 0;
    CALData.LHA7918_CAL1 = 32768;
    CALData.LHA7918_CAL2 = 32768;
    CALData.LHA7918_CAL3 = 32768;
    CALData.V_ref = 3318;
    CALData.Res_ref = 24000;
    CALData.MCU_Vref = 2495;
    
    /*-----------------------------------------------*/
    
    /* 写入默认值，防止第一次启动时 LHA_MISO_I 不置低电平 */
    LHA_WR_Data(TC1);
    LHA_WR_Data(0);
    
    /* 使能ADC启动转换 */
    ADC_Start();
}

void LHA7918_Read(void)
{
    if(!LHA_MISO_I)
    {
        if(LHAData.thermotype < 9)
        {
            ReadTCData();
        }
        else
        {
            ReadRTDData();
        }
    }
}

void ReadTCData(void)
{
    if(LHAData.CascadeSwon == 1)
    {
        if(LHAData.TC_V2_Flg < 1)
        {
            /* 获取热电偶的V2数据，仅读取一次 */
            ReadTCxV2();
        }
        else
        {
            #if (TempCtrl_WF96x || TempCtrl_WF49x || TempCtrl_WT03 || TempCtrl_WT07)
            
            ReadTC1Data();
            
            #else /* if (TempCtrl_WF48x || TempCtrl_WF72x) */
            
            ReadTC1COLDData();
            
            #endif
        }
    }
    
    #if (TempCtrl_WF96x || TempCtrl_WF49x || TempCtrl_WT03 || TempCtrl_WT07)
    
    else /* if(LHAData.CascadeSwon == 2) */
    {
        if(LHAData.TC_V2_Flg < 2)
        {
            /* 获取热电偶的V2数据，仅读取一次 */
            ReadTCxV2();
        }
        else
        {
            ReadTC1TC2Data();
        }
    }
    
    #endif
    
}

void ReadRTDData(void)
{
    /* 未开串级 */
    if(LHAData.CascadeSwon == 1)
    {
        ReadRTD1Data();
    }
    
    #if (TempCtrl_WF96x || TempCtrl_WF49x || TempCtrl_WT03 || TempCtrl_WT07)
    
    /* 开启串级 */
    else
    {
        ReadRTD1RTD2Data();
    }
    
    #endif
}


/************************************************************
*function		: ReadTCxV2
*description	: Read V2 of TC1 or TC2.
*On Entry	    : none
*On Exit		: none
************************************************************/
void ReadTCxV2(void)
{
    static uint8_t TCxV2Step = 0;
    
    switch(TCxV2Step)
    {
        /* 配置LHA读取TC1的V2数据 */
        case 0:
        {
            LHA_WR_Data(TC1V2);
            LHA_WR_Data(0);
            TCxV2Step++;
            break;
        }
        /* 舍弃 */
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            TCxV2Step++;
            break;
        }
        /* 读取TC1的V2数据，并配置LHA读取TC2的V2数据 */
        case 2:
        {
            LHAData.Read_TC1_V2 = LHA_WR_Data(TC2V2);
            LHA_WR_Data(0);
            LHAData.TC_V2_Flg = 1;
            TCxV2Step++;
            break;
        }
        /* 舍弃 */
        case 3:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            TCxV2Step++;
            break;
        }
        /* 读取TC2的V2数据 */
        default:
        {
            LHAData.Read_TC2_V2 = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.TC_V2_Flg = 2;
            TCxV2Step = 0;
            break;
        }
    }
}
/************************************************************
*function		: ReadTC1Data
*description	: Read the data of TC1.
*On Entry	    : none
*On Exit		: none
************************************************************/
void ReadTC1Data(void)
{
    switch(LHAData.LHA_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(LHAData.WRITE1);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 TC1 */
        case 2:
        {
            /* 读取测量值 */
            LHAData.RawData[0] = LHA_WR_Data(0);
            /* 读取配置值 */
            LHAData.Config[0]  = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHAData.RawData[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHAData.RawData[2] = LHA_WR_Data(LHAData.WRITE1);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        default:
        {
            LHAData.RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            /* TC1已有数据 */
            LHAData.TCInit = 1;
            LHAData.LHAOut = 1;
            LHAData.LHA_Step = 2;
            break;
        }
    }
    
    /* 数据4次滤波 */
    if(LHAData.LHAOut > 0)
    {
        LHA7918_LB();
    }
}
/************************************************************
*function		: ReadTC1COLDData
*description	: Read the data of TC1 and COLD.
*On Entry	    : none
*On Exit		: none
************************************************************/
void ReadTC1COLDData(void)
{
    switch(LHAData.LHA_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(LHAData.WRITE1);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 TC1 */
        case 2:
        {
            /* 读取测量值 */
            LHAData.RawData[0] = LHA_WR_Data(0);
            /* 读取配置值 */
            LHAData.Config[0]  = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHAData.RawData[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHAData.RawData[2] = LHA_WR_Data(LHAData.WRITE2);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHAData.RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHAOut = 1;
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 COLD */
        case 6:
        {
            /* 读取测量值 */
            LHAData.RawData[4] = LHA_WR_Data(0);
            /* 读取配置值 */
            LHAData.Config[1]  = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 7:
        {
            LHAData.RawData[5] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 8:
        {
            LHAData.RawData[6] = LHA_WR_Data(LHAData.WRITE1);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        default:
        {
            LHAData.RawData[7] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            /* TC1 COLD 已有数据 */
            LHAData.TCInit = 1;
            LHAData.LHAOut = 2;
            LHAData.LHA_Step = 2;
            break;
        }
    }
    
    /* 数据4次滤波 */
    if(LHAData.LHAOut > 0)
    {
        LHA7918_LB();
    }
}
/************************************************************
*function		: ReadRTD1Data
*description	: Read the data of RTD1.
*On Entry	    : none
*On Exit		: none
************************************************************/
void ReadRTD1Data(void)
{
    #if (TempCtrl_WF96x || TempCtrl_WF49x || TempCtrl_WT03 || TempCtrl_WT07)
    
    switch(LHAData.LHA_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(LHAData.WRITE1);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 RTD1P */
        case 2:
        {
            LHAData.RawData[0] = LHA_WR_Data(0);
            LHAData.Config[0]  = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHAData.RawData[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHAData.RawData[2] = LHA_WR_Data(LHAData.WRITE2);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHAData.RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHAOut = 1;
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 RTD1N */
        case 6:
        {
            LHAData.RawData[4] = LHA_WR_Data(0);
            LHAData.Config[1]  = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 7:
        {
            LHAData.RawData[5] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 8:
        {
            LHAData.RawData[6] = LHA_WR_Data(LHAData.WRITE1);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        default:
        {
            LHAData.RawData[7] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            /* RTD1已有数据 */
            LHAData.RTDInit = 1;
            LHAData.LHAOut = 2;
            LHAData.LHA_Step = 2;
            break;
        }
    }
    
    /* 数据4次滤波 */
    if(LHAData.LHAOut > 0)
    {
        LHA7918_LB();
    }
    
    #else /* if (TempCtrl_WF48x || TempCtrl_WF72x) */
    
    switch(LHAData.LHA_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(LHAData.WRITE1);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 RTD1P */
        case 2:
        {
            /* 读取测量值 */
            LHAData.RawData[0] = LHA_WR_Data(0);
            /* 读取配置值 */
            LHAData.Config[0]  = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHAData.RawData[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHAData.RawData[2] = LHA_WR_Data(LHAData.WRITE2);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHAData.RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHAOut = 1;
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 RTD1N */
        case 6:
        {
            /* 读取测量值 */
            LHAData.RawData[4] = LHA_WR_Data(0);
            /* 读取配置值 */
            LHAData.Config[1]  = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 7:
        {
            LHAData.RawData[5] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 8:
        {
            LHAData.RawData[6] = LHA_WR_Data(LHAData.WRITE3);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 9:
        {
            LHAData.RawData[7] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHAOut = 2;
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 COLD */
        case 10:
        {
            /* 读取测量值 */
            LHAData.RawData[8] = LHA_WR_Data(0);
            /* 读取配置值 */
            LHAData.Config[2]  = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 11:
        {
            LHAData.RawData[9] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 12:
        {
            LHAData.RawData[10] = LHA_WR_Data(LHAData.WRITE1);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        default:
        {
            LHAData.RawData[11] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            /* RTD1 COLD 已有数据 */
            LHAData.RTDInit = 1;
            LHAData.LHAOut = 3;
            LHAData.LHA_Step = 2;
            break;
        }
    }
    
    /* 数据4次滤波 */
    if(LHAData.LHAOut > 0)
    {
        LHA7918_LB();
    }
    
    #endif
    
}

/************************************************************
*function		: ReadTC1TC2Data
*description	: Read the data of TC1 and TC2.
*On Entry	    : none
*On Exit		: none
************************************************************/
void ReadTC1TC2Data(void)
{
    switch(LHAData.LHA_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(LHAData.WRITE1);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 TC1 */
        case 2:
        {
            LHAData.RawData[0] = LHA_WR_Data(0);
            LHAData.Config[0]  = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHAData.RawData[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHAData.RawData[2] = LHA_WR_Data(LHAData.WRITE2);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHAData.RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHAOut = 1;
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 TC2 */
        case 6:
        {
            LHAData.RawData[4] = LHA_WR_Data(0);
            LHAData.Config[1]  = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 7:
        {
            LHAData.RawData[5] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 8:
        {
            LHAData.RawData[6] = LHA_WR_Data(LHAData.WRITE1);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        default:
        {
            LHAData.RawData[7] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            /* TC1 TC2已有数据 */
            LHAData.TCInit = 1;
            LHAData.LHAOut = 2;
            LHAData.LHA_Step = 2;
            break;
        }
    }
    
    /* 数据4次滤波 */
    if(LHAData.LHAOut > 0)
    {
        LHA7918_LB();
    }
    
}
/************************************************************
*function		: ReadTC3TC4Data
*description	: Read the data of TC3 and TC4.
*On Entry	    : none
*On Exit		: none
************************************************************/
void ReadTC3TC4Data(void)
{
    static uint8_t LHA_Step = 0;
    
    switch(LHA_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(LHAData.WRITE3);
            LHA_WR_Data(0);
            LHA_Step++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHA_Step++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 TC1 */
        case 2:
        {
            LHAData.RawData[8] = LHA_WR_Data(0);
            LHAData.Config[2]  = LHA_WR_Data(0);
            LHA_Step++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHAData.RawData[9] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHA_Step++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHAData.RawData[10] = LHA_WR_Data(LHAData.WRITE4);
            LHA_WR_Data(0);
            LHA_Step++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHAData.RawData[11] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHAOut = 3;
            LHA_Step++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 TC2 */
        case 6:
        {
            LHAData.RawData[12] = LHA_WR_Data(0);
            LHAData.Config[3]  = LHA_WR_Data(0);
            LHA_Step++;
            break;
        }
        /* 读 */
        case 7:
        {
            LHAData.RawData[13] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHA_Step++;
            break;
        }
        /* 写 */
        case 8:
        {
            LHAData.RawData[14] = LHA_WR_Data(LHAData.WRITE3);
            LHA_WR_Data(0);
            LHA_Step++;
            break;
        }
        /* 读 */
        default:
        {
            LHAData.RawData[15] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            /* TC3 TC4已有数据 */
            LHAData.TCInit = 1;
            LHAData.LHAOut = 4;
            LHA_Step = 2;
            break;
        }
    }
    
    /* 数据4次滤波 */
    if(LHAData.LHAOut > 0)
    {
        LHA7918_LB();
    }
}
/************************************************************
*function		: ReadRTD1RTD2Data
*description	: Read the data of RTD1 RTD2.
*On Entry	    : none
*On Exit		: none
************************************************************/
void ReadRTD1RTD2Data(void)
{
    switch(LHAData.LHA_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(LHAData.WRITE1);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 RTD1P */
        case 2:
        {
            /* 读取测量值 */
            LHAData.RawData[0] = LHA_WR_Data(0);
            /* 读取配置值 */
            LHAData.Config[0]  = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHAData.RawData[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 4:
        {
            /* 写入下次采集的配置值 */
            LHAData.RawData[2] = LHA_WR_Data(LHAData.WRITE2);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHAData.RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            /* 对 RawData[0] ~ RawData[3] 进行滤波 */
            LHAData.LHAOut = 1;
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 RTD1N */
        case 6:
        {
            /* 读取测量值 */
            LHAData.RawData[4] = LHA_WR_Data(0);
            /* 读取配置值 */
            LHAData.Config[1]  = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 7:
        {
            LHAData.RawData[5] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 8:
        {
            /* 写入下次采集的配置值 */
            LHAData.RawData[6] = LHA_WR_Data(LHAData.WRITE3);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 9:
        {
            LHAData.RawData[7] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            /* 对 RawData[4] ~ RawData[7] 进行滤波 */
            LHAData.LHAOut = 2;
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（3）-----------------------------*/
        /* 读 RTD2P */
        case 10:
        {
            /* 读取测量值 */
            LHAData.RawData[8] = LHA_WR_Data(0);
            /* 读取配置值 */
            LHAData.Config[2]  = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 11:
        {
            LHAData.RawData[9] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 12:
        {
            /* 写入下次采集的配置值 */
            LHAData.RawData[10] = LHA_WR_Data(LHAData.WRITE4);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 13:
        {
            LHAData.RawData[11] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            /* 对 RawData[8] ~ RawData[11] 进行滤波 */
            LHAData.LHAOut = 3;
            LHAData.LHA_Step++;
            break;
        }
        /*----------------------------采集（4）-----------------------------*/
        /* 读 RTD2N */
        case 14:
        {
            /* 读取测量值 */
            LHAData.RawData[12] = LHA_WR_Data(0);
            /* 读取配置值 */
            LHAData.Config[3]   = LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        case 15:
        {
            LHAData.RawData[13] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 写 */
        case 16:
        {
            /* 写入下次采集的配置值 */
            LHAData.RawData[14] = LHA_WR_Data(LHAData.WRITE1);
            LHA_WR_Data(0);
            LHAData.LHA_Step++;
            break;
        }
        /* 读 */
        default:
        {
            LHAData.RawData[15] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            /* RTD1 RTD2已有数据 */
            LHAData.RTDInit = 1;
            /* 对 RawData[12] ~ RawData[15] 进行滤波 */
            LHAData.LHAOut = 4;
            LHAData.LHA_Step = 2;
            break;
        }
    }
    
    /* 数据4次滤波 */
    if(LHAData.LHAOut > 0)
    {
        LHA7918_LB();
    }
    
}



/************************************************************
*function		: LHA7918_LB
*description	: Filter the data. （均值滤波）
*On Entry	    : none
*On Exit		: none
************************************************************/
void LHA7918_LB(void)
{
    static uint8_t LHA_LB_CNT = 4;
    uint8_t ui;
    uint8_t LHA_FSR,LHA_MUX;
    int16_t RegDataTemp = 0;
    int32_t RegDataSum  = 0;
    
    int32_t LHADataTemp = 0;
    
    
    for( ui = (LHA_LB_CNT*(LHAData.LHAOut-1)); ui < (LHA_LB_CNT*LHAData.LHAOut); ui++ )
    {
        RegDataTemp = (int16_t)(LHAData.RawData[ui]);
        RegDataSum += RegDataTemp;
    }
    
    /* 滤波后的原始数据 */
    LHAData.RawDataLB[LHAData.LHAOut-1] = RegDataSum / LHA_LB_CNT;
    CONVData.LHA_AINx_AINx = LHAData.RawDataLB[LHAData.LHAOut-1];
    
    /*-------------------------------------------------数据修正处理----------------------------------------------------*/
    
    /* 获取当前配置的量程 FSR */
    LHA_FSR = GetLHAFSR(LHAData.Config[LHAData.LHAOut-1]);
    
    /* 转换值扣除零点后进行温漂补偿 */
    LHADataTemp = (CONVData.LHA_AINx_AINx - LHA_ZERO_OFFSET(LHA_FSR)) * TcrCorrectFactor(LHA_FSR) / 32768;
    if(LHADataTemp > 32767)
        LHADataTemp = 32767;
    else if(LHADataTemp < -32768)
        LHADataTemp = -32768;
    
    CONVData.LHA_AINx_AINx_TCR = LHADataTemp;
    
    /* 转换值温漂补偿后进行精度修正 */
    LHADataTemp = CONVData.LHA_AINx_AINx_TCR * LHA7918_CAL(LHA_FSR) / 32768;
    if(LHADataTemp > 32767)
        LHADataTemp = 32767;
    else if(LHADataTemp < -32768)
        LHADataTemp = -32768;
    
    CONVData.LHA_AINx_AINx_ACC = LHADataTemp;
    
    
    /* 将修正后的数据赋值给 LHAData.AdcData[0] ~ LHAData.AdcData[3] */
    LHAData.AdcData[LHAData.LHAOut-1] = CONVData.LHA_AINx_AINx_ACC;
    
    /* 仅 LHAData.LHAOut == 1 时更新 AIN0_AIN1 或 AIN0_GND 的数据 */
    if(LHAData.LHAOut == 1)
    {
        /* 获取当前的多路复用器配置 */
        LHA_MUX = GetLHAMUX(LHAData.Config[LHAData.LHAOut-1]);
        
        /* AIN0_AIN1 数据更新 */
        if(LHA_MUX == 1)
        {
            CONVData.LHA_AIN0_AIN1     = CONVData.LHA_AINx_AINx;
            CONVData.LHA_AIN0_AIN1_TCR = CONVData.LHA_AINx_AINx_TCR;
            CONVData.LHA_AIN0_AIN1_ACC = CONVData.LHA_AINx_AINx_ACC;
        }
        /* AIN0_GND 数据更新 */
        else if(LHA_MUX == 3)
        {
            CONVData.LHA_AIN0_GND     = CONVData.LHA_AINx_AINx;
            CONVData.LHA_AIN0_GND_TCR = CONVData.LHA_AINx_AINx_TCR;
            CONVData.LHA_AIN0_GND_ACC = CONVData.LHA_AINx_AINx_ACC;
        }
    }
    
    /*----------------------------------------------------------------------------------------------------------------*/
    
    LHAData.LHAOut = 0;
    
}

/************************************************************
*function		: 查表平滑处理
*description	: 
*On Entry		: 
*On Exit		:  
************************************************************/
uint8_t CalcPoint(uint16_t left,uint16_t right,uint16_t num)
{
    return 10*(left - num)/(left - right);
}

/************************************************************
*function		: PostTableAddr  NegatTableAddr
*description	: 
*On Entry	    : LHAData.thermotype
*On Exit		: 数组的首地址
************************************************************/
/* 返回正分度表数组首地址 */
uint16_t* PostTableAddr()
{
    switch(LHAData.thermotype)
	{
		case 1: return (uint16_t*)k_type_p;
		case 2: return (uint16_t*)e_type_p;
		case 3: return (uint16_t*)j_type_p;
		case 4: return (uint16_t*)t_type_p;
		case 5: return (uint16_t*)n_type_p;
		case 6: return (uint16_t*)s_type_p;
		case 7: return (uint16_t*)r_type_p;
		case 8: return (uint16_t*)b_type_p;
     /* case 9: */
		case 10:return (uint16_t*)pt100_p;
		case 11:return (uint16_t*)ni120_p;
        
		default:return (uint16_t*)k_type_p;
	}
    
}

/* 返回负分度表数组首地址 */
uint16_t* NegatTableAddr()
{
	switch(LHAData.thermotype)
	{
		case 1:return (uint16_t*)k_type_n;
		case 2:return (uint16_t*)e_type_n;
		case 3:return (uint16_t*)j_type_n;
		case 4:return (uint16_t*)t_type_n;
		case 5:return (uint16_t*)n_type_n;
		case 6:return (uint16_t*)s_type_n;
		case 7:return (uint16_t*)r_type_n;
     /* case 8: */
     /* case 9: */
		case 10:return (uint16_t*)pt100_n;
		case 11:return (uint16_t*)ni120_n;
        
		default:return (uint16_t*)k_type_n;
	}
}

/************************************************************
*function		: PostTableLen  NegatTableLen
*description	: 
*On Entry	    : LHAData.thermotype
*On Exit		: 数组的长度
************************************************************/
/* 返回正分度表长度 */
uint16_t PostTableLen()
{
    return (arrPlenth[LHAData.thermotype] - 1);
}

/* 返回负分度表长度 */
uint16_t NegatTableLen()
{
    return (arrNlenth[LHAData.thermotype] - 1);
}

/************************************************************
*function		: LookupTableMethod
*description	: Use binary search to look up the table. （二分法）
*On Entry	    : 数组首地址，数组长度，待查数据
*On Exit		: 返回 (10*index + Point)
************************************************************/
uint16_t LookupTableMethod(uint16_t *table, uint16_t table_len, uint16_t CheckNum)
{
    /* 递增or递减判定标志位 */
    uint8_t order = 0;
    uint8_t point = 0;
    uint16_t mid = 0, low = 0;
    uint16_t high = table_len - 1;
    
    /* 判断数组是递增还是递减  0递增 1递减 */
    if(table[low] > table[high]) order = 1;
    
    /* 出界判断 */
    if(order == 0)
    {
        if(CheckNum > table[high]) return 10*high;
        else if(CheckNum < table[low]) return 0;
    }
    else /* if(order == 1) */
    {
        if(CheckNum < table[high]) return 10*high;
        else if(CheckNum > table[low]) return 0;
    }
    
    while(low<=high)
    {
        mid = (low + high)/2;
        
        if(table[mid] == CheckNum) break;
        
        /* 递增 */
        if(order == 0)
        {
            if(table[mid] > CheckNum)
            {
                high = mid - 1;
            }
            else
            {
                low  = mid + 1;
            }
        }
        /* 递减 */
        else /* if(order == 1) */
        {
            if(table[mid] < CheckNum)
            {
                high = mid - 1;
            }
            else
            {
                low  = mid + 1;
            }
        }
    }
    
    if(order == 0)
    {
        if(CheckNum < table[mid]) mid--;
    }
    else /* if(order == 1) */
    {
        if(CheckNum > table[mid]) mid--;
    }
    
    /* 平滑处理 */
    point = CalcPoint(table[mid],table[mid+1],CheckNum);
    
    return 10*mid + point;
    
}

/************************************************************
*function		: 
*description	: 查找热电偶的温度值
*On Entry	    : 
*On Exit		: 
************************************************************/


uint32_t NtcArray(uint16_t index)
{
	switch(ADCData.ntcPN)
	{
		case 0:return ntc_type_p[index];
		case 1:return ntc_type_n[index];
		default:return 0;
	}
}

int16_t CheckTableNTC(uint32_t CheckRes)
{
    uint16_t low = 0,high = 0,mid = 0;
    
    if(CheckRes > 13723)ADCData.ntcPN = 1;
    else ADCData.ntcPN = 0;
    
    if(!ADCData.ntcPN) high = 125;
    else high = 40;
    
    if(!ADCData.ntcPN)                  //出界判断
    {
        if(CheckRes < NtcArray(high)) return 9999;
    }
    else
    {
        if(CheckRes > NtcArray(high)) return -9999;
    }
    
    while(low<=high)
    {
        mid = (low + high)/2;
        if(NtcArray(mid) == CheckRes)break;
        if(!ADCData.ntcPN)      //正表
        {
            if(NtcArray(mid) > CheckRes) low = mid + 1;
            else high = mid - 1;
        }
        else                    //负表
        {
            if(NtcArray(mid) < CheckRes) low = mid + 1;
            else high = mid - 1;
        }
    }
    
    if(ADCData.ntcPN == 0 && CheckRes > NtcArray(mid)) mid--;            //正表
    else if(ADCData.ntcPN == 1 && CheckRes < NtcArray(mid)) mid--;       //负表
    
    if(!ADCData.ntcPN) return mid;
    else return -1*mid;
}
/************************************************************
*function		: LHA_Config_Set
*description	: 切换热电偶、热电阻 进行不同的配置 （放在菜单中更改参数之后）
*On Entry	: none
*On Exit		: none
************************************************************/
void LHA_Config_Set(void)
{
    LHAData.thermotype  = gParcode.Item.SensorType;
    LHAData.CascadeSwon = gParcode.Item.CascadeSwon;
    
	if(LHAData.thermotype < 9)
    {
        /* 选择热电偶模式 */
        Sensor_Mode_Select(TC_MODE);
        
        #if (TempCtrl_WF48x || TempCtrl_WF72x)
        
        LHAData.WRITE0 = TC1V2;
        LHAData.WRITE1 = TC1;
        LHAData.WRITE2 = LHACOLD;
        
        #else /* if (TempCtrl_WF96x || TempCtrl_WF49x || TempCtrl_WT03 || TempCtrl_WT07) */
        
        LHAData.WRITE0 = TC1V2;
        LHAData.WRITE1 = TC1;
        if(LHAData.CascadeSwon == 2) LHAData.WRITE2 = TC2;
        
        #endif

        LHAData.TC1MeasTemp = 0;
        LHAData.TC2MeasTemp = 0;
        LHAData.TCInit = 0;
        LHAData.TC_V2_Flg = 0;
        LHAData.LHA_Step = 0;
	}
    else
    {
        /* 选择热电阻模式 */
        Sensor_Mode_Select(RTD_MODE);
        
        #if (TempCtrl_WF48x || TempCtrl_WF72x)
        
        LHAData.WRITE1 = RTD1P;
        LHAData.WRITE2 = RTD1N;
        LHAData.WRITE3 = LHACOLD;
        
        #else /* if (TempCtrl_WF96x || TempCtrl_WF49x || TempCtrl_WT03 || TempCtrl_WT07) */
        
        LHAData.WRITE1 = RTD1P;
        LHAData.WRITE2 = RTD1N;
        if(LHAData.CascadeSwon == 2)
        {
            LHAData.WRITE3 = RTD2P;
            LHAData.WRITE4 = RTD2N;
        }
        
        #endif
        
        LHAData.RTD1MeasTemp = 0;
        LHAData.RTD2MeasTemp = 0;
        LHAData.RTDInit = 0;
        LHAData.LHA_Step = 2;
    }
    
    /* 写入默认值，防止第一次启动时 LHA_MISO_I 不置低电平 */
    LHA_WR_Data(TC1);
    LHA_WR_Data(0);
}
/************************************************************
*function		: CheckColdTemp
*description	: 查找冷端温度
*On Entry	    : none
*On Exit		: none
************************************************************/
uint16_t CheckColdTemp(uint16_t index)
{
    uint16_t temp = 0;
    
    temp = (-30 + index/10.0f - 1);
    
    return ( 10*temp + index%10 );
}

/************************************************************
*function		: CalcColdTemp
*description	: 计算冷端温度
*On Entry	    : none
*On Exit		: none
************************************************************/
void CalcColdTemp(void)
{
    #if (TempCtrl_WF48x || TempCtrl_WF72x)
    {
        uint16_t TableIndex = 0;
        uint16_t ColdAdcData = 0;
        
        if((LHAData.thermotype < 9 && LHAData.TCInit == 1) || (LHAData.thermotype > 9 && LHAData.RTDInit == 1))
        {
            if(LHAData.thermotype < 9)
            {
                ColdAdcData = LHAData.AdcData[1];
            }
            else
            {
                ColdAdcData = LHAData.AdcData[2];
            }
            
            TableIndex = LookupTableMethod((uint16_t*)WF48WF72_lha, 121, ColdAdcData);
            
            ADCData.ColdMeasTemp = CheckColdTemp(TableIndex)/10.0f;
        }
    }
    #elif (TempCtrl_WF96x || TempCtrl_WF49x)
    {
        uint16_t TableIndex = 0;
        
        if(ADCData.RefDataLB == 0)  ADCData.RefDataLB = 2048;
        
        ADCData.CurrentColdVol = 2500 * ADCData.ColdDataLB / ADCData.RefDataLB;
        
        TableIndex = LookupTableMethod((uint16_t*)WF49_WF96_vout, 121, 10*ADCData.CurrentColdVol);
        
        ADCData.ColdMeasTemp = CheckColdTemp(TableIndex)/10.0f;
    }
    #elif (TempCtrl_WT03 || TempCtrl_WT07)
    {
        uint16_t TableIndex = 0;
        
        if(ADCData.RefDataLB == 0)  ADCData.RefDataLB = 3103;
        
        ADCData.CurrentColdVol = 2500 * ADCData.ColdDataLB / ADCData.RefDataLB;
        
        TableIndex = LookupTableMethod((uint16_t*)WT3_WT7_vout, 121, 10*ADCData.CurrentColdVol);
        
        ADCData.ColdMeasTemp = CheckColdTemp(TableIndex)/10.0f;
    }
    #endif
    
}
/************************************************************
*function		: CalcNtcTemp
*description	: 计算NTC温度
*On Entry	    : none
*On Exit		: none
************************************************************/
void CalcNtcTemp()
{
    /* 公式 R_ntc = (5000*ADC_max)/ADC_out - 5000 */
    
    if(ADCData.TDataLB == 0)  ADCData.TDataLB = 2048;
    
    ADCData.Rntc = 5000 * 4095 / ADCData.TDataLB - 5000;
    
	/* 查表得到NTC温度 */
    
	ADCData.NTCMeasTemp = CheckTableNTC(ADCData.Rntc);
    
}

/************************************************************
*function		: CalcTempValue
*description	: 计算并更新 T1 T2 的温度值（放大十倍）
*On Entry	    : none
*On Exit		: none
************************************************************/
void CalcSensorTemp(void)
{
    if(LHAData.thermotype < 9 && LHAData.TCInit == 1)
    {
        int16_t TCxGetTemp = 0;
        
        /* 计算热电偶测量电压 LHAData.CalcVolt[x]（放大1000倍） */
        TC_Panel_Calc();
        
        TCxGetTemp = (LHAData.CalcVolt[0]>0) ? \
                      LookupTableMethod( PostTableAddr(), PostTableLen(), LHAData.CalcVolt[0]) + 10*ADCData.ColdMeasTemp : \
                     -LookupTableMethod(NegatTableAddr(),NegatTableLen(),-LHAData.CalcVolt[0]) + 10*ADCData.ColdMeasTemp ;
        
        /* B型热电偶特殊处理 */
        if(LHAData.thermotype == 8)
        {
            TCxGetTemp += 500;
        }
        
        LHAData.TC1MeasTemp = TCxGetTemp;
        
        if(LHAData.CascadeSwon == 2)
        {
            TCxGetTemp = (LHAData.CalcVolt[1]>0) ? \
                          LookupTableMethod( PostTableAddr(), PostTableLen(), LHAData.CalcVolt[1]) + 10*ADCData.ColdMeasTemp : \
                         -LookupTableMethod(NegatTableAddr(),NegatTableLen(),-LHAData.CalcVolt[1]) + 10*ADCData.ColdMeasTemp ;
            
            /* B型热电偶特殊处理 */
            if(LHAData.thermotype == 8)
            {
                TCxGetTemp += 500;
            }
            
            LHAData.TC2MeasTemp = TCxGetTemp;
        }
        else
        {
            LHAData.TC2MeasTemp = 0;
        }
    }
    else if(LHAData.thermotype > 9 && LHAData.RTDInit == 1)
    {
        /* 计算热电阻的阻值 LHAData.RTDxValue（未放大） */
        RTD_Panel_Calc();
        
        LHAData.RTD1MeasTemp = (LHAData.RTD1Value>100) ? \
                                LookupTableMethod( PostTableAddr(), PostTableLen(),100*LHAData.RTD1Value) : \
                               -LookupTableMethod(NegatTableAddr(),NegatTableLen(),100*LHAData.RTD1Value) ;
        
        if(LHAData.CascadeSwon == 2)
        {
            LHAData.RTD2MeasTemp = (LHAData.RTD2Value>100) ? \
                                    LookupTableMethod( PostTableAddr(), PostTableLen(),100*LHAData.RTD2Value) : \
                                   -LookupTableMethod(NegatTableAddr(),NegatTableLen(),100*LHAData.RTD2Value) ;
        }
        else
        {
            LHAData.RTD2MeasTemp = 0;
        }
    }
}

/************************************************************
*function		: CalcTempValue
*description	: 计算相关温度数据
*On Entry	    : none
*On Exit		: none
************************************************************/
void CalcTempValue(void)
{
    if(LHAData.LHAInitTmr >= 2)
    {
        /* 计算冷端温度 */
        CalcColdTemp();
        
        /* 计算NTC的测量温度 */
        CalcNtcTemp();
        
        /* 计算传感器的测量温度 */
        CalcSensorTemp();
    }
}

/************************************************************
*function		: T1TempValue   T2TempValue
*description	: 返回T1 T2的温度值（放大十倍）
*On Entry	: none
*On Exit		: none
************************************************************/
int16_t T1TempValue(void)
{
    if(LHAData.thermotype > 9)
        return LHAData.RTD1MeasTemp;
    else
        return LHAData.TC1MeasTemp;
}
int16_t T2TempValue(void)
{
    if(LHAData.thermotype > 9)
        return LHAData.RTD2MeasTemp;
    else
        return LHAData.TC2MeasTemp;
}
/************************************************************
*function		: TC_Panel_Calc  RTD_Panel_Calc
*description	: 获取热电偶测量电压    计算热电阻阻值
*On Entry	: none
*On Exit		: none
************************************************************/
void TC_Panel_Calc(void)
{
    LHAData.CalcVolt[0] = LHAData.AdcData[0] * 1000 * LHA_FSR_64;             //Vreg放大1000倍
    if(LHAData.CascadeSwon == 2) LHAData.CalcVolt[1] = LHAData.AdcData[1] * 1000 * LHA_FSR_64;
}
void RTD_Panel_Calc(void)
{
    LHAData.CalcVolt[0] = LHAData.AdcData[0] * 1000 * LHA_FSR_64;             //Vreg放大1000倍
    LHAData.CalcVolt[1] = LHAData.AdcData[1] * 1000 * LHA_FSR_64;
    
    if(LHAData.CascadeSwon == 2)
    {
        LHAData.CalcVolt[2] = LHAData.AdcData[2] * 1000 * LHA_FSR_64;
        LHAData.CalcVolt[3] = LHAData.AdcData[3] * 1000 * LHA_FSR_64;
    }
    
    if(LHAData.CalcVolt[0] < 60000)
        LHAData.RTD1Value = (LHAData.CalcVolt[0] - 2*LHAData.CalcVolt[1])*(CALData.Res_ref/1000) / (CALData.V_ref - LHAData.AdcData[0]*LHA_FSR_64);
    
    if(LHAData.CascadeSwon == 2)
    {
        if(LHAData.CalcVolt[2] < 60000)
            LHAData.RTD2Value = (LHAData.CalcVolt[2] - 2*LHAData.CalcVolt[3])*(CALData.Res_ref/1000) / (CALData.V_ref - LHAData.AdcData[2]*LHA_FSR_64);
    }
}
/************************************************************
*function		: ADCPanelUpdate
*description	: LHA数据读取  MCU数据读取
*On Entry	: none
*On Exit		: none
************************************************************/
void ADCPanelUpdate()
{
    if(LHAData.LHAInitTmr >= 2)
    {
        LHA7918_Read();
    }
    
    MCUADC_Read();
}
/************************************************************
*function		: MCUADC_Read
*description	: MCU ADC读取
*On Entry	: none
*On Exit		: none
************************************************************/
void MCUADC_Read(void)
{
    #if(TempCtrl_WF48x || TempCtrl_WF72x)
    
    ADCData.TDataSum    += ADC_GetResult(16);
    
    #else /* if (TempCtrl_WF96x || TempCtrl_WF49x || TempCtrl_WT03 || TempCtrl_WT07) */
    
    ADCData.RefDataSum  += ADC_GetResult(8);
    ADCData.TDataSum    += ADC_GetResult(16);
    ADCData.ColdDataSum += ADC_GetResult(17);
    
    #endif
    
    ADCData.LB_Count ++;
    
    /* ADC两秒滤波 */
    if(ADCData.LB_Count >= 200)
    {
        MCUADC_LB();
        ADCData.LB_Count = 0;
    }
}
/************************************************************
*function		: MCUADC_LB
*description	: MCU ADC原始数据滤波 
*On Entry	: none
*On Exit		: none
************************************************************/
void MCUADC_LB(void)
{
    ADCData.RefDataLB  = ADCData.RefDataSum /ADCData.LB_Count;
    ADCData.TDataLB    = ADCData.TDataSum   /ADCData.LB_Count;
    ADCData.ColdDataLB = ADCData.ColdDataSum/ADCData.LB_Count;
    
    ADCData.RefDataSum  = 0;
    ADCData.TDataSum    = 0;
    ADCData.ColdDataSum = 0;
}
/************************************************************
*function		: GetLHAFSR
*description	: 返回当前配置值量程
*On Entry	: none
*On Exit		: none
************************************************************/
uint8_t GetLHAFSR(uint16_t LHA_CONFIG)
{
    uint8_t LHA_PGA;
    
    LHA_PGA = (LHA_CONFIG>>9)&0x07;
    
    if(LHA_PGA == 6)      return 1;      /* 110:FSR = ±0.064V */
    else if(LHA_PGA == 3) return 2;      /* 011:FSR = ±1.024V */
    else if(LHA_PGA == 1) return 3;      /* 001:FSR = ±4.096V */
    
    return 1;
}

uint8_t GetLHAMUX(uint16_t LHA_CONFIG)
{
    uint8_t LHA_MUX;
    
    LHA_MUX = (LHA_CONFIG>>12)&0x07;
    
    if(LHA_MUX == 0)      return 1;      /* 000:AIN0_AIN1 */
    else if(LHA_MUX == 3) return 2;      /* 011:AIN2_AIN3 */
    else if(LHA_MUX == 4) return 3;      /* 100:AIN0_GND  */
    else                  return 0;
}

/************************************************************
*function		: 
*description	: 
*On Entry	: none
*On Exit		: none
************************************************************/
int8_t LHA_ZERO_OFFSET(uint8_t LHA_PGA)
{
    switch(LHA_PGA)
    {
        case 1 : return CALData.LHA7918_ZERO_OFFSET1;
        case 2 : return CALData.LHA7918_ZERO_OFFSET2;
        default: return CALData.LHA7918_ZERO_OFFSET3;
    }
}
uint16_t LHA7918_CAL(uint8_t LHA_PGA)
{
    switch(LHA_PGA)
    {
        case 1 : return CALData.LHA7918_CAL1;
        case 2 : return CALData.LHA7918_CAL2;
        default: return CALData.LHA7918_CAL3;
    }
}
/************************************************************
*function		: TcrCorrectFactor
*description	: 返回温漂修正系数
*On Entry	: none
*On Exit		: none
************************************************************/
uint16_t TcrCorrectFactor(uint8_t LHA_PGA)
{
    const int16_t cold_temp[6] = {-325, 0, 200, 400, 600, 800};
    
    uint8_t ui;
    uint16_t factor_interval;
    float cold_temp_ratio;
    
    
    /* 出界判断 */
    if(10*ADCData.ColdMeasTemp >= cold_temp[5])
    {
        return tcr_array[LHA_PGA-1][5];
    }
    else if(10*ADCData.ColdMeasTemp <= cold_temp[0])
    {
        return tcr_array[LHA_PGA-1][0];
    }
    
    for(ui = 0; ui < 6; ui++)
    {
        if(10*ADCData.ColdMeasTemp>=cold_temp[ui] && 10*ADCData.ColdMeasTemp<=cold_temp[ui+1])
        {
            cold_temp_ratio = (10*ADCData.ColdMeasTemp - cold_temp[ui])/(cold_temp[ui+1] - cold_temp[ui]);
            
            factor_interval = tcr_array[LHA_PGA-1][ui+1] - tcr_array[LHA_PGA-1][ui];
            
            return (cold_temp_ratio * factor_interval + tcr_array[LHA_PGA-1][ui]);
        }
    }
    
    return 32850;
}
/************************************************************
*function		: TempErrorWarn
*description	: 温度异常报警
*On Entry	: none
*On Exit		: none
************************************************************/
void TempErrorWarn(void)
{
    if((LHAData.thermotype < 9 && LHAData.CalcVolt[0] > 63970)|| \
       (LHAData.thermotype > 9 && LHAData.CalcVolt[0] > 63970))
        SetErrorCode(6);    //ERROR 5
    
    if((LHAData.thermotype < 9 && LHAData.Read_TC1_V2 < 0x7FEF && LHAData.TC_V2_Flg >= 1)|| \
       (LHAData.thermotype > 9 && LHAData.CalcVolt[0] <= 2*LHAData.CalcVolt[1]))
        SetErrorCode(12);   //ERROR 11
    
    if(ADCData.NTCMeasTemp >= 900)
        SetErrorCode(15);   //ERROR 14
    
    
    
    ///---------------T2_ERROR----------------///
#if 0
    
    if(LHAData.CascadeSwon == 2)
    {
        if((LHAData.thermotype < 9 && LHAData.Data2 > 0x7FF0 && LHAData.Data2PN == 0)|| \
           (LHAData.thermotype > 9 && LHAData.Data3 > 0x7FF0 && LHAData.Data3PN == 0))
            SetErrorCode(6);    //ERROR 5
        
        if((LHAData.thermotype < 9 && LHAData.Read_TC2_V2 < 0x7FEF && LHAData.TC_V2_Flag == 2)|| \
           (LHAData.thermotype > 9 && LHAData.Data3 <= 2*LHAData.Data4))
            SetErrorCode(12);   //ERROR 11
        
    }
#endif
    
}

//uint16_t MAF_AddData(uint16_t new_value)
//{
//    static uint8_t count = 0;
//    static uint8_t index = 0;
//    static uint32_t sum = 0;
//    static uint16_t out_value = 0;
//    static uint16_t buffer[WINDOW_SIZE] = {};
//    
//    /* 初始阶段，未填满 WINDOW_SIZE */
//    if(count < WINDOW_SIZE)
//    {
//        sum += new_value;
//        buffer[index] = new_value;
//        index = (index + 1)%(WINDOW_SIZE);
//        count++;
//        out_value = (sum + count/2)/count;
//        
//        return out_value;
//    }
//    /* 稳定阶段 */
//    sum -= buffer[index];               //移除旧数据
//    sum += new_value;                   //添加新数据
//    buffer[index] = new_value;          //更新缓冲区
//    index = (index + 1)%WINDOW_SIZE;
//    out_value = (sum + WINDOW_SIZE/2)/WINDOW_SIZE;
//    
//    return out_value;
//}


