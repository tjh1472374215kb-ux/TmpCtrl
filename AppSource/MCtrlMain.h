#include "MainDefine.h"


#include "McFuncPid.h"
#include "McPmLearn.h"
#include "MCtrlTemp.h"
#include "MCtrlOutp.h"
#include "MCtrlRxIN.h"
#include "MCtrlXnIN.h"
#include "MCtrlWarn.h"

typedef struct
{
	uint8_t	OutpSwitch;
	uint8_t	OutpStatus;
	uint8_t	HeatCoolSw;
	uint8_t	HeatPidSwi;
	uint8_t	CoolPidSwi;
	uint8_t	InverseSwi;
	
	uint16_t TempOutPut;
	uint16_t TempPeriod;
	uint16_t PeriodTime;
	
	uint16_t HeatPwmSwOn;
	uint16_t HeatPwmHCnt;
	uint16_t HeatPwmLCnt;

	uint16_t CoolPwmSwOn;
	uint16_t CoolPwmHCnt;
	uint16_t CoolPwmLCnt;
	
	int16_t	 SetTempValue;
	int16_t	 GetTempT1Val;
	int16_t	 GetTempT2Val;
	int16_t	 qTempT2Value;

	int16_t	qUpErrWarn;
	int16_t	qDnErrWarn;
	int16_t	qHeatCoolErr;
	
	int16_t TempFedMax;
}CtrlOut_PARM;

extern CtrlOut_PARM tCtrlOutParm;

#define	Filter2(x,total)	(((((uint32_t)total)<<16) + (((uint32_t)x)<<15) - (((uint32_t)total)<<15))>>16)
#define	Filter4(x,total)	(((((uint32_t)total)<<16) + (((uint32_t)x)<<14) - (((uint32_t)total)<<14))>>16)
#define	Filter8(x,total)	(((((uint32_t)total)<<16) + (((uint32_t)x)<<13) - (((uint32_t)total)<<13))>>16)
#define	Filter16(x,total)	(((((uint32_t)total)<<16) + (((uint32_t)x)<<12) - (((uint32_t)total)<<12))>>16)
#define	Filter32(x,total)	(((((uint32_t)total)<<16) + (((uint32_t)x)<<11) - (((uint32_t)total)<<11))>>16)
#define	Filter64(x,total)	(((((uint32_t)total)<<16) + (((uint32_t)x)<<10) - (((uint32_t)total)<<10))>>16)

void DoMainCtrlLoop(void);

void CalcHeatTmpOutput(void);
void CalcCoolTmpOutput(void);

void SetUpDnErrWarnQv(void);
void SetHeatCoolErrQv(void);

void SetOutputSwitch(uint16_t);

uint16_t GetOutputFlag(void);

extern void SetErrorCode(uint16_t);
extern void SetWKxxErrorCode(uint16_t uError,uint8_t Num);

extern uint16_t GetErrorCode(void);

