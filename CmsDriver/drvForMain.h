


#include "CMS32M67xx.h"

#define OSC_EXTERNAL_CLOCK	0

#define SysClockFreq	64000000UL

#define PeriodPwm SysClockFreq/40000

//-----------------tjh-------------------------//
#define FMC_Address0	0x00010000UL
#define FMC_Address1	0x00010200UL
#define FMC_Address2	0x0001FC00UL

#define FMC_Address10	0x00010400UL
#define FMC_Address11	0x00010600UL
#define FMC_Address12	0x0001FA00UL

#define FMC_Address20	0x00010800UL
#define FMC_Address21	0x00010A00UL
#define FMC_Address22	0x0001F800UL

#define FMC_Address30	0x00010C00UL
#define FMC_Address31	0x00010F00UL
#define FMC_Address32	0x0001F600UL

#define CALDataAdd		0x00500200UL
//---------------------------------------------//



#define gLedBuffx(n)    *(GetLedBuffx()+n)
#define tShowBitx       (*GetShowBitx())


#define TempCtrlWF48		1
#define TempCtrlWF48C		2
#define TempCtrlWF72		3
#define TempCtrlWF96		4
#define TempCtrlWF49		5
#define TempCtrlWF72R		6
#define TempCtrlWF96R		7
#define TempCtrlWF49R		8
#define TempCtrlWK02		9 
#define TempCtrlWK04		10

#define TempCtrlType	TempCtrlWK04

#if (TempCtrlType == TempCtrlWK02 || TempCtrlType == TempCtrlWK04)
#define SCAN_SEL1_H	(PORT->PSET3 = 0x01)
#define SCAN_SEL1_L	(PORT->PCLR3 = 0x01)

#define SCAN_SEL2_H	(PORT->PSET3 = 0x02)
#define SCAN_SEL2_L	(PORT->PCLR3 = 0x02)

#define SCAN_SEL3_H	(PORT->PSET3 = 0x04)
#define SCAN_SEL3_L	(PORT->PCLR3 = 0x04)

#define SCAN_SEL4_H	(PORT->PSET3 = 0x08)
#define SCAN_SEL4_L	(PORT->PCLR3 = 0x08)

#define SCAN_SEL5_H	(PORT->PSET3 = 0x10)
#define SCAN_SEL5_L	(PORT->PCLR3 = 0x10)

#define SCAN_SEL6_H	(PORT->PSET3 = 0x20)
#define SCAN_SEL6_L	(PORT->PCLR3 = 0x20)

#define SCAN_SEL7_H	(PORT->PSET3 = 0x40)
#define SCAN_SEL7_L	(PORT->PCLR3 = 0x40)

#define SCAN_SEL8_H	(PORT->PSET3 = 0x80)
#define SCAN_SEL8_L	(PORT->PCLR3 = 0x80)

#define P_KEY_IN		(PORT->P4&0x10)

#define HC_SPICS_H	(PORT->PSET2 = 0x20)
#define HC_SPICS_L	(PORT->PCLR2 = 0x20)

#define HC_SDI1_H	(PORT->PSET2 = 0x01)
#define HC_SDI1_L	(PORT->PCLR2 = 0x01)

#define HC_SDI2_H	(PORT->PSET2 = 0x02)
#define HC_SDI2_L	(PORT->PCLR2 = 0x02)

#define HC_SDI3_H	(PORT->PSET2 = 0x04)
#define HC_SDI3_L	(PORT->PCLR2 = 0x04)

#define HC_SDI4_H	(PORT->PSET2 = 0x08)
#define HC_SDI4_L	(PORT->PCLR2 = 0x08)

#define HC_SPICK_H	(PORT->PSET2 = 0x10)
#define HC_SPICK_L	(PORT->PCLR2 = 0x10)

/* LHAƬѡ¹ܽŠ*/
#define LHA_CS1_H   (PORT->PSET0 = 0x40)
#define LHA_CS1_L   (PORT->PCLR0 = 0x40)

#define LHA_CS2_H   (PORT->PSET0 = 0x02)
#define LHA_CS2_L   (PORT->PCLR0 = 0x02)

#define LHA_SCLK_H	(PORT->PSET0 = 0x80)
#define LHA_SCLK_L	(PORT->PCLR0 = 0x80)

#define LHA_MOSI_H	(PORT->PSET1 = 0x01)
#define LHA_MOSI_L	(PORT->PCLR1 = 0x01)

#define LHA_MISO_I	(PORT->P1&0x02)

/* ģʽת»» */
#define LHA_SET1_H  (PORT->PSET0 = 0x01)
#define LHA_SET1_L  (PORT->PCLR0 = 0x01)

#define LHA_SET2_H  (PORT->PSET5 = 0x80)
#define LHA_SET2_L  (PORT->PCLR5 = 0x80)

#define LHA_SET3_H  (PORT->PSET5 = 0x40)
#define LHA_SET3_L  (PORT->PCLR5 = 0x40)

#define LHA_SET4_H  (PORT->PSET5 = 0x20)
#define LHA_SET4_L  (PORT->PCLR5 = 0x20)


#define P_KEYMODE_IN    (PORT->P5&0x10)
#define P_KEYUP_IN      (PORT->P4&0x80)
#define P_KEYDOWN_IN    (PORT->P4&0x40)
#define P_KEYENTER_IN   (PORT->P4&0x20)


#define P_U1COM_CS_H 	(PORT->PSET1 = 0x80)
#define P_U1COM_CS_L 	(PORT->PCLR1 = 0x80)

#define P_X1_IN			(PORT->P1&0x10)
#define P_X2_IN			(PORT->P4&0x10)

