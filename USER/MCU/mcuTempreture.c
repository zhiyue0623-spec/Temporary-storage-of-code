/****************************************************************************
** mcuUart1.c
**
** Copyright (c) Siargo Ltd. 2025
** All Rights Reserved.
**
** BY FY/LYY
**
** 重新定义Uart1功能相关函数
** 使用时需要使能相关宏定义
** ENABLE_USE_UART1
** Note1: 
** 文件历史
** 2025-03-18 冯勇创建
//---------------------------------------------------------------------------

*****************************************************************************/

#include "../User/Main/HeaderFileList.h"
#include "../User/MCU/mcuTempreture.h"

TypeSecondary Secondary;


/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void ComputeTemperature(u16 code, u16 systemVoltage)
{
//	 u32 tmpLA;	
	    // copute TA
//   tmpLA  = systemVoltage * code;
//   tmpLA /= 3000;
   Secondary.NodeX  = systemVoltage * code;    
   Secondary.NodeX /= 3000;                                                    // 3V
   Secondary.NodeH  = (*TEMP130_CAL_ADDR)<<4;
   Secondary.NodeL  = (*TEMP30_CAL_ADDR)<<4;  
   Secondary.ValueH = 13000;                                                   // 130.00度
   Secondary.ValueL = 3000;                                                    // 30.00度
//lyy   
//	voltagedetected.PCBtemperature = (s16)SecondaryCompute();
//    
//   initialTemperature = voltageDetected[TPCB];
	
   //PCBTemperature += deltaTA;
//   voltageDetected[TPCB] = PCBTemperature + TEMPRETURE_OFFSET;
//		voltageDetected[TPCB] = PCBTemperature;
}





