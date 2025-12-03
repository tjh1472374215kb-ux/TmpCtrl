#include "MainDefine.h"

typedef struct {
	uint8_t uTimeTick;
	uint8_t	uTimeStep;
	uint8_t u802MS;
	uint8_t u810MS;
	uint8_t u8100MS;
	uint8_t u81000MS;
	uint8_t	u8Tm1Cnt;
	uint8_t	u8Tm2Cnt;
	uint8_t	u8Tm3Cnt;
}tSysTime;

typedef struct{
	uint8_t U8PwrOn;
	uint8_t U8ErrSlip;
	uint8_t U8InitStp;
	uint8_t u8CheckOK;
	uint8_t u8CheckER;

	uint16_t LHAInitTmr;
	
	uint16_t U8InitDly;
	uint16_t uError[4];
	uint16_t uReset[4];
}tMainPara;

extern tMainPara dtMain;

void MappTimeCnt(void);
void MappPowerOn(void);

void ResetErrCode(void);
void SetErrorCode(uint8_t,uint8_t);
uint16_t GetErrorCode(uint8_t id);

