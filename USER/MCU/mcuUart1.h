#ifndef __mcuUart1_h__
#define __mcuUart1_h__

#ifdef __cplusplus
extern "C" {
#endif
/* ---------------------------------------------------------------------------------*/


extern COM_HandleTypeDef UartComm;

void Uart1_Init(uint32_t baudrate);
void StartDMAForUartTxdData(UART_HandleTypeDef *huart);
void StartDMAForUartRxdData(UART_HandleTypeDef *huart);
void Uart1LowPowerMode(void);
void UartIdleError_Handler(UART_HandleTypeDef *huart);
void UartIdle_IRQHandler(UART_HandleTypeDef *huart);


 /* --------------------------------------------------------------------------------- */
#ifdef __cplusplus
}

#endif

/* __mcuUart1_H__ */
#endif

