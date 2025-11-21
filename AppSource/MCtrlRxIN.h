#include "MainDefine.h"


#define  TC1     0x0C2B
#define  TC2     0x3C2B
#define  TC1V2   0x5C2B
#define  TC2V2   0x7C2B
#define  RTD1P   0x4C2B      //0 100 1100 0010 1011
#define  RTD1N   0x5C2B      //0 101 1100 0010 1011
#define  RTD2P   0x6C2B      //0 110 1100 0010 1011
#define  RTD2N   0x7C2B      //0 111 1100 0010 1011

//WF72\WF48系列冷端温度
#define  LHACOLD 0x362B      //0 011 0110 0010 1011


#define  TempCtrl_WF48x         TempCtrlType==TempCtrlWF48 || TempCtrlType==TempCtrlWF48C
#define  TempCtrl_WF72x         TempCtrlType==TempCtrlWF72 || TempCtrlType==TempCtrlWF72R
#define  TempCtrl_WF96x         TempCtrlType==TempCtrlWF96 || TempCtrlType==TempCtrlWF96R
#define  TempCtrl_WF49x         TempCtrlType==TempCtrlWF49 || TempCtrlType==TempCtrlWF49R
#define  TempCtrl_WT03          TempCtrlType==TempCtrlWT03
#define  TempCtrl_WT07          TempCtrlType==TempCtrlWT07


//LHA最低有效位大小
#define  LHA_FSR_64     0.0019531
#define  LHA_FSR_1024   0.03125



#define	  ADC_IS_BUSY()		((ADC->CON2&0x0080)? 1:0)
#define   WINDOW_SIZE        7

typedef struct{
    uint8_t   LHA_Step;
	uint8_t   LHAOut;			//RawData Fliter Flag which means to start Flitering
//	uint8_t   LHALBCnt;
	uint8_t   TempPoint;
	uint8_t   thermotype;
    uint8_t   CascadeSwon;
    uint8_t   LHAInitTmr;
    uint8_t   RTDInit;
    uint8_t   TCInit;
    
    
    uint16_t  RawData[16];      /* adc转换的原始数据 */
    int16_t   RawDataLB[4];     /* 滤波后的原始数据 */
	int16_t   AdcData[4];       /* 经过修正后的adc数据 */
    
    
    uint32_t  WRITE0;
    uint32_t  WRITE1;
    uint32_t  WRITE2;
    uint32_t  WRITE3;
    uint32_t  WRITE4;
    
    
    uint32_t  Config[4];
    int32_t   CalcVolt[4];      /* CalcVolt[0]~CalcVolt[3] 分别由 AdcData[0]~AdcData[3] 计算得来 */
    
    
    uint8_t   TC_V2_Flg;
    uint16_t  Read_TC1_V2;
    uint16_t  Read_TC2_V2;
    
    int16_t   TC1MeasTemp;   //热电偶1测量温度（放大10倍）
    int16_t   TC2MeasTemp;   //热电偶2测量温度（放大10倍）
    int16_t   RTD1MeasTemp;  //热电阻1测量温度（放大10倍）
    int16_t   RTD2MeasTemp;  //热电阻2测量温度（放大10倍）
    
    int16_t   T1ShowTemp;   //T1的显示温度（仅显示0.0和0.5两种状态）
    uint8_t   T1ShowTempBit;//T1的显示温度小数点标志位
    
	float     RTD1Value;    //热电阻1阻值
    float     RTD2Value;    //热电阻2阻值
    
    uint8_t   FSRFlag;      //量程标志位 64mv = 1; 1.024v = 2; 4.096v = 3;
	
}tLHAData;

extern tLHAData LHAData;

typedef struct{
    uint8_t   ADC_Step;
    //uint8_t   ADC_Finish;
	uint8_t   Cnt;
    uint8_t   LB_Count;
    uint16_t  CurrentColdVol;   //当前的冷端电压值
    uint16_t  StandColdData;    //25℃时标定的冷端电压采集值
    uint16_t  StandColdVol;     //根据标定的采集值计算出的电压值
    uint16_t  FLASHColdData;    //FLASH中读取的标定采集值
	
//	uint16_t  RefData [8];
//  uint16_t  TData   [8];
//	uint16_t  ColdData[8];
	
	uint16_t  RefDataLB;
	uint16_t  ColdDataLB;
	uint16_t  TDataLB;
	
	uint32_t  RefDataSum;
    uint32_t  TDataSum;
	uint32_t  ColdDataSum;
	
    uint8_t   ntcPN;
	uint16_t  Rntc;
	float     ColdMeasTemp;     //未放大
	float     NTCMeasTemp;      //未放大

}tADCData;

extern tADCData ADCData;

typedef struct{
    int8_t    cold_temp_offset;             //-50~50
    int8_t    LHA7918_ZERO_OFFSET1;         //-20~20
    int8_t    LHA7918_ZERO_OFFSET2;         //-20~20
    int8_t    LHA7918_ZERO_OFFSET3;         //-20~20
    uint16_t  LHA7918_CAL1;                 //32440~33096
    uint16_t  LHA7918_CAL2;                 //32440~33096
    uint16_t  LHA7918_CAL3;                 //32440~33096
    uint16_t  V_ref;                        //3252~3384
    uint16_t  Res_ref;                      //23640~24360
    uint16_t  MCU_Vref;                     //2470~2520
    
}tCALData;

extern tCALData CALData;

typedef struct{
    int16_t   LHA_AIN0_AIN1;                //LHA_AIN0_AIN1转换值
    int16_t   LHA_AIN0_AIN1_TCR;            //LHA_AIN0_AIN1转换值经过温漂补偿
    int16_t   LHA_AIN0_AIN1_ACC;            //LHA_AIN0_AIN1转换值经过精度修正
    int16_t   LHA_AIN0_GND;                 //LHA_AIN0_GND转换值
    int16_t   LHA_AIN0_GND_TCR;             //LHA_AIN0_GND转换值经过温漂补偿
    int16_t   LHA_AIN0_GND_ACC;             //LHA_AIN0_GND转换值经过精度修正
    uint16_t  Res_value;                    //热电阻测量值
    
    int16_t   LHA_AINx_AINx;
    int16_t   LHA_AINx_AINx_TCR;
    int16_t   LHA_AINx_AINx_ACC;
    
    
}tCONVData;

extern tCONVData CONVData;



extern int16_t RxTempRange[][2];


void ReadTCData(void);
void ReadRTDData(void);
void ReadTCxV2(void);
void ReadTC1Data(void);
void ReadTC1COLDData(void);
void ReadTC1TC2Data(void);
void ReadTC3TC4Data(void);
void ReadRTD1Data(void);
void ReadRTD1RTD2Data(void);

void LHA7918_Init(void);
void LHA7918_Read(void);
void LHA7918_LB(void);
void LHA_Config_Set(void);

uint32_t NtcArray(uint16_t index);
int16_t  CheckTableNTC(uint32_t CheckRes);

void CalcTempValue(void);
int16_t  T1TempValue(void);
int16_t  T2TempValue(void);

void TC_Panel_Calc(void);
void RTD_Panel_Calc(void);

void ADCPanelUpdate(void);
void MCUADC_Read(void);
void MCUADC_LB(void);
void ADCValueProcess(void);
void TempErrorWarn(void);

uint16_t MAF_AddData(uint16_t new_value);

