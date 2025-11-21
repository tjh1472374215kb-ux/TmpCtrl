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
#define  TempCtrl_WK02          TempCtrlType==TempCtrlWK02
#define  TempCtrl_WK04          TempCtrlType==TempCtrlWK04


//LHA最低有效位大小
#define  LHA_FSR_64     0.0019531
#define  LHA_FSR_1024   0.03125


//#define  T1   0
//#define  T2   1
//#define  T3   2
//#define  T4   3

//typedef enum{
//  T1,
//  T2,
//  T3,
//  T4
//}TxChannel;

#define	  ADC_IS_BUSY()		((ADC->CON2&0x0080)? 1:0)
#define   WINDOW_SIZE        7

typedef struct{
    uint8_t   LHA_Step;
	uint8_t   LHAOut;
	uint8_t   TempPoint;
	uint8_t   thermotype[4];    /* WFxx仅有1个、WK02有2个、WK04有4个 */
    uint8_t   CascadeSwon;
    uint8_t   ControlMode;      /* 控制模式 仅WKxx需要 */
    uint8_t   LHAInitTmr;
    uint8_t   RTDInit;
    uint8_t   TCInit;
    
    uint8_t   CS_Flg;           /* WK04转换标志位 */
    uint8_t   TxChannel_Flg[4]; /* T1~T4通道初始化完成标志位 */
    uint8_t   LHAxInit[2];      /* LHA1 or LHA2 有数据后置1 */
    uint8_t   LHA1_Step;
    uint8_t   LHA2_Step;
    uint8_t   LHA1OutNum;       /* LHA1输出的滤波数量 */
    
    
    uint16_t  LHA1RawData[16];
    uint16_t  LHA2RawData[16];
    int16_t   LHA1AdcData[4];
    int16_t   LHA2AdcData[4];
    
    uint16_t  RawData[32];      /* adc转换的原始数据 */
    int16_t   RawDataLB[8];     /* 滤波后的原始数据 */
	int16_t   AdcData[8];       /* 经过修正后的adc数据 */
    
    
    uint32_t  WRITE0;
    uint32_t  WRITE1;
    uint32_t  WRITE2;
    uint32_t  WRITE3;
    uint32_t  WRITE4;
    
    
    uint32_t  Config[4];
    int32_t   CalcVolt[4];      /* CalcVolt[0]~CalcVolt[3] 分别由 AdcData[0]~AdcData[3] 计算得来 */
    
    
    uint8_t   TCxV2Step;
    uint8_t   TC_V2_Flg;
    uint16_t  Read_TC1_V2;
    uint16_t  Read_TC2_V2;
    
    int16_t   TCxMeasTemp[4];   //热电偶1~4测量温度（放大10倍）
    int16_t   RTDxMeasTemp[4];  //热电阻1~4测量温度（放大10倍）
    
    
    int16_t   T1ShowTemp;    //T1的显示温度（仅显示0.0和0.5两种状态）
    uint8_t   T1ShowTempBit; //T1的显示温度小数点标志位
    
    
    uint16_t  RTD1Value;     //热电阻1阻值（放大100倍）
    uint16_t  RTD2Value;     //热电阻2阻值（放大100倍）
    
    uint8_t   FSRFlag;       //量程标志位 64mv = 1; 1.024v = 2; 4.096v = 3;
	
}tLHAData;

extern tLHAData LHAData;


typedef struct{
    uint8_t   Num;              /* LHA1Panel.Num = 0, LHA2Panel.Num = 1 */
    
    uint8_t   CascadeSwon;
    uint8_t   TCxV2Step;
    
    uint8_t   LB_Flg;
    uint8_t   RW_Step;
    uint8_t   LHACode;          /* 0:TC   1:RTD   2:TC/TC   3:TC/RTD   4:RTD/TC   5:RTD/RTD */
    uint8_t   Thermotype[2];    /* LHAx T1通道 and T2通道 的传感器类型 */
    uint8_t   LHAxInit;         /* LHA1 or LHA2 有数据后置1 */
    
    
    uint16_t  TCxV2Adc[2];      /* 仅第一次启动时测量 */
    uint16_t  RawData[16];
    int16_t   AdcData[4];
    int16_t   TxMeasTemp[2];
    int32_t   CalcVolt[4];
    
    
}tLHAxPanel;

