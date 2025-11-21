#include "MainDefine.h"

#define PidQBit	15

typedef struct
{
	uint8_t UpDownFalg;
	uint8_t	HeatCoolSw;
		
	int16_t PeriodFalg;
	
	int16_t uErrTemp;
	int16_t uAllTemp;
	int16_t uFedTemp;
	int16_t uBakTemp;
	int16_t uFedOutp;
	int16_t uBakOutp;
	
	uint16_t SameCount;
	uint16_t SameMaxNm;
	
	uint16_t EstMaxTmp;
	uint16_t EstFedTmp;
} tLearnParm;

extern tLearnParm tPmLearn;

void CalcParmLearn(tLearnParm* v);

