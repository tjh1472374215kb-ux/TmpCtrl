/******************************************************************************
* @file  drvForCCP.c
* @author JSCC
* @version  V1.0.0
* @date  05/06/2025
* @brief  This file provides all the CCP firmware functions.
******************************************************************************
* <h2><center>&copy; COPYRIGHT 2025 xiaots</center></h2>
*/ 
#include "drvForMain.h"

/*********************************/
//void EPWMConfiguration(void)
/*********************************/
void EPWMConfiguration(void)
{
	//开锁
	EPWM->LOCK = 0x55;

	//配置时钟分配、预分配(不分频--64M)
	//0x01010100
	EPWM->CLKPSC |= (1<<24)|(1<<16)|(1<<8)|1; 
	//0x00555500--PCLK(64M)
	EPWM->CLKDIV |= (0x55<<16)|(0x55<<8);
	
	//选择模式
	EPWM->CON |= 0x3c;

	//计数器使能
	EPWM->CON2 |= 0x3c;


	//设置周期和占空比（40K和50%）
	EPWM->PERIOD[2] = PeriodPwm;
	EPWM->PERIOD[3] = PeriodPwm;
	EPWM->PERIOD[4] = PeriodPwm;
	EPWM->PERIOD[5] = PeriodPwm;

	//比较器加载使能
	EPWM->CON3 |= (0x3c<<8);

	//输出使能
	EPWM->POEN |= 0x3c;
	
	//IO复用
	PORT->P40CFG = 0x01;
	PORT->P41CFG = 0x01;
	PORT->P42CFG = 0x01;
	PORT->P43CFG = 0x01;

	//关锁
	EPWM->LOCK = 0x00;	
}