extern tLHAxPanel LHA1Panel;
extern tLHAxPanel LHA2Panel;


//extern uint8_t WK_RW_Flg;

typedef struct{
    uint8_t   ADC_Step;
    
	uint8_t   Cnt;
    uint8_t   LB_Count;
    uint16_t  CurrentColdVol;   //当前的冷端电压值
    uint16_t  StandColdData;    //25℃时标定的冷端电压采集值
    uint16_t  StandColdVol;     //根据标定的采集值计算出的电压值
    uint16_t  FLASHColdData;    //FLASH中读取的标定采集值
	
	
	uint16_t  RefDataLB;
	uint16_t  ColdDataLB;
	uint16_t  TDataLB;
	
	uint32_t  RefDataSum;
    uint32_t  TDataSum;
	uint32_t  ColdDataSum;
	
    uint8_t   ntcPN;
	uint16_t  Rntc;
	int16_t   ColdMeasTemp;     //放大10倍
	int16_t   NTCMeasTemp;      //放大10倍

}tADCData;

extern tADCData ADCData;


////---------------------tjh---------------------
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

//typedef union{
//	uint16_t u16Buff[8];
//	uint32_t u32Buff[4];
//	struct{
//   		int8_t    cold_temp_offset;             //-50~50
//	    int8_t    LHA7918_ZERO_OFFSET1;         //-20~20
//	    int8_t    LHA7918_ZERO_OFFSET2;         //-20~20
//	    int8_t    LHA7918_ZERO_OFFSET3;         //-20~20
//	    uint16_t  LHA7918_CAL1;                 //32440~33096
//	    uint16_t  LHA7918_CAL2;                 //32440~33096
//	    uint16_t  LHA7918_CAL3;                 //32440~33096
//	    uint16_t  V_ref;                        //3252~3384
//	    uint16_t  Res_ref;                      //23640~24360
//	    uint16_t  MCU_Vref;                     //2470~2520
//	}Item;
//}tCALData;
////---------------------------------------------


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


void TCxErr11Reset(void);

void LHA7918_Init(void);
void LHA7918_Read(void);
void LHA_Config_Set(void);


void CalcTempValue(void);
int16_t  T1TempValue(void);
int16_t  T2TempValue(void);
int16_t  T3TempValue(void);
int16_t  T4TempValue(void);

void ADCPanelUpdate(void);
void MCUADC_Read(void);
void MCUADC_LB(void);
void ADCValueProcess(void);
void TempErrorWarn(void);

void ReadTCxData(tLHAxPanel* LHA);
void ReadRTDxData(tLHAxPanel* LHA);
void ReadTCxTCxData(tLHAxPanel* LHA);
void ReadTCxRTDxData(tLHAxPanel* LHA);
void ReadRTDxTCxData(tLHAxPanel* LHA);
void ReadRTDxRTDxData(tLHAxPanel* LHA);
void ReadTCxCOLDxData(tLHAxPanel* LHA);
void ReadRTDxCOLDxData(tLHAxPanel* LHA);

void Write_LHA_Default(void);

void ReadTCxV2(tLHAxPanel* LHA);
void LHAxDataFLT(tLHAxPanel* LHA);
void CalcLHAxSensorTemp(tLHAxPanel* LHA);
void CheckWFxxControlMode(void);
void CheckWKxxControlMode(void);
void Read_LHA1_Data(void);
void Read_LHA1_LHA2_Data(void);

void ReadWFxxData(void);
void ReadWKxxData(void);
void CalcWFxxData(void);
void CalcWKxxData(void);
void SetModeSelect(void);

