/****************************************************************************
** mcuSystemClock.c
**
** Copyright (c) Siargo Ltd. 2025
** All Rights Reserved.
**
** BY FY/LYY
**
** 重新定义系统时钟，可设置系统时钟(4-16MHz)，外设工作频率固定在4MHz
** Note: 
** 文件历史
** 2025-03-18 冯勇创建
*****************************************************************************/

#include "../User/Main/HeaderFileList.h"
//#include "../User/Protocol/mcuSystemClock.h"

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void SystemHardWareInit(void)
{
#ifndef ENABLE_USE_UART1
   Uart1_Init(38400);
#endif
	
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void SystemHardWareAutoCheck(void)
{

}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void SystemParameterInit(void)
{

}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void SystemPolling(void)
{
//	if(sysTiming.SampleTimedEnd)    ReadSamplingData();
//	else if(sysTiming.MainTimedEnd) StartNormolFlowMeasurement();
//	if(sysTiming.SampleTimedEnd)    FlowRateDealAndOuputSub();
//		
//	// for user modbus communication
//  if(comCtrol.state.ReceivedData)    ReceivedDataProcessing();
//  else if(comCtrol.state.SendedData) StartReceivingUserData();
}

