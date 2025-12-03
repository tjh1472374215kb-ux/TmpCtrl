#include "MainDefine.h"


#define  TC1     0x0C2B
#define  TC2     0x3C2B
#define  TC1V2   0x5C2B
#define  TC2V2   0x7C2B
#define  RTD1P   0x4C2B      //0 100 1100 0010 1011
#define  RTD1N   0x5C2B      //0 101 1100 0010 1011
#define  RTD2P   0x6C2B      //0 110 1100 0010 1011
#define  RTD2N   0x7C2B      //0 111 1100 0010 1011
#define  LHACOLD 0x362B      //0 011 0110 0010 1011


#define  TempCtrl_WF48x         (TempCtrlType==TempCtrlWF48 || TempCtrlType==TempCtrlWF48C)
#define  TempCtrl_WF72x         (TempCtrlType==TempCtrlWF72 || TempCtrlType==TempCtrlWF72R)
#define  TempCtrl_WF96x         (TempCtrlType==TempCtrlWF96 || TempCtrlType==TempCtrlWF96R)
#define  TempCtrl_WF49x         (TempCtrlType==TempCtrlWF49 || TempCtrlType==TempCtrlWF49R)
#define  TempCtrl_WT03          (TempCtrlType==TempCtrlWT03)
#define  TempCtrl_WT07          (TempCtrlType==TempCtrlWT07)
#define  TempCtrl_WK02          (TempCtrlType==TempCtrlWK02)
#define  TempCtrl_WK04          (TempCtrlType==TempCtrlWK04)


//LHA最低有效位大小
#define  LHA_FSR_64     0.0019531
#define  LHA_FSR_1024   0.03125


typedef struct{
    
    uint8_t   RunStopFlg[2];    /* 启停标志位  0:停止  1:运行 */
    uint8_t   Thermotype[2];    /* LHAx T1通道 and T2通道 的传感器类型 */
    
}tLHAxInit;

extern tLHAxInit LHA1Init;
extern tLHAxInit LHA2Init;

typedef struct{
    
    uint8_t   CS_Flg;           /* WK04、WT07转换标志位 */
    uint8_t   LHAInitTmr;
    
}tLHAData;

extern tLHAData LHAData;


typedef struct{
    
    uint8_t   RunStopFlg[2];    /* 启停标志位  0:停止  1:运行 */
    uint8_t   Thermotype[2];    /* LHAx T1通道 and T2通道 的传感器类型 */
    uint8_t   TCxV2Step;        /* 设0时开启热电偶V2的测量 */
    
    
    uint8_t   LB_Flg;
    uint8_t   RW_Step;
    uint8_t   LHACode;          /* 0:TC   1:RTD   2:TC/TC   3:TC/RTD   4:RTD/TC   5:RTD/RTD */
    uint8_t   LHAMODE;
    uint8_t   LHAxInit;         /* LHA1 or LHA2 有数据后置1 */
    uint8_t   LHAxCalcFlg;      /* 温度值计算完成 */
    
    
    uint16_t  TCxV2Adc[2];      /* 仅第一次启动时测量 */
    uint16_t  RawData[16];
    int16_t   AdcData[4];
    int16_t   TxMeasTemp[2];
    int32_t   CalcVolt[4];
    uint32_t  Config[4];
    
    uint32_t  Write[4];         /* 配置值 */
    
}tLHAxPanel;

extern tLHAxPanel LHA1Panel;
extern tLHAxPanel LHA2Panel;


typedef struct{

    uint8_t   LB_Count;
	uint16_t  RefDataLB;
	uint16_t  ColdDataLB;
	uint16_t  TDataLB;
	
	uint32_t  RefDataSum;
    uint32_t  TDataSum;
	uint32_t  ColdDataSum;
	
	int16_t   ColdMeasTemp;     //放大10倍
	int16_t   NTCMeasTemp;      //放大10倍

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



void LHA7918_Init(void);
void LHA7918_Read(void);

int16_t  T1TempValue(void);
int16_t  T2TempValue(void);
int16_t  T3TempValue(void);
int16_t  T4TempValue(void);
uint8_t  LHA1ValueFin(void);
uint8_t  LHA2ValueFin(void);

void ADC_Start(void);
uint32_t ADC_GetResult(uint32_t Channel);
void CalcTempValue(void);
void ADCPanelUpdate(void);
void MCUADC_Read(void);
void MCUADC_LB(void);
void TempErrorWarn(void);
void ReadTCxV2(tLHAxPanel* LHA);
void LHAxDataFLT(tLHAxPanel* LHA);
void SetModeSelect(void);
void Write_LHA_Default(void);

void LHA_RW_MODE1(tLHAxPanel* LHA);
void LHA_RW_MODE2(tLHAxPanel* LHA);
void LHA_RW_MODE3(tLHAxPanel* LHA);
void LHA_RW_MODE4(tLHAxPanel* LHA);

void RunSingleLHA(tLHAxPanel* LHA1);
void RunDoubleLHA(tLHAxPanel* LHA1,tLHAxPanel* LHA2);
void CalcLHAxData(tLHAxPanel* LHA);



