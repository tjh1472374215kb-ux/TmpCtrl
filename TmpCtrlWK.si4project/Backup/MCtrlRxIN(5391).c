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
uint16_t arrPlenth[] = {0,1301,801,1101,401,1301,1701,1701,1751, 0,   601,   301};
uint16_t arrNlenth[] = {0, 201,201, 201,201, 201,   0,   0,   0, 0,   201,    81};



#include "MCtrlRxTab.c"

tLHAData LHAData;
tADCData ADCData;
tCALData CALData;
tCONVData CONVData;

tLHAxPanel LHA1Panel;
tLHAxPanel LHA2Panel;


uint8_t GetLHAFSR(uint16_t LHA_CONFIG);
uint8_t GetLHAMUX(uint16_t LHA_CONFIG);
uint16_t TcrCorrectFactor(uint8_t LHA_PGA);
int8_t LHA_ZERO_OFFSET(uint8_t LHA_PGA);
uint16_t LHA7918_CAL(uint8_t LHA_PGA);

void SetWFxxMode(uint8_t mode);


void LHA7918_Init(void)
{
    /*--------------------标定参数初始化--------------------*/
//    CALData.Item.cold_temp_offset = 0;
//    CALData.Item.LHA7918_ZERO_OFFSET1 = 0;
//    CALData.Item.LHA7918_ZERO_OFFSET2 = 0;
//    CALData.Item.LHA7918_ZERO_OFFSET3 = 0;
//    CALData.Item.LHA7918_CAL1 = 32768;
//    CALData.Item.LHA7918_CAL2 = 32768;
//    CALData.Item.LHA7918_CAL3 = 32768;
//    CALData.Item.V_ref = 3318;
//    CALData.Item.Res_ref = 24000;
//    CALData.Item.MCU_Vref = 2495;
    /*----------------------------------------------------*/
    
    #if (TempCtrl_WK02 || TempCtrl_WK04)
    {
        LHAData.ControlMode = gParcode1.Item.ControlMode;        //控制模式更新
        
        LHA1Panel.Thermotype[0] = gParcode1.Item.SensorType;     //通道1
        
        #if (TempCtrl_WK02)
        LHA1Panel.Thermotype[1] = (LHAData.ControlMode > 2) ? LHA1Panel.Thermotype[0] : gParcode2.Item.SensorType;   //通道2
        #else
        LHA1Panel.Thermotype[1] = (LHAData.ControlMode > 3) ? LHA1Panel.Thermotype[0] : gParcode2.Item.SensorType;   //通道2
        #endif
        
        LHA2Panel.Thermotype[0] = gParcode3.Item.SensorType;     //通道3
        
        LHA2Panel.Thermotype[1] = (LHAData.ControlMode > 5) ? LHA2Panel.Thermotype[0] : gParcode4.Item.SensorType;   //通道4
        
        LHA1Panel.LB_Flg  = 0;
        LHA1Panel.RW_Step = 0;
        LHA1Panel.LHAxInit = 0;
        LHA1Panel.TCxV2Step = 0;
        LHA1Panel.TxMeasTemp[0] = 0;
        LHA1Panel.TxMeasTemp[1] = 0;
        
        LHA2Panel.LB_Flg  = 0;
        LHA2Panel.RW_Step = 0;
        LHA2Panel.LHAxInit = 0;
        LHA2Panel.TCxV2Step = 0;
        LHA2Panel.TxMeasTemp[0] = 0;
        LHA2Panel.TxMeasTemp[1] = 0;
        
    }
    #else   /* WFxx */
    {
        LHA1Panel.Thermotype[0] = gParcode.Item.SensorType;
        LHA1Panel.CascadeSwon = gParcode.Item.CascadeSwon;
        LHA1Panel.Thermotype[1] = LHA1Panel.Thermotype[0];      //副控传感器只会与主控传感器一致
        
        LHA1Panel.LB_Flg  = 0;
        LHA1Panel.RW_Step = 0;
        LHA1Panel.LHAxInit = 0;
        LHA1Panel.TCxV2Step = 0;
        LHA1Panel.TxMeasTemp[0] = 0;
        LHA1Panel.TxMeasTemp[1] = 0;
    }
    #endif
    
    SetModeSelect();        //WFxx and WKxx 的模式选择
    
    Write_LHA_Default();    //将LHA写入默认值
    
    ADC_Start();            //使能ADC启动转换
}

void Write_LHA_Default(void)
{
    #if (TempCtrl_WK02 || TempCtrl_WK04)
    
    /* 写入默认值，防止第一次启动时 LHA_MISO_I 不置低电平 */
    LHA_CS2_L;
    LHA_CS1_H;
    
    LHA_WR_Data(TC1);
    LHA_WR_Data(0);
    
    LHA_CS1_L;
    LHA_CS2_H;
    
    LHA_WR_Data(TC1);
    LHA_WR_Data(0);
    
    LHAData.CS_Flg = 1;
    
    #else
    
    /* 写入默认值，防止第一次启动时 LHA_MISO_I 不置低电平 */
    LHA_WR_Data(TC1);
    LHA_WR_Data(0);
    
    #endif
}


void LHA7918_Read(void)
{
    if(!LHA_MISO_I)
    {
        #if (TempCtrl_WK02 || TempCtrl_WK04)
        {
            //LHAData.ControlMode = gParcode.Item.ControlMode;        //放在初始化及更在菜单中
            
//            LHAData.ControlMode = 1;
            
            ReadWKxxData();
            
        }
        #else //if (TempCtrl_WFxx)
        {
            ReadWFxxData();
        }
        #endif
    }
}

