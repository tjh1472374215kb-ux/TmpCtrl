#include "MainDefine.h"

#define SelfLearn	0

typedef struct
{
	int16_t uErrTemp;
	int16_t uFedTemp;
	int16_t uBakTemp;
	int16_t uSetTemp;
	int16_t Max1Temp;
	int16_t Max2Temp;
	int16_t uADCFlag;
	
	uint16_t PeriodOutp;

	int32_t TestxCount;
	int32_t Temp16Data;
	int32_t Temp32Data;
	int32_t Temp64Data;
	int32_t Outp16Data;
	int32_t Outp32Data;
	int32_t Outp64Data;

	uint16_t MaxAccT16;
	uint16_t MaxAccT32;
	uint16_t MaxAccT64;
} tLearnParm;

#if SelfLearn

extern tLearnParm tPmLearn;

void CalcParmLearn(tLearnParm* v);

#endif

