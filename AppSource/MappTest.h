#include "MainDefine.h"

typedef union{
	uint16_t strBuf[17];
	struct{
		uint16_t CtrlFlag;
		uint16_t SetOutp;
		uint16_t M1Count;
		uint16_t M2Count;
		uint16_t M3Count;
		uint16_t ADCCOLD;
		uint16_t ADCTEMP;
		uint16_t ADCVREF;
		uint16_t KeyMode;
		uint16_t KeyUp;
		uint16_t KeyDown;
		uint16_t KeyEnter;
		uint16_t T1Value;
		uint16_t T2Value;
		uint16_t T3Value;
		uint16_t T4Value;
		uint16_t SwVersion;
	}Item;
}TestData;

typedef struct{
	uint8_t MTestStep;
	uint8_t IOoutStep;

	uint8_t FwdState;
	uint8_t RevState;
	uint8_t M1State;
	uint8_t M2State;
	uint8_t M3State;
	uint8_t M4State;
	
	uint8_t FAdjust;
	uint8_t AdjShow;
	uint8_t FAviAdc;
	
	uint16_t uDelayCnt;
	uint16_t uKeyFlag;
	
	uint16_t AdcCnt;
	uint16_t AdcCnx;
	uint32_t AdcSum[3];
}TestPara;

extern TestData tTestData;
extern TestPara tTestPara;

void MappIOOutFunc(void);
void MappIOCntFunc(void);
void MappIOAdcFunc(void);
void MappIOLedFunc(void);

void MappMTestFunc(void);

