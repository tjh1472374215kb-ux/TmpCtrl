#include "MainDefine.h"

#define TempMaxPU		24000 //2400.0
#define TempMinPU		3000 	//-300.0

typedef struct
{
	int16_t	qOutTmp; 	 							   
	int16_t	qSetTmp;

	int16_t	qRefTmp;
	int16_t	qFedTmp;
	
	int16_t	qAccTmp;
	int16_t	qDecTmp;
	
	int16_t	dDetaTmp;
	int16_t	dTAccMax;
	int16_t	dTDecMax;
	int16_t	dCalcMax;
	int16_t	dRemaind;
	int16_t	qTTimeDt;
	
	int16_t	Equation;
	int16_t	NearFlag;
	
	uint32_t MaxOutPU;
}Temp_Ramp;


extern Temp_Ramp tTempRamp[4];

void InitTempRampParm(void);
void CalcTempRamp(Temp_Ramp* v);

void InitTempRamp(uint8_t id,uint8_t Flag);
void SetTempToRef(int16_t id,int16_t tmp);
void SetTempToFed(int16_t id,int16_t tmp);

