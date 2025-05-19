#include "../User/Main/HeaderFileList.h"

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
//--------------------------------------------------------------------------------------------
#if(ENABLE_USE_UART1)
  if(huart->Instance == USART1)
  {
     __HAL_UART_CLEAR_FLAG(&huart1, UART_CLEAR_OREF | UART_CLEAR_NEF | UART_CLEAR_PEF | UART_CLEAR_FEF);
     __HAL_UART_CLEAR_IDLEFLAG(&huart1);
		 
     StartDMAForUartRxdData(&huart1);
     UartComm.state.CommError = 1;	
  }  
#endif
	
#if(ENABLE_USE_UART2)
  if(huart->Instance == USART2)
  {
     __HAL_UART_CLEAR_FLAG(&huart2, UART_CLEAR_OREF | UART_CLEAR_NEF | UART_CLEAR_PEF | UART_CLEAR_FEF);
     __HAL_UART_CLEAR_IDLEFLAG(&huart2);                       
     StartDMAForHuart1RxdData();
     Uart1Comm.state.CommError = 1;	
  }  
#endif
#if(UART3_EN)
  if(huart->Instance == USART3)
  {
     __HAL_UART_CLEAR_FLAG(&huart3, UART_CLEAR_OREF | UART_CLEAR_NEF | UART_CLEAR_PEF | UART_CLEAR_FEF);
     __HAL_UART_CLEAR_IDLEFLAG(&huart3);
		 //HAL_UART_DMAStop((UART_HandleTypeDef *)&huart3);
     StartDMAForUartRxdData(&huart3);
     UartComm.state.CommError = 1;	
  }  
#endif
}

/******************************************************************************/
//发送回调函数
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
#if(UART1_EN)
  if(huart->Instance == USART1) 
	{
		if(clocktype.state.sysclk_flag)UartComm.state.Reset=1;//更改主频，需要初始化串口
		UartComm.state.SendedData = 1;
		UartComm.state.SendingData = 0;
		UartComm.state.ReceivedData = 0;
		StartReceivingUserData();
	}
#endif
#if(UART3_EN)
		if(huart->Instance == USART3) 
	{
		UartComm.state.SendedData = 1;
		UartComm.state.SendingData = 0;
		UartComm.state.ReceivedData = 0;
		StartReceivingUserData();
	}
#endif
	
}



