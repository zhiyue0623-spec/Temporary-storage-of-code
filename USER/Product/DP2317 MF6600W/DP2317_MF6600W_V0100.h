#ifndef __DP2317_MF6600W_V0100_h__
#define __DP2317_MF6600W_V0100_h__


/* 硬件IO口定义 ----------------------------------------------------------------*/
//#define UART1_TX_PIN                     GPIO_PIN_6
//#define UART1_TX_GPIO_Port               GPIOA
//#define RCC_UART1_TX_CLK_ENABLE()				 __HAL_RCC_GPIOB_CLK_ENABLE()

//#define UART1_RX_PIN                     GPIO_PIN_7
//#define UART1_RX_GPIO_Port               GPIOA
//#define RCC_UART1_RX_CLK_ENABLE()				 __HAL_RCC_GPIOB_CLK_ENABLE()


/* 定义串口1映射功能 ----------------------------------------------------------------*/
#define  comCtrol                        Uart1Comm
#define  ReceivesUserData()              StartDMAForUart1RxdData()
#define  SendsUserData()                 StartDMAForUart1TxdData()
#define  UartLowPowerMode()              Uart1LowPowerMode()


#endif

