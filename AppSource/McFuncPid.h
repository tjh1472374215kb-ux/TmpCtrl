
#include "MainDefine.h"

#define PidQBit	15

typedef struct
{
	int16_t  SatFlag;
		
	int32_t iKp;								
	int32_t iKi;
	int32_t iKd;
	
	int32_t qRef;   			 
	int32_t qFdb;
	int32_t Err0;
	int32_t Err1;

	int32_t  qOutput;   			

	
	int32_t	qUp;
	int32_t	qUi;
	int32_t	qUd;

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
	int32_t	iKr;
	
	int32_t	qErrP0;
	int32_t	qErrI0;
	int32_t	qErrD0;
	int32_t	qErrP1;
	int32_t	qErrD1;
	int32_t	qErrD2;
	int32_t qErrout;
	int32_t	qOutput;
	
	int32_t	qOutMax;
	int32_t	qOutMin;
}tPIDParm;

extern tPIDParm tTempPid[4];

extern tPIDParm tSubTPid[2];


void InitPidParm(void);
void CalcPicFunc(tPICParm *v);
void CalcPidFunc(tPIDParm *v);

void CalcPidPar1(tPIDParm *v);
void CalcPidPar2(tPIDParm *v);
void CalcPidPar3(tPIDParm *v);

