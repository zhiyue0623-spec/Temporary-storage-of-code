/****************************************************************************
** Commprocess.c
**
** Copyright (c) Siargo Ltd. 2025
** All Rights Reserved.
**
** BY FY/LYY
**
** 实现实时记录流量点数据，并等待发出
** Note1: 需要定义 comCtrol
** Note2: 需要定义 ReceivesUserData()
** Note3: 需要定义 SensUserData()
** Note4: 其中__weak 函数是为了单文件调试方便，实际使用时可根据需要进行重定义
** 文件历史
** 2025-03-18 冯勇创建
*****************************************************************************/

#include "../User/Main/HeaderFileList.h"
#include "../User/Protocol/Commprocess.h"

/* ENABLE_USE_UART define start--------------------------------------------------*/
#if(ENABLE_USE_UART)
/* --------------------------------------------------------------------------------*/

#if RS485_EN
void RS485_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	
	GPIO_InitStruct.Pin = RXD_EN_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLDOWN;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(RS485_GPIO_Port, &GPIO_InitStruct);
	
	GPIO_InitStruct.Pin = TXD_EN_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLDOWN;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(RS485_GPIO_Port, &GPIO_InitStruct);
}
#endif




/* Function ------------------------------------------------------------------*/
/** StartRxd()
  * @brief  设置外设为接收状态
  * @param  none
  * @retval none
  */
void StartRxd(void)
{
  ENABLE_RXD();
  DISABLE_TXD(); 

	__NOP();
  __NOP();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  设置外设为数据发送状态
  * @param  none
  * @retval none
  */
void StartTxd(void)
{
  DISABLE_RXD();   
  ENABLE_TXD();

  __NOP();
  __NOP();
}

/* Function ------------------------------------------------------------------*/
/** StartRxd()
  * @brief  设置外设为接收状态
  * @param  none
  * @retval none
  */
void StopRxdAndTxd(void)
{
	DISABLE_RXD();
	DISABLE_TXD();
}

void ModBusCommProcessing(void)
{
	if(comCtrol.state.ReceivedData)
	{
		//comCtrol.state.ReceivedData = 0;
	
		MBBuf.TxPointer = comCtrol.TxdData;
		MBBuf.RxPointer = comCtrol.RxdData;
		MBBuf.RxdLen    = comCtrol.RxIndex;

		if(ModBusProtocolDetection())//符合MODBUS协议
		{
			ModBusDataProcessing();
			
			comCtrol.TxLenth = MBBuf.TxdLen;
			memmove( (char *)comCtrol.TxdData, (char *)MBBuf.RxPointer, comCtrol.TxLenth);
			
			if(comCtrol.state.ReceivedData)
			{
				StartSendingUserData();
			}
		}
		else
			StartReceivingUserData();

	}
	if(clocktype.state.sysclk_flag)//modbus更改系统时钟频率
	{
		if(comCtrol.state.Reset)//保证更改前的数据传输完毕
		{
			clocktype.state.sysclk_flag = 0;
			comCtrol.state.Reset = 0;
			//EEPROM_WriteHalfWord(SYSCLK_MEM_ADD,&clocktype.sysclk);
			SoftReset();
		}
	}
	if(clocktype.state.rtcclk_flag)//modbus更改rtc时间
	{
		clocktype.state.rtcclk_flag = 0;
		//EEPROM_WriteHalfWord(RTCCLK_MEM_ADD,&clocktype.rtcclk);
		StartRtcWakeUpTimer(clocktype.rtcclk);
	}
}

void SensorsCommProcessing(void)
{
	if(SensorsInfoCheck())
	{
		
	}
}


/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void StartReceivingUserData( void )
{
  comCtrol.state.SendingData  = 0;
  comCtrol.state.ReceivedData = 0;
	comCtrol.state.SendedData = 0;
	
  comCtrol.RxIndex = 0;
	#if RS485_EN
  StartRxd();
	#endif
  ReceivesUserData();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA发送
  * @param  none
  * @retval none
  */
void StartSendingUserData( void )
{
	if(comCtrol.TxLenth == 0) {
    StartReceivingUserData();
		return;
	}
	#if RS485_EN
  StartTxd();
	#endif
  SendsUserData();
}


/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void ReceivedDataProcessing(void)
{
	ModBusCommProcessing();
	
	#if 0
  comCtrol.state.ReceivedData = 0;
	
	MBBuf.TxPointer = comCtrol.TxdData;
	MBBuf.RxPointer = comCtrol.RxdData;
  MBBuf.RxdLen    = comCtrol.RxIndex;
  if(ModBusProtocolDetection())
  {
    ModBusDataProcessing();
 		comCtrol.TxLenth = MBBuf.TxdLen;
  }
  else if(ATCommandDetection()) {
    ATCommandProcessing();
  }
  else if(OtherProtocolDetection()) {
		OtherProtocolProcessing();
	}
  else {
		comCtrol.TxLenth = 0;
		#if(ENABLE_UART_DEBUG)
    comCtrol.TxLenth = comCtrol.RxIndex;
		strncpy((char *)comCtrol.TxdData, (char *)comCtrol.RxdData, comCtrol.TxLenth);
		#endif
	}
	
  //strncpy( (char *)MBBuf.TxPointer, (char *)MBBuf.RxPointer, comCtrol.TxLenth);
	if(comCtrol.TxLenth < 2) StartReceivingUserData();
  else 	                   StartSendingUserData();

  //systemProcessing &= ~COM_HANDLE;
	
	#endif
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  禁止总线接收和发送数据，关闭串口,可以重新定义，比如通过关闭电源实现低功耗
  * @param  none
  * @retval none
  */
__weak void TurnOffUserComm(void)
{
	StopRxdAndTxd();
	UartLowPowerMode();
}
	

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
__weak u8 ModBusProtocolDetection(void)
{
	 return 0;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
__weak void ModBusDataProcessing(void)
{	
	;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
__weak u8 ATCommandDetection(void)
{
  return 0;
}
/* Function ----
--------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
__weak void ATCommandProcessing(void)
{  
}
/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
__weak u8 OtherProtocolDetection(void)
{
  return 0;
}
/* Function ----
--------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
__weak void OtherProtocolProcessing(void)
{  
}

/* ENABLE_USE_UART define endif--------------------------------------------------*/
#endif





