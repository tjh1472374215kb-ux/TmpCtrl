#include "MainDefine.h"

#define IO_FILFER	40

typedef struct{
	uint8_t	InMX1HCnt;
	uint8_t	InMX1LCnt;
	uint8_t	InMX2HCnt;
	uint8_t	InMX2LCnt;
	uint8_t InnerTmp1;
	uint8_t InnerTmp2;
}XnFilterCnt;

void DoXnScanLoop(void);

uint16_t GetInnerTmp1Flag(void);
uint16_t GetInnerTmp2Flag(void);

