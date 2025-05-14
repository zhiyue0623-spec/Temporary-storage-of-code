/****************************************************************************
** DP2317_MF6600W_V0100.c
**
** Copyright (c) Siargo Ltd. 2025
** All Rights Reserved.
**
** BY FY/LYY
**
** 产品应用程序，硬件初始化、参数初始化、主循环
** Note: 
** 文件历史
** 2025-03-18 冯勇创建
*****************************************************************************/

#include "../User/Main/HeaderFileList.h"
#include "../User/Product/DP2317 MF6600W/DP2317_WCON_V0100_APP.h"

#ifdef DP2317_MF6600
//for compute buffer
u32 tmpLB;

//for voltage
u16 systemVoltage,voltageDetected[ANX],systemVref;

s16 initialTemperature;


/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void SystemHardWareInit(void)
{
	delay_init(clocktype.sysclk);
	delay_ms(50);
	_24CL256_Init();
	delay_ms(50);
	Restart_init();
#if ENABLE_USE_UART1
  Uart1_Init(9600);
	RS485_GPIO_Init();
#endif
	SPIInit(SPI_POLARITY_LOW,SPI_PHASE_2EDGE);//初始化SPI
	//LHA7928_Init();//初始化adc芯片，注意：要放在初始化SPI后
	
	SetSystemForADCSample();
	StartDMAForUart1RxdData();
	
	MBReg[INX_081] = 1;//test,设备地址
	
	StartRtcWakeUpTimer(clocktype.rtcclk);//设置2000ms rtc周期唤醒
	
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
	ReadADCSampleProcessing();//
	ReceivedDataProcessing();
	
	
	
	#if 0
	
	if(mainTimer.TimedEnd){
		// DisplayProcessing();
		mainTimer.TimedEnd = 0;
	}
		
	if(sysTiming.SampleTimedEnd)    ReadSamplingData();
	else if(sysTiming.MainTimedEnd) MeasurementProcessing();
	if(sysTiming.SampleTimedEnd)    FlowRateComputeProcessing();
		
	// for user modbus communication
  if(comCtrol.state.ReceivedData)    ReceivedDataProcessing();
  else if(comCtrol.state.SendedData) StartReceivingUserData();
	
	#endif
}

#endif

