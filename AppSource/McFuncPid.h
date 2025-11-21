
#include "MainDefine.h"

#define PidQBit	15

typedef struct
{
	uint16_t iKp;								
	uint16_t iKi;
	
	int16_t qRef;   			 
	int16_t qFdb;
	int16_t qErr;

	int16_t  qOutput;   			
	int16_t  SatFlag;
	
	int32_t	qUp;
	int32_t	qUi;

	int32_t  qSatErr;
	int32_t  qOutSat; 		
	int32_t  qOutMax;		      
	int32_t  qOutMin;	    	     
	
} tPICParm;

typedef struct
{
	int16_t qRef;   			 
	int16_t qFdb;
	
	int32_t	iKp;
	int32_t	iKi;
	int32_t	iKd;

	int32_t qErr;
	int32_t	qErrP0;
	int32_t	qErrI0;
	int32_t	qErrD0;
	int32_t	qErrP1;
	int32_t	qErrD1;
	int32_t	qErrD2;
	int32_t	qOutput;

	int32_t	qOutMax;
	int32_t	qOutMin;
	int32_t	qErrMax;
	int32_t	qErrMin;
}tPIDParm;

extern tPICParm tHeatPic,tCoolPic;

extern tPICParm tSubT2Pic;

extern tPIDParm tHeatPid,tCoolPid;

extern tPIDParm tSubT2Pid;


void InitPidParm(void);
void CalcPicFunc(tPICParm *v);
void CalcPidFunc(tPIDParm *v);

