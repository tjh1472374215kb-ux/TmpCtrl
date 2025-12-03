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
	uint8_t	HeatCoolSw;
	
	uint16_t TempOutPut;
	uint16_t TempPeriod;
	uint16_t PeriodTime;
	uint16_t TmpPwmSwOn;
	
	int16_t	 SetTempValue;
	int16_t	 GetTempT1Val;
	int16_t	 GetTempT2Val;
	int16_t	 qTempT2Value;

	int16_t	qUpErrWarn;
	int16_t	qDnErrWarn;
	
	int16_t TempErrMax;

	uint32_t TmpPwmOnCnt;
}CtrlOut_PARM;

extern CtrlOut_PARM tCtrlOutParm[4];

#define	Filter2(x,total)	(((((uint32_t)total)<<16) + (((uint32_t)x)<<15) - (((uint32_t)total)<<15))>>16)
#define	Filter4(x,total)	(((((uint32_t)total)<<16) + (((uint32_t)x)<<14) - (((uint32_t)total)<<14))>>16)
#define	Filter8(x,total)	(((((uint32_t)total)<<16) + (((uint32_t)x)<<13) - (((uint32_t)total)<<13))>>16)
#define	Filter16(x,total)	(((((uint32_t)total)<<16) + (((uint32_t)x)<<12) - (((uint32_t)total)<<12))>>16)
#define	Filter32(x,total)	(((((uint32_t)total)<<16) + (((uint32_t)x)<<11) - (((uint32_t)total)<<11))>>16)
#define	Filter64(x,total)	(((((uint32_t)total)<<16) + (((uint32_t)x)<<10) - (((uint32_t)total)<<10))>>16)



void DoMainCtrlLoop(void);

void DoMainCtrlFunx(uint8_t id);

void CalcHeatTmpOutput(uint8_t);
void CalcCoolTmpOutput(uint8_t);

uint16_t GetOutputFlag(uint8_t id);

void SetOutputSwitch(uint8_t id,uint8_t OnOff);

void SetOutpTmpToRef(int16_t id,int16_t tmp);
void SetRxINTmpToFed(int16_t id,int16_t tmp);
void SetRxINTmpToSub(int16_t id,int16_t tmp);

extern void SetErrorCode(uint8_t,uint8_t);
extern uint16_t GetErrorCode(uint8_t id);