#define P_Y1_OUT(x)		x?(PORT->PSET5 = 0x01):(PORT->PCLR5 = 0x01)	
#define P_Y2_OUT(x)		x?(PORT->PSET5 = 0x02):(PORT->PCLR5 = 0x02)
#define P_Y3_OUT(x)		x?(PORT->PSET5 = 0x04):(PORT->PCLR5 = 0x04)
#define P_Y4_OUT(x)		x?(PORT->PSET5 = 0x08):(PORT->PCLR5 = 0x08)

#else //if(TempCtrlType == WFxx)

#define SCAN_SEL1_H	(PORT->PSET4 = 0x80)
#define SCAN_SEL1_L	(PORT->PCLR4 = 0x80)

#define SCAN_SEL2_H	(PORT->PSET4 = 0x40)
#define SCAN_SEL2_L	(PORT->PCLR4 = 0x40)

#define SCAN_SEL3_H	(PORT->PSET4 = 0x08)
#define SCAN_SEL3_L	(PORT->PCLR4 = 0x08)

#define SCAN_SEL4_H	(PORT->PSET4 = 0x04)
#define SCAN_SEL4_L	(PORT->PCLR4 = 0x04)

#define SCAN_SEL5_H	(PORT->PSET4 = 0x02)
#define SCAN_SEL5_L	(PORT->PCLR4 = 0x02)

#define SCAN_SEL6_H	(PORT->PSET4 = 0x01)
#define SCAN_SEL6_L	(PORT->PCLR4 = 0x01)

#define SCAN_SEL7_H	(PORT->PSET3 = 0x80)
#define SCAN_SEL7_L	(PORT->PCLR3 = 0x80)

#define SCAN_SEL8_H	(PORT->PSET3 = 0x40)
#define SCAN_SEL8_L	(PORT->PCLR3 = 0x40)

#define P_KEY_IN		(PORT->P3&0x04)

#define HC_SPICS_H	(PORT->PSET5 = 0x04)
#define HC_SPICS_L	(PORT->PCLR5 = 0x04)

#define HC_SPICK_H	(PORT->PSET5 = 0x02)
#define HC_SPICK_L	(PORT->PCLR5 = 0x02)

#define LHA_SCLK_H	(PORT->PSET5 = 0x80)
#define LHA_SCLK_L	(PORT->PCLR5 = 0x80)

#define LHA_MOSI_H	(PORT->PSET5 = 0x08)
#define LHA_MOSI_L	(PORT->PCLR5 = 0x08)

#define LHA_MISO_I	(PORT->P5&0x40)

#define P_U1COM_CS_H 	(PORT->PSET2 = 0x04)
#define P_U1COM_CS_L 	(PORT->PCLR2 = 0x04)

#define P_X1_IN			(PORT->P3&0x01)
#define P_X2_IN			(PORT->P3&0x02)

#define P_Y1_OUT(x)		;
#define P_Y2_OUT(x)		;
#define P_Y3_OUT(x)		;
#define P_Y4_OUT(x)		;

#define LHA_CS1_H   ;
#define LHA_CS1_L   ;

#define LHA_CS2_H   ;
#define LHA_CS2_L   ;


#endif

#define SCAN_SEL9_H	(PORT->PSET3 = 0x08)
#define SCAN_SEL9_L	(PORT->PCLR3 = 0x08)

#define HC_SPIDO_H	(PORT->PSET5 = 0x01)
#define HC_SPIDO_L	(PORT->PCLR5 = 0x01)

#define P_RELAY1_H 	(PORT->PSET0 = 0x01)
#define P_RELAY1_L 	(PORT->PCLR0 = 0x01)

#define P_RELAY2_H 	(PORT->PSET0 = 0x02)
#define P_RELAY2_L 	(PORT->PCLR0 = 0x02)


#define P_TEST02_H 	(PORT->PSET0 = 0x04)
#define P_TEST02_L 	(PORT->PCLR0 = 0x04)

#define P_TEST03_H 	(PORT->PSET0 = 0x08)
#define P_TEST03_L 	(PORT->PCLR0 = 0x08)

#define P_TEST06_H 	(PORT->PSET0 = 0x40)
#define P_TEST06_L 	(PORT->PCLR0 = 0x40)

#define TC_MODE  1
#define RTD_MODE 2


void SYSConfiguration(void);
void NVICConfiguration(void);
void GPIOConfiguration(void);
void ADCConfiguration(void);
void TMRConfiguration(void);
void UARTConfiguration(void);
void LVDConfiguration(void);
void CCPConfiguration(void);
void EPWMConfiguration(void);



void GPIOResetOutput(void);


void FMC_ErasePage(uint32_t PageAddr);
uint32_t FMC_Read(uint32_t DataAddr);
void FMC_Write(uint32_t DataAddr, uint32_t DataVlue);
void FMC_Program(uint32_t adr, int32_t sz, uint32_t *buf);

uint16_t SPI_WR_Data(uint16_t W_Data);

void DoLedKeyScan(void);
uint8_t GetMsgIfKeyIn(void);
uint8_t GetMsgKeyData(void);
uint16_t GetMsgKeyCnt(void);

#if TempCtrlType >= TempCtrlWK02
void DoWKxxLedKeyScan(void);
void DoWKxxBitScan(void);
#endif 

//added at 2025.09.20 by
void ADC_Start(void);
void Sensor_Mode_Select(uint8_t mode);
uint16_t LHA_WR_Data(uint16_t W_Data);
uint32_t ADC_GetResult(uint32_t Channel);