void SetModeSelect(void)
{
    #if(TempCtrl_WK02 || TempCtrl_WK04)
    
    (LHA1Panel.Thermotype[0] < 9) ? LHA_SET1_H : LHA_SET1_L;
    (LHA1Panel.Thermotype[1] < 9) ? LHA_SET2_H : LHA_SET2_L;
    (LHA2Panel.Thermotype[0] < 9) ? LHA_SET3_H : LHA_SET3_L;
    (LHA2Panel.Thermotype[1] < 9) ? LHA_SET4_H : LHA_SET4_L;
    
    #else
    
    (LHA1Panel.Thermotype[0] < 9) ? SetWFxxMode(TC_MODE) : SetWFxxMode(RTD_MODE);
    
    #endif
}

void ReadWFxxData(void)
{
    CheckWFxxControlMode();
    
    if(LHA1Panel.Thermotype[0] < 9 && LHA1Panel.TCxV2Step < 5)
        ReadTCxV2(&LHA1Panel);
    else
        Read_LHA1_Data();
}

void ReadWKxxData(void)
{
    /* 根据控制模式确定编码 */
    CheckWKxxControlMode();
    
    #if(TempCtrl_WK02)
    
    Read_LHA1_Data();
    
    #elif(TempCtrl_WK04)
    
    (LHAData.ControlMode == 3) ? Read_LHA1_Data() : Read_LHA1_LHA2_Data();
    
    #endif
}

void CalcWFxxData(void)
{
    CalcLHAxSensorTemp(&LHA1Panel);
}

void CalcWKxxData(void)
{
    #if(TempCtrl_WK02)
    
    CalcLHAxSensorTemp(&LHA1Panel);
    
    #elif(TempCtrl_WK04)
    
    if(LHAData.ControlMode == 3)
    {
        CalcLHAxSensorTemp(&LHA1Panel);
    }
    else
    {
        CalcLHAxSensorTemp(&LHA1Panel);
        CalcLHAxSensorTemp(&LHA2Panel);
    }
    
    #endif
    
}

void *ReadTempDataFunc[]=
{
	(void *)ReadTCxData,
	(void *)ReadRTDxData,
    (void *)ReadTCxTCxData,
    (void *)ReadTCxRTDxData,
    (void *)ReadRTDxTCxData,
    (void *)ReadRTDxRTDxData,
    (void *)ReadTCxCOLDxData,
    (void *)ReadRTDxCOLDxData
};

void Read_LHA1_Data(void)
{
    if((LHA1Panel.Thermotype[0] < 9 || LHA1Panel.Thermotype[1] < 9 )&& LHA1Panel.TCxV2Step < 5)
    {
        ReadTCxV2(&LHA1Panel);
    }
    else
    {
        ((void(*)(tLHAxPanel*))(ReadTempDataFunc[LHA1Panel.LHACode]))(&LHA1Panel);
    }
}

void Read_LHA1_LHA2_Data(void)
{
    if(LHAData.CS_Flg == 1)
    {
        if((LHA1Panel.Thermotype[0] < 9 || LHA1Panel.Thermotype[1] < 9 )&& LHA1Panel.TCxV2Step < 5)
        {
            ReadTCxV2(&LHA1Panel);
        }
        else
        {
            ((void(*)(tLHAxPanel*))(ReadTempDataFunc[LHA1Panel.LHACode]))(&LHA1Panel);
        }
        
        LHA_CS1_H;
        LHA_CS2_L;
        LHAData.CS_Flg = 2;
    }
    else if(LHAData.CS_Flg == 2)
    {
        if((LHA2Panel.Thermotype[0] < 9 || LHA2Panel.Thermotype[1] < 9 )&& LHA2Panel.TCxV2Step < 5)
        {
            ReadTCxV2(&LHA2Panel);
        }
        else
        {
            ((void(*)(tLHAxPanel*))(ReadTempDataFunc[LHA2Panel.LHACode]))(&LHA2Panel);
        }
        
        LHA_CS1_L;
        LHA_CS2_H;
        LHAData.CS_Flg = 1;
    }
    
    
}

/************************************************************
*function		: ReadTCxV2
*description	: Read V2 of TC1 or TC2.
*On Entry	    : none
*On Exit		: none
************************************************************/
void ReadTCxV2(tLHAxPanel* LHA)
{
    switch(LHA->TCxV2Step)
    {
        /* 配置LHA读取TCx的V2数据 */
        case 0:
        {
            LHA_WR_Data(TC1V2);
            LHA_WR_Data(0);
            LHA->TCxV2Step++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHA->TCxV2Step++;
            break;
        }
        case 2:
        {
            LHA->TCxV2Adc[0] = LHA_WR_Data(TC2V2);
            LHA_WR_Data(0);
            LHA->TCxV2Step++;
            break;
        }
        case 3:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHA->TCxV2Step++;
            break;
        }
        case 4:
        {
            LHA->TCxV2Adc[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            LHA->TCxV2Step++;
            break;
        }
    }
}

