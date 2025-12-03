
#include "MainDefine.h"

typedef struct{
	uint8_t BitDot1;
	uint8_t BitDot2;
	uint8_t BitTemp;
	uint8_t BitAlrm;
	uint8_t BitOutp;
}ShowBit;

void DoLedBitScan(void);

void SetTempFlag(uint8_t,uint8_t);
void SetOutpFlag(uint8_t,uint8_t);
void SetAlamFlag(uint8_t,uint8_t);

void DispShowNum1(uint8_t,long);
void DispShowNum2(uint8_t,long);
void DispShowFrc1(uint8_t,long,uint8_t);
void DispShowFrc2(uint8_t,long,uint8_t);

void DispMenuNum1(uint8_t,long num);
void DispMenuNum2(uint8_t,long num);

void DispMenuPswd(uint8_t,uint16_t);
void DispMenuFunc(uint8_t,uint16_t);
void DispMenuEnd(uint8_t,uint16_t);
void DispErrorCode(uint8_t,uint16_t);
void DispLogoCode(uint8_t);
void DispMenuOff1(uint8_t);
void DispMenuOff2(uint8_t);



