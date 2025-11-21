#include "MainDefine.h"

#define LongKey_05		50
#define LongKey_50		250

typedef struct{
	uint8_t u8MenuID;
	uint8_t u8FuncID;
	uint8_t u8ParaID;
	uint8_t u8Wait1S;
	uint8_t u8Timeout;
	uint8_t u8DatDot;
	uint8_t LockFlag;
	uint8_t TempFlag;				//SV慢闪--修改SV
		
	//2025.10.18 tjh
	uint8_t MenuNum;				//WK系列的菜单序号：0~3
	uint8_t MenuSelFlag;			//菜单通道选择标志位
	uint8_t SVSelFlag;				//SV通道选择标志位
	uint8_t SVValFlag;				//SV修改标志位
	uint8_t MenuNumMax;				//通道数量最大值
	uint8_t MenuClr;
	uint8_t SVtemp;					//SV通道选择时保证其他SV亮
	uint8_t ErrorNum;				//0000~1111，哪一位=1代表Tn报错
	
	uint8_t u8DatSave;
	uint8_t uSetError;
	uint16_t u16Pswd;
	uint16_t u16Data;
	uint16_t LockNum;
	uint16_t LockTmr;
	uint16_t TempTmr;

	uint16_t LockHTmr;
	uint16_t LockLTmr;
	uint16_t TempHTmr;
	uint16_t TempLTmr;
	uint16_t StopHTmr;
	uint16_t StopLTmr;
	
	//2025.10.18 tjh
	uint16_t MenuSelHTmr;
	uint16_t MenuSelLTmr;
	uint16_t SVSelHTmr;
	uint16_t SVSelLTmr;

	int16_t u16Para;
	int16_t u16DatMin;
	int16_t u16DatMax;

	uint8_t uKeySV;

}MainMenu;

extern MainMenu stMenu;

void MappMainMenu(void);
void MappMenu_Init(void);
void MainPara_Init(void);
void MappMenu100MS(void);
void MenuTime1000MS(void);
void Menu_MainShow(void);
void Menu_MainPswd(void);
void Menu_MainFunc(void);
void Menu_SubFunc(void);
//2025.10.20 tjh
void Menu_WKMainShow(void);
void Menu_ChannelSel(void);
void DispFrc1WFWK(void);
void DispFrc2WFWK(void);





void SetParaDefault(void);
void SaveParaToRom(void);

uint16_t GetParaChkSum(int16_t *strbuf);

uint8_t DoSave1FromComm(uint8_t uitem,uint16_t uPara);
uint8_t DoSavenFromComm(uint8_t u8Item,uint8_t ulen,uint16_t* buf);