uint8_t GetLHACode(uint8_t *thermotype, uint8_t count)
{
    if(count == 1)
    {
        #if (TempCtrl_WF48x || TempCtrl_WF72x)
        
        return ( thermotype[0]<9 ? 6 : 7);      //LHA有测量冷端温度
        
        #else
        
        return ( thermotype[0]<9 ? 0 : 1);
        
        #endif
    }
    else
    {
        if(thermotype[0] < 9)
        {
            return ( thermotype[1]<9 ? 2 : 3);
        }
        else
        {
            return ( thermotype[1]<9 ? 4 : 5);
        }
    }
}
void CheckWFxxControlMode(void)
{
    #if (TempCtrl_WF48x || TempCtrl_WF72x)
    
    LHA1Panel.LHACode = GetLHACode(LHA1Panel.Thermotype,1);
    
    #elif (TempCtrl_WF96x || TempCtrl_WF49x || TempCtrl_WT03 || TempCtrl_WT07)
    
    LHA1Panel.LHACode = (LHA1Panel.CascadeSwon == 2) ? GetLHACode(LHA1Panel.Thermotype,2) : GetLHACode(LHA1Panel.Thermotype,1);
    
    #endif
}
void CheckWKxxControlMode(void)
{
    #if(TempCtrl_WK02)
    
    switch(LHAData.ControlMode)
    {
        case 1: LHA1Panel.LHACode = GetLHACode(LHA1Panel.Thermotype,2); break;  /* WK02双路温度控制 */
        case 2: LHA1Panel.LHACode = GetLHACode(LHA1Panel.Thermotype,1); break;  /* WK02单路温度控制 */
        case 3: LHA1Panel.LHACode = GetLHACode(LHA1Panel.Thermotype,2); break;  /* WK02单路串级温度控制 */
    }
    
    #elif(TempCtrl_WK04)
    
    switch(LHAData.ControlMode)
    {
        /*************************************WK04四路温度控制******************************************/
        case 1:
        {
            LHA1Panel.LHACode = GetLHACode(LHA1Panel.Thermotype,2);
            LHA2Panel.LHACode = GetLHACode(LHA2Panel.Thermotype,2);
            break;
        }
        /*************************************WK04三路温度控制******************************************/
        case 2:
        {
            LHA1Panel.LHACode = GetLHACode(LHA1Panel.Thermotype,2);
            LHA2Panel.LHACode = GetLHACode(LHA2Panel.Thermotype,1);
            break;
        }
        /*************************************WK04双路温度控制******************************************/
        case 3:
        {
            LHA1Panel.LHACode = GetLHACode(LHA1Panel.Thermotype,2);
            break;
        }
        /***********************************WK04单路串级+双路温度控制************************************/
        case 4:
        {
            LHA1Panel.LHACode = GetLHACode(LHA1Panel.Thermotype,2);
            LHA2Panel.LHACode = GetLHACode(LHA2Panel.Thermotype,2);
            break;
        }
        /***********************************WK04单路串级+单路温度控制************************************/
        case 5:
        {
            LHA1Panel.LHACode = GetLHACode(LHA1Panel.Thermotype,2);
            LHA2Panel.LHACode = GetLHACode(LHA2Panel.Thermotype,1);
            break;
        }
        /*************************************WK04双路串级温度控制***************************************/
        case 6:
        {
            LHA1Panel.LHACode = GetLHACode(LHA1Panel.Thermotype,2);
            LHA2Panel.LHACode = GetLHACode(LHA2Panel.Thermotype,2);
            break;
        }
    }
    
    #endif
}


