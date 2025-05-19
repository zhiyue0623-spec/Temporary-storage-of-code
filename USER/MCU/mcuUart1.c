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
#include "../User/MCU/mcuUart1.h"

//DMA_HandleTypeDef 	hdma_usart1_rx;
//DMA_HandleTypeDef 	hdma_usart1_tx;
COM_HandleTypeDef 	UartComm;


void Uart1_Init(uint32_t baudrate)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;	
  //GPIO_InitStruct.Alternate = GPIO_AF1_USART1;	
	
	RCC_UART1_TX_CLK_ENABLE();
  GPIO_InitStruct.Pin = UART1_TX_PIN;
  GPIO_InitStruct.Alternate = UART1_TX_GPIO_AF;	
  HAL_GPIO_Init(UART1_TX_GPIO_Port, &GPIO_InitStruct);	
	
	RCC_UART1_RX_CLK_ENABLE();
  GPIO_InitStruct.Pin = UART1_RX_PIN;
  GPIO_InitStruct.Alternate = UART1_RX_GPIO_AF;	
  HAL_GPIO_Init(UART1_RX_GPIO_Port, &GPIO_InitStruct);	
		
	huart1.Instance = USART1;
  huart1.Init.BaudRate = baudrate;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
	if (HAL_UART_Init(&huart1) != HAL_OK)
	{
		
	}	
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA发送
  * @param  none
  * @retval none
  */
void StartDMAForUartTxdData(UART_HandleTypeDef *huartx)
{
  if(UartComm.TxLenth == 0) return;
 
	UartComm.state.ReceivedData = 0;
	UartComm.state.SendingData = 1;
  HAL_UART_Transmit_DMA(huartx, UartComm.TxdData, UartComm.TxLenth);
  UartComm.TxLenth = 0;
	
	// 关闭DMA一半中断
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void StartDMAForUartRxdData(UART_HandleTypeDef *huartx)
{
	UartComm.RxIndex = 0;
	UartComm.state.ReceivedData = 0;
	//__HAL_DMA_DISABLE_IT(&hdma_usart3_rx,DMA_IT_HT);
	__HAL_UART_CLEAR_IDLEFLAG(&huart3);	
	__HAL_UART_ENABLE_IT(huartx, UART_IT_IDLE);
	HAL_UART_Receive_DMA(huartx,UartComm.RxdData,RXD_MAX_DATA);
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void Uart1LowPowerMode(void)
{

}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void UartIdleError_Handler(UART_HandleTypeDef *huart)
{

}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void UartIdle_IRQHandler(UART_HandleTypeDef *huartx)
{
		if(huartx == &huart1)
		{
			UartComm.RxIndex = RXD_MAX_DATA - __HAL_DMA_GET_COUNTER(&hdma_usart1_rx); // 获取字节数	
		}
		if(huartx == &huart4)
		{
			UartComm.RxIndex = RXD_MAX_DATA - __HAL_DMA_GET_COUNTER(&hdma_usart4_rx); // 获取字节数	
		}
		if(huartx == &huart3)
		{
			UartComm.RxIndex = RXD_MAX_DATA - __HAL_DMA_GET_COUNTER(&hdma_usart3_rx); // 获取字节数	
		}
		HAL_UART_DMAStop(huartx);
	 if(UartComm.RxIndex > 0) {
     __HAL_UART_DISABLE_IT(huartx, UART_IT_IDLE);
     UartComm.state.ReceivedData = 1;
	 }
	 else {
			StartDMAForUartRxdData(huartx);
	 }
}

void HAL_UARTEx_RTOCallback(UART_HandleTypeDef *huart)
{
  if(huart->Instance == WIRELESS_UART.Instance){
		WIRELESS_UART_PeriodElapsedCallback(); 
	}
}
