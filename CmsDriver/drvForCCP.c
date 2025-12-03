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
//void CCPConfiguration(void)
/*********************************/
void CCPConfiguration(void)
{
	// 使能操作 EPWM 寄存器
	EPWM->LOCK = 0x55;
	
	EPWM->CON &= 0xfc000000;
	
	// 禁止 EPWM 计数器
	EPWM->CON2 &= 0xffffff00;
	
	// 设置EPWM 预分频寄存器
	EPWM->CLKPSC = 0x00010100;

	// 设置EPWM 时钟选择寄存器
	EPWM->CLKDIV = 0x00444400;

	// 设置EPWM 周期寄存器
  EPWM->PERIOD[2] = PeriodPwm;
  EPWM->PERIOD[3] = PeriodPwm;
  EPWM->PERIOD[4] = PeriodPwm;
	EPWM->PERIOD[5] = PeriodPwm;

	EPWM->CMPDAT[2] = 0;
  EPWM->CMPDAT[3] = 0;
  EPWM->CMPDAT[4] = 0;
	EPWM->CMPDAT[5] = 0;
	
	//设置 EPWM 触发比较寄存器
	EPWM->CMPTGD[0] = 32;
	
	EPWM->BRKCTL = 0x000;

	//使能EPWMx自动加载
	EPWM->CON |= 0x0000003c;
	
	//使能 EPWMx 周期/比较器加载
  EPWM->CON3 |= 0x3C00;
	
	// 使能 EPWM 计数器
	EPWM->CON2 = 0x3C;

	EPWM->LOCK = 0x0;

	//配置 PWM IO口
	PORT->P40CFG = 0x01;
	PORT->P41CFG = 0x01;
	PORT->P42CFG = 0x01;
	PORT->P43CFG = 0x01;
}