void ReadTCxData(tLHAxPanel* LHA)
{
    switch(LHA->RW_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(TC1);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 */
        case 2:
        {
            LHA->RawData[0] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHA->RawData[1] = LHA_WR_Data(0);
            LHAData.Config[0] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHA->RawData[2] = LHA_WR_Data(TC1);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHA->RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 1;
            LHA->LHAxInit = 1;
            (LHA->RW_Step) = 2;
            break;
        }
    }
    /* 数据4次滤波 */
    if(LHA->LB_Flg > 0)
    {
        LHAxDataFLT(LHA);
    }
}
void ReadRTDxData(tLHAxPanel* LHA)
{
    switch(LHA->RW_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(RTD1P);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 */
        case 2:
        {
            /* 读取测量值 */
            LHA->RawData[0] = LHA_WR_Data(0);
            LHAData.Config[0] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHA->RawData[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHA->RawData[2] = LHA_WR_Data(RTD1N);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHA->RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 1;
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 */
        case 6:
        {
            LHA->RawData[4] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 7:
        {
            LHA->RawData[5] = LHA_WR_Data(0);
            LHAData.Config[1] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 8:
        {
            LHA->RawData[6] = LHA_WR_Data(RTD1P);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 9:
        {
            LHA->RawData[7] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 2;
            LHA->LHAxInit = 1;
            (LHA->RW_Step) = 2;
            break;
        }
    }
    /* 数据4次滤波 */
    if(LHA->LB_Flg > 0)
    {
        LHAxDataFLT(LHA);
    }
}
/************************************************************
*function		: ReadTCxTCxData
*description	: Read the data of TC1 or TC2.
*On Entry	    : tLHAxPanel* LHA
*On Exit		: none
************************************************************/
void ReadTCxTCxData(tLHAxPanel* LHA)
{   
    switch(LHA->RW_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(TC1);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 */
        case 2:
        {
            /* 读取测量值 */
            LHA->RawData[0] = LHA_WR_Data(0);
            LHAData.Config[0] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHA->RawData[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHA->RawData[2] = LHA_WR_Data(TC2);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHA->RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 1;
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 */
        case 6:
        {
            LHA->RawData[4] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 7:
        {
            LHA->RawData[5] = LHA_WR_Data(0);
            LHAData.Config[1] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 8:
        {
            LHA->RawData[6] = LHA_WR_Data(TC1);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 9:
        {
            LHA->RawData[7] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 2;
            LHA->LHAxInit = 1;
            (LHA->RW_Step) = 2;
            break;
        }
    }
    /* 数据4次滤波 */
    if(LHA->LB_Flg > 0)
    {
        LHAxDataFLT(LHA);
    }
}
void ReadTCxRTDxData(tLHAxPanel* LHA)
{
    switch(LHA->RW_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(TC1);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 */
        case 2:
        {
            /* 读取测量值 */
            LHA->RawData[0] = LHA_WR_Data(0);
            LHAData.Config[0] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHA->RawData[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHA->RawData[2] = LHA_WR_Data(RTD2P);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHA->RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 1;
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 */
        case 6:
        {
            /* 读取测量值 */
            LHA->RawData[4] = LHA_WR_Data(0);
            LHAData.Config[1] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 7:
        {
            LHA->RawData[5] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 8:
        {
            LHA->RawData[6] = LHA_WR_Data(RTD2N);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 9:
        {
            LHA->RawData[7] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 2;
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（3）-----------------------------*/
        /* 读 */
        case 10:
        {
            LHA->RawData[8] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 11:
        {
            LHA->RawData[9] = LHA_WR_Data(0);
            LHAData.Config[2] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 12:
        {
            LHA->RawData[10] = LHA_WR_Data(TC1);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 13:
        {
            LHA->RawData[11] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 3;
            LHA->LHAxInit = 1;
            (LHA->RW_Step) = 2;
            break;
        }
    }
    /* 数据4次滤波 */
    if(LHA->LB_Flg > 0)
    {
        LHAxDataFLT(LHA);
    }
}
void ReadRTDxTCxData(tLHAxPanel* LHA)
{
    switch(LHA->RW_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(RTD1P);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 */
        case 2:
        {
            /* 读取测量值 */
            LHA->RawData[0] = LHA_WR_Data(0);
            LHAData.Config[0] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHA->RawData[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHA->RawData[2] = LHA_WR_Data(RTD1N);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHA->RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 1;
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 */
        case 6:
        {
            /* 读取测量值 */
            LHA->RawData[4] = LHA_WR_Data(0);
            LHAData.Config[1] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 7:
        {
            LHA->RawData[5] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 8:
        {
            LHA->RawData[6] = LHA_WR_Data(TC2);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 9:
        {
            LHA->RawData[7] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 2;
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（3）-----------------------------*/
        /* 读 */
        case 10:
        {
            LHA->RawData[8] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 11:
        {
            LHA->RawData[9] = LHA_WR_Data(0);
            LHAData.Config[2] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 12:
        {
            LHA->RawData[10] = LHA_WR_Data(RTD1P);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 13:
        {
            LHA->RawData[11] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 3;
            LHA->LHAxInit = 1;
            (LHA->RW_Step) = 2;
            break;
        }
    }
    /* 数据4次滤波 */
    if(LHA->LB_Flg > 0)
    {
        LHAxDataFLT(LHA);
    }
}
void ReadRTDxRTDxData(tLHAxPanel* LHA)
{
    switch(LHA->RW_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(RTD1P);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 */
        case 2:
        {
            /* 读取测量值 */
            LHA->RawData[0] = LHA_WR_Data(0);
            LHAData.Config[0] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHA->RawData[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHA->RawData[2] = LHA_WR_Data(RTD1N);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHA->RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 1;
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 */
        case 6:
        {
            /* 读取测量值 */
            LHA->RawData[4] = LHA_WR_Data(0);
            LHAData.Config[1] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 7:
        {
            LHA->RawData[5] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 8:
        {
            LHA->RawData[6] = LHA_WR_Data(RTD2P);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 9:
        {
            LHA->RawData[7] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 2;
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（3）-----------------------------*/
        /* 读 */
        case 10:
        {
            /* 读取测量值 */
            LHA->RawData[8] = LHA_WR_Data(0);
            LHAData.Config[2] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 11:
        {
            LHA->RawData[9] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 12:
        {
            LHA->RawData[10] = LHA_WR_Data(RTD2N);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 13:
        {
            LHA->RawData[11] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 3;
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（3）-----------------------------*/
        /* 读 */
        case 14:
        {
            LHA->RawData[12] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 15:
        {
            LHA->RawData[13] = LHA_WR_Data(0);
            LHAData.Config[3] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 16:
        {
            LHA->RawData[14] = LHA_WR_Data(RTD1P);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 17:
        {
            LHA->RawData[15] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 4;
            LHA->LHAxInit = 1;
            (LHA->RW_Step) = 2;
            break;
        }
    }
    /* 数据4次滤波 */
    if(LHA->LB_Flg > 0)
    {
        LHAxDataFLT(LHA);
    }
}
        
void ReadTCxCOLDxData(tLHAxPanel* LHA)
{
    switch(LHA->RW_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(TC1);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 */
        case 2:
        {
            /* 读取测量值 */
            LHA->RawData[0] = LHA_WR_Data(0);
            LHAData.Config[0] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHA->RawData[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHA->RawData[2] = LHA_WR_Data(LHACOLD);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHA->RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 1;
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 */
        case 6:
        {
            LHA->RawData[4] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 7:
        {
            LHA->RawData[5] = LHA_WR_Data(0);
            LHAData.Config[1] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 8:
        {
            LHA->RawData[6] = LHA_WR_Data(TC1);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 9:
        {
            LHA->RawData[7] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 2;
            LHA->LHAxInit = 1;
            (LHA->RW_Step) = 2;
            break;
        }
    }
    /* 数据4次滤波 */
    if(LHA->LB_Flg > 0)
    {
        LHAxDataFLT(LHA);
    }
}
void ReadRTDxCOLDxData(tLHAxPanel* LHA)
{
    switch(LHA->RW_Step)
    {
        /* 初始化 */
        case 0:
        {
            LHA_WR_Data(RTD1P);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        case 1:
        {
            LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（1）-----------------------------*/
        /* 读 */
        case 2:
        {
            /* 读取测量值 */
            LHA->RawData[0] = LHA_WR_Data(0);
            LHAData.Config[0] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 3:
        {
            LHA->RawData[1] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 4:
        {
            LHA->RawData[2] = LHA_WR_Data(RTD1N);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 5:
        {
            LHA->RawData[3] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 1;
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（2）-----------------------------*/
        /* 读 */
        case 6:
        {
            /* 读取测量值 */
            LHA->RawData[4] = LHA_WR_Data(0);
            LHAData.Config[1] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 7:
        {
            LHA->RawData[5] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 8:
        {
            LHA->RawData[6] = LHA_WR_Data(LHACOLD);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 9:
        {
            LHA->RawData[7] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 2;
            (LHA->RW_Step)++;
            break;
        }
        /*----------------------------采集（3）-----------------------------*/
        /* 读 */
        case 10:
        {
            LHA->RawData[8] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 11:
        {
            LHA->RawData[9] = LHA_WR_Data(0);
            LHAData.Config[2] = LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 写 */
        case 12:
        {
            LHA->RawData[10] = LHA_WR_Data(RTD1P);
            LHA_WR_Data(0);
            (LHA->RW_Step)++;
            break;
        }
        /* 读 */
        case 13:
        {
            LHA->RawData[11] = LHA_WR_Data(0);
            LHA_WR_Data(0);
            
            LHA->LB_Flg = 3;
            LHA->LHAxInit = 1;
            (LHA->RW_Step) = 2;
            break;
        }
    }
    /* 数据4次滤波 */
    if(LHA->LB_Flg > 0)
    {
        LHAxDataFLT(LHA);
    }
}
/************************************************************
*function		: LHAxDataFLT
*description	: Filter the data. （均值滤波）
*On Entry	    : none
*On Exit		: none
************************************************************/
void LHAxDataFLT(tLHAxPanel* LHA)
{
    const uint8_t LHA_LB_CNT = 4;
    uint8_t ui;
    uint8_t LHA_FSR,LHA_MUX;
    int16_t RegDataTemp = 0;
    int32_t RegDataSum  = 0;
    int32_t LHADataTemp = 0;
    
    for( ui=(LHA_LB_CNT*(LHA->LB_Flg-1));ui<(LHA_LB_CNT*LHA->LB_Flg);ui++ )
    {
        RegDataTemp = (int16_t)(LHA->RawData[ui]);
        RegDataSum += RegDataTemp;
    }
    /* 滤波后的原始数据 */
    LHAData.RawDataLB[LHA->LB_Flg-1] = RegDataSum / LHA_LB_CNT;
    
    CONVData.LHA_AINx_AINx = LHAData.RawDataLB[LHA->LB_Flg-1];
    
    /*-------------------------------------------------数据修正处理----------------------------------------------------*/
    
    /* 获取当前配置的量程 FSR */
    LHA_FSR = GetLHAFSR(LHAData.Config[LHA->LB_Flg-1]);
    
    /* 转换值扣除零点后进行温漂补偿 */
    LHADataTemp = (CONVData.LHA_AINx_AINx - LHA_ZERO_OFFSET(LHA_FSR)) * TcrCorrectFactor(LHA_FSR) / 32768;
    
    /* 限幅 */
    if(LHADataTemp > 32767)
    {
        CONVData.LHA_AINx_AINx_TCR = 32767;
    }
    else if(LHADataTemp < -32768)
    {
        CONVData.LHA_AINx_AINx_TCR = -32768;
    }
    else
    {
        CONVData.LHA_AINx_AINx_TCR = LHADataTemp;
    }
    /* 转换值温漂补偿后进行精度修正 */
    LHADataTemp = LHADataTemp * LHA7918_CAL(LHA_FSR) / 32768;
    
    /* 限幅 */
    if(LHADataTemp > 32767)
    {
        LHADataTemp = 32767;
    }
    else if(LHADataTemp < -32768)
    {
        LHADataTemp = -32768;
    }
    
    CONVData.LHA_AINx_AINx_ACC = LHADataTemp;
    
    
    /* 将修正后的数据赋值给 LHAData.AdcData[0] ~ LHAData.AdcData[3] */
    LHA->AdcData[LHA->LB_Flg-1] = CONVData.LHA_AINx_AINx_ACC;
    
    /* 仅 LHAData.LHAOut == 1 时更新 AIN0_AIN1 或 AIN0_GND 的数据 */
    if(LHA->LB_Flg == 1)
    {
        /* 获取当前的多路复用器配置 */
        LHA_MUX = GetLHAMUX(LHAData.Config[LHA->LB_Flg-1]);
        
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
    
    LHA->LB_Flg = 0;
}

/************************************************************
*function		: 查表平滑处理
*description	: 
*On Entry		: 
*On Exit		:  
************************************************************/
uint8_t CalcPoint(uint16_t left,uint16_t right,uint16_t num)
{
    /* 防止分母为0 */
    if(left == right) return 0;
    
    return 10*(left - num)/(left - right);
}

/************************************************************
*function		: PostTableAddr  NegatTableAddr
*description	: 
*On Entry	    : LHAData.thermotype
*On Exit		: 数组的首地址
************************************************************/
/* 返回正分度表数组首地址 */
uint16_t* PostTableAddr(uint8_t TMP_SNS)
{
    switch(TMP_SNS)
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
uint16_t* NegatTableAddr(uint8_t TMP_SNS)
{
	switch(TMP_SNS)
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
uint16_t PostTableLen(uint8_t TMP_SNS)
{
    return (arrPlenth[TMP_SNS]);
}

/* 返回负分度表长度 */
uint16_t NegatTableLen(uint8_t TMP_SNS)
{
    return (arrNlenth[TMP_SNS]);
}

/************************************************************
*function		: LookupTableMethod
*description	: Use binary search to look up the table. （二分法）
*On Entry	    : 数组首地址，数组长度，待查数据
*On Exit		: 返回 10*(索引值 + 小数点后一位)
************************************************************/
uint16_t LookupTableMethod(uint16_t *table, uint16_t table_len, uint16_t CheckNum)
{
    /* 递增or递减判定标志位 */
    uint8_t order = 0;
    uint8_t point = 0;
    uint16_t mid = 0, low = 0;
    uint16_t high = (table_len > 0) ? --table_len : 0;
    
    
    /* 判断数组是递增还是递减  0递增 1递减 */
    if(table[low] > table[high]) order = 1;
    
    /* 出界判断 */
    if(order == 0)
    {
        if(CheckNum >= table[high]) return 10*high;
        else if(CheckNum <= table[low]) return 0;
    }
    else /* if(order == 1) */
    {
        if(CheckNum <= table[high]) return 10*high;
        else if(CheckNum >= table[low]) return 0;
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
*function		: LHA_Config_Set
*description	: 切换热电偶、热电阻 进行不同的配置 （放在菜单中更改参数之后）
*On Entry	: none
*On Exit		: none
************************************************************/
void LHA_Config_Set(void)
{
    #if (TempCtrl_WK02 || TempCtrl_WK04)
    {
        LHAData.ControlMode = gParcode1.Item.ControlMode;        //控制模式更新
        
        LHA1Panel.Thermotype[0] = gParcode1.Item.SensorType;     //通道1
        
        #if (TempCtrl_WK02)
        LHA1Panel.Thermotype[1] = (LHAData.ControlMode > 2) ? LHA1Panel.Thermotype[0] : gParcode2.Item.SensorType;   //通道2
        #else
        LHA1Panel.Thermotype[1] = (LHAData.ControlMode > 3) ? LHA1Panel.Thermotype[0] : gParcode2.Item.SensorType;   //通道2
        #endif
        
        LHA2Panel.Thermotype[0] = gParcode3.Item.SensorType;     //通道3
        
        LHA2Panel.Thermotype[1] = (LHAData.ControlMode > 5) ? LHA2Panel.Thermotype[0] : gParcode4.Item.SensorType;   //通道4
        
        LHA1Panel.LB_Flg  = 0;
        LHA1Panel.RW_Step = 0;
        LHA1Panel.LHAxInit = 0;
        LHA1Panel.TCxV2Step = 0;
        LHA1Panel.TxMeasTemp[0] = 0;
        LHA1Panel.TxMeasTemp[1] = 0;
        
        LHA2Panel.LB_Flg  = 0;
        LHA2Panel.RW_Step = 0;
        LHA2Panel.LHAxInit = 0;
        LHA2Panel.TCxV2Step = 0;
        LHA2Panel.TxMeasTemp[0] = 0;
        LHA2Panel.TxMeasTemp[1] = 0;
        
    }
    #else   /* WFxx */
    {
        LHA1Panel.Thermotype[0] = gParcode.Item.SensorType;
        LHA1Panel.CascadeSwon = gParcode.Item.CascadeSwon;
        LHA1Panel.Thermotype[1] = LHA1Panel.Thermotype[0];      //副控传感器只会与主控传感器一致
        
        LHA1Panel.LB_Flg  = 0;
        LHA1Panel.RW_Step = 0;
        LHA1Panel.LHAxInit = 0;
        LHA1Panel.TCxV2Step = 0;
        LHA1Panel.TxMeasTemp[0] = 0;
        LHA1Panel.TxMeasTemp[1] = 0;
    }
    #endif
    
    SetModeSelect();    //WFxx and WKxx 的模式选择
    
    Write_LHA_Default();    //将LHA写入默认值
}
/************************************************************
*function		: CheckColdTemp
*description	: 查找冷端温度
*On Entry	    : none
*On Exit		: none
************************************************************/
int16_t CheckColdTemp(uint16_t index)
{
    int16_t temp = 0;
    
    temp = (-30 + index/10);
    
    return ( 10*temp + index%10 );
}
/************************************************************
*function		: CheckNtcTemp
*description	: 查找冷端温度
*On Entry	    : none
*On Exit		: none
************************************************************/
int16_t CheckNtcTemp(uint16_t index)
{
    int16_t temp = 0;
    
    temp = (-40 + index/10);
    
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
        
        if(LHA1Panel.LHAxInit == 1)
        {
            ColdAdcData = (LHA1Panel.Thermotype[0] < 9) ? LHA1Panel.AdcData[1] : LHA1Panel.AdcData[2];
            
            TableIndex = LookupTableMethod((uint16_t*)WF48_WF72_lha, 121, ColdAdcData);
            
            ADCData.ColdMeasTemp = CheckColdTemp(TableIndex) - CALData.Item.cold_temp_offset;
        }
        
    }
    #elif (TempCtrl_WF96x || TempCtrl_WF49x || TempCtrl_WK02 || TempCtrl_WK04)
    {
        uint16_t TableIndex = 0;
        
        if(ADCData.RefDataLB)
        {
            ADCData.CurrentColdVol = 2500 * ADCData.ColdDataLB / ADCData.RefDataLB;
            
            TableIndex = LookupTableMethod((uint16_t*)WF49_WF96_vout, 121, 10*ADCData.CurrentColdVol);
            
            ADCData.ColdMeasTemp = CheckColdTemp(TableIndex) - CALData.Item.cold_temp_offset;
        }
    }
    #elif (TempCtrl_WT03 || TempCtrl_WT07)
    {
        uint16_t TableIndex = 0;
        
        if(ADCData.RefDataLB)
        {
            ADCData.CurrentColdVol = 2500 * ADCData.ColdDataLB / ADCData.RefDataLB;
        
            TableIndex = LookupTableMethod((uint16_t*)WT3_WT7_vout, 121, 10*ADCData.CurrentColdVol);
        
            ADCData.ColdMeasTemp = CheckColdTemp(TableIndex) - CALData.Item.cold_temp_offset;
        }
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
    uint16_t TableIndex = 0;
    
    if(ADCData.TDataLB)
    {
        TableIndex = LookupTableMethod((uint16_t*)ntc_adc_out, 166, ADCData.TDataLB);
        
        /* 查表得到NTC温度 */
        ADCData.NTCMeasTemp = CheckNtcTemp(TableIndex);
    }
    
}

/************************************************************
*function		: CalcTempValue
*description	: 计算并更新 T1 T2 的温度值（放大十倍）
*On Entry	    : none
*On Exit		: none
************************************************************/
int16_t Calc_TC_Panel(int32_t V1, uint8_t TC_Type)
{
    int16_t TCxGetTemp;
    
    TCxGetTemp = (V1>0) ? LookupTableMethod( PostTableAddr(TC_Type), PostTableLen(TC_Type), V1) + ADCData.ColdMeasTemp : \
                         -LookupTableMethod(NegatTableAddr(TC_Type),NegatTableLen(TC_Type),-V1) + ADCData.ColdMeasTemp ;
    
    /* B型热电偶特殊处理 */
    if(TC_Type == 8)
    {
        TCxGetTemp += 500;
    }
    
    return TCxGetTemp;
}

int16_t Calc_RTD_Panel(int32_t V1, int32_t V2, uint8_t RTD_Type)
{
    uint16_t RTDValue;
    int16_t  RTDxGetTemp;
    
    RTDValue = (V1 - 2*V2)*CALData.Item.Res_ref*0.1 / (CALData.Item.V_ref - V1*0.001);
    
    RTDxGetTemp = (RTDValue>10000) ? LookupTableMethod( PostTableAddr(RTD_Type), PostTableLen(RTD_Type),RTDValue) : \
                                    -LookupTableMethod(NegatTableAddr(RTD_Type),NegatTableLen(RTD_Type),RTDValue) ;
    
    return RTDxGetTemp;
}

void CalcLHAxSensorTemp(tLHAxPanel* LHA)
{
    if(LHA->LHAxInit == 1)
    {
        uint8_t num;
        
        /* T1通道 */
        if(LHA->LHACode == 0 || LHA->LHACode == 2 || LHA->LHACode == 3 || LHA->LHACode == 6)
        {
            LHA->CalcVolt[0] = LHA->AdcData[0] * 1000 * LHA_FSR_64;
            LHA->TxMeasTemp[0] = Calc_TC_Panel(LHA->CalcVolt[0],LHA->Thermotype[0]);
            num = 1;
        }
        else if(LHA->LHACode == 1 || LHA->LHACode == 4 || LHA->LHACode == 5 || LHA->LHACode == 7)
        {
            LHA->CalcVolt[0] = LHA->AdcData[0] * 1000 * LHA_FSR_64;
            LHA->CalcVolt[1] = LHA->AdcData[1] * 1000 * LHA_FSR_64;
            LHA->TxMeasTemp[0] = Calc_RTD_Panel(LHA->CalcVolt[0],LHA->CalcVolt[1],LHA->Thermotype[0]);
            num = 2;
        }
        
        /* T2通道 */
        if(LHA->LHACode == 2 || LHA->LHACode == 4)
        {
            LHA->CalcVolt[num] = LHA->AdcData[num] * 1000 * LHA_FSR_64;
            LHA->TxMeasTemp[1] = Calc_TC_Panel(LHA->CalcVolt[num],LHA->Thermotype[1]);
        }
        else if(LHA->LHACode == 3 || LHA->LHACode == 5)
        {
            LHA->CalcVolt[num] = LHA->AdcData[num] * 1000 * LHA_FSR_64;
            LHA->CalcVolt[num+1] = LHA->AdcData[num+1] * 1000 * LHA_FSR_64;
            LHA->TxMeasTemp[1] = Calc_RTD_Panel(LHA->CalcVolt[num],LHA->CalcVolt[num+1],LHA->Thermotype[1]);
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
        
        #if (TempCtrl_WK02 || TempCtrl_WK04)
        
        CalcWKxxData();
        
        #else
        
        /* 计算NTC的测量温度 */
        CalcNtcTemp();
        
        /* 计算传感器的测量温度 */
        CalcWFxxData();
        
        #endif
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
    return LHA1Panel.TxMeasTemp[0];
}
int16_t T2TempValue(void)
{
    return LHA1Panel.TxMeasTemp[1];
}
int16_t T3TempValue(void)
{
    return LHA2Panel.TxMeasTemp[0];
}
int16_t T4TempValue(void)
{
    return LHA2Panel.TxMeasTemp[1];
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
    
    #elif (TempCtrl_WF96x || TempCtrl_WF49x || TempCtrl_WT03 || TempCtrl_WT07) 
    
    ADCData.RefDataSum  += ADC_GetResult(8);
    ADCData.TDataSum    += ADC_GetResult(16);
    ADCData.ColdDataSum += ADC_GetResult(17);
    
    #else /* if (TempCtrl_WK02 || TempCtrl_WK04) */
    
    ADCData.RefDataSum  += ADC_GetResult(13);
    ADCData.ColdDataSum += ADC_GetResult(14);
    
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
    
    return 0;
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
        case 1 : return CALData.Item.LHA7918_ZERO_OFFSET1;
        case 2 : return CALData.Item.LHA7918_ZERO_OFFSET2;
        default: return CALData.Item.LHA7918_ZERO_OFFSET3;
    }
}
uint16_t LHA7918_CAL(uint8_t LHA_PGA)
{
    switch(LHA_PGA)
    {
        case 1 : return CALData.Item.LHA7918_CAL1;
        case 2 : return CALData.Item.LHA7918_CAL2;
        default: return CALData.Item.LHA7918_CAL3;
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
    uint8_t  point;
    uint16_t index;
    uint16_t cold_loca;
    int16_t  ColdTemp;
    
    ColdTemp = ADCData.ColdMeasTemp;
    
    /* 判断冷端温度是否超出界限 */
    /*   -32.5   0   20.0  40.0  60.0  80.0 */
    if(ColdTemp >= 800)
    {
        return tcr_factor_array[LHA_PGA-1][5];
    }
    else if(ColdTemp <= -325)
    {
        return tcr_factor_array[LHA_PGA-1][0];
    }
    
    
    if(ColdTemp > 0)
    {
        cold_loca = LookupTableMethod((uint16_t*)tcr_coldtemp_arry, 5, ColdTemp);
        
        /* 查的表中没有 -32.5 的数据，所以要加上10 */
        cold_loca = cold_loca + 10;
    }
    else
    {
        cold_loca = 10*(ColdTemp + 325) / 325;
    }
    
    index = cold_loca/10;
    point = cold_loca%10;
    
    return tcr_factor_array[LHA_PGA-1][index] + 0.1*point*(tcr_factor_array[LHA_PGA-1][index+1]-tcr_factor_array[LHA_PGA-1][index]);
    
}
/************************************************************
*function		: 
*description	: 温度异常报警复位
*On Entry	: none
*On Exit		: none
************************************************************/
void TCxErr11Reset(void)
{
    LHAData.TC_V2_Flg = 0;
    LHAData.TCxV2Step = 0;
    LHAData.LHA_Step  = 0;
}
/************************************************************
*function		: TempErrorWarn
*description	: 温度异常报警
*On Entry	: none
*On Exit		: none
************************************************************/
void TempErrorWarn(void)
{
    #if (TempCtrl_WF48x || TempCtrl_WF72x || TempCtrl_WF96x || TempCtrl_WF49x || TempCtrl_WT03 || TempCtrl_WT07)
    //WFxx报错
    if(LHA1Panel.LHAxInit)
    {
        if(LHA1Panel.CalcVolt[0] > 63970)
        {
            SetErrorCode(6);    //ERROR 5 热电偶/热电阻断线
        }
        
        if(LHA1Panel.TCxV2Adc[0] < 0x7FEF && LHA1Panel.Thermotype[0] < 9)
        {
            SetErrorCode(12);   //ERROR 11 热电偶接线错误
        }
        
        if(LHA1Panel.CalcVolt[0] <= 2*LHA1Panel.CalcVolt[1] && LHA1Panel.Thermotype[1] > 9)
        {
            SetErrorCode(12);   //ERROR 11 热电阻接线错误
        }
        
        if(LHA1Panel.CascadeSwon == 2)
        {
            if(LHA1Panel.CalcVolt[1] > 63970)
            {
                SetErrorCode(6);    //ERROR 5 热电偶/热电阻断线
            }
            
            if(LHA1Panel.TCxV2Adc[1] < 0x7FEF && LHA1Panel.Thermotype[0] < 9)
            {
                SetErrorCode(12);   //ERROR 11 热电偶接线错误
            }
            
            if(LHA1Panel.CalcVolt[2] <= 2*LHA1Panel.CalcVolt[3] && LHA1Panel.Thermotype[1] > 9)
            {
                SetErrorCode(12);   //ERROR 11 热电阻接线错误
            }
        }
    }
    
    if(ADCData.NTCMeasTemp >= 900)
    {
        SetErrorCode(14);   //ERROR 13 误接380v电源
    }
    
    #elif (TempCtrl_WK02 || TempCtrl_WK04)
    
    //NULL
    
    #endif
}



