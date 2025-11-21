#include "MainDefine.h"


typedef struct{
	uint8_t rxicnt;					//接收计数器，接收到一个数据++
	uint8_t rxocnt;
	uint8_t rxbuf[128];				//接收寄存器
	uint8_t txcnt;					//发送计数器，发送一个数据++
	uint8_t txlen;					//发送总长度
	uint8_t txbuf[128];
	uint8_t u8State;
	uint8_t u8Flaggg;
	uint8_t u8DataIn;
	uint8_t u8TxLen;
	
	uint8_t u8Addr;					//站地址
	uint8_t u8Cmd;					//功能码
	uint8_t u8Sum;
	uint8_t u8DLen;
	uint8_t u8XLen;
	uint8_t u8ErrCode;

	uint16_t uRTUtim0;
	uint16_t uRTUtim1;
	uint16_t uRTUtim2;
	uint16_t uErrCnt;				//通讯超时报警计数
	uint16_t uIndex;
	uint16_t u16Sum;
	uint16_t u16DAddr;				//参数地址
	uint16_t u16DValue;
	uint16_t upDat[36];
}COMM_DATA;

typedef union{
	uint16_t uData;
	
	struct{
		unsigned Bit04:4;
		unsigned Bit08:4;
		unsigned Bit12:4;
		unsigned Bit16:4;
	}B;
}AscciiWord;

extern COMM_DATA dtComm;

void InitModbusPar(void);
void DoModbusScan(void);
void Do485Time10MS(void);
void MappUxComTime(void);

uint8_t GetASCiiCode(uint8_t u8buf);
uint8_t GetASCiiData(uint8_t u8buf);
uint8_t GetASCiiByte(uint8_t *u8buf);
uint16_t GetASCiiWord(uint8_t *u8buf);
uint8_t CalcLRCChksum(uint8_t *u8buf,uint8_t u8len);
uint16_t CalcCRCChksum(uint8_t *u8buf,uint8_t u8len);

void DoReadnRegister1(void);
void DoWrite1Register1(void);
void DoWritenRegister1(void);
void DoReadnRegister2(void);
void DoWrite1Register2(void);
void DoWritenRegister2(void);

void DoModbusAscciiCmd(void);
void DoModbusRTUCmd(void);

void SetCommXXFormat(void);
void SetCommBaudrate(void);
void DoSendData(uint16_t len);

extern void SetErrorCode(uint16_t);
//tjh
extern void SetWKxxErrorCode(uint16_t uError,uint8_t Num);
void SetRxINTmpToFedWFWK(void);
void DoErrSlipScan(void);
#if(TempCtrlType<TempCtrlWK02)	
	#define UARTType	UART1
#else
	#define UARTType	UART0
#endif

