#ifndef __DP2317_WCON_V0100_h__
#define __DP2317_WCON_V0100_h__

/* 定义串口1映射功能 -----------------------------------------------------------*/
#define  comCtrol                        UartComm
#define  ReceivesUserData()              StartDMAForUartRxdData(&huart1)
#define  SendsUserData()                 StartDMAForUartTxdData(&huart1)
#define  UartLowPowerMode()              Uart1LowPowerMode()

/* 定义SPI映射功能 -----------------------------------------------------------*/
#define SPI_TIMEOUT   2
#define SPI_Transmit(WData, size)                   HAL_SPI_Transmit(&hspi1, WData, size, SPI_TIMEOUT);
#define SPI_TransmitReceive(pData, pRxData, size)   HAL_SPI_TransmitReceive(&hspi1, pData, pRxData, size, SPI_TIMEOUT);
#define SPI_Receive(pData, size)                    HAL_SPI_Receive(&hspi1, pData, size, SPI_TIMEOUT);



/* UART IO口定义 ----------------------------------------------------------------*/
#define UART1_TX_PIN                     GPIO_PIN_6
#define UART1_TX_GPIO_Port               GPIOB
#define UART1_TX_GPIO_AF                 GPIO_AF0_USART1
#define RCC_UART1_TX_CLK_ENABLE()				 __HAL_RCC_GPIOB_CLK_ENABLE()


#define UART1_RX_PIN                     GPIO_PIN_7
#define UART1_RX_GPIO_Port               GPIOB
#define UART1_RX_GPIO_AF                 GPIO_AF0_USART1
#define RCC_UART1_RX_CLK_ENABLE()				 __HAL_RCC_GPIOB_CLK_ENABLE()

// RS485 pin definition
#define TXD_EN_Pin                    GPIO_PIN_4
#define RXD_EN_Pin                    GPIO_PIN_5
#define RS485_GPIO_Port               GPIOB
#define ENABLE_TXD()                  HAL_GPIO_WritePin(RS485_GPIO_Port, TXD_EN_Pin, GPIO_PIN_SET)
#define DISABLE_TXD()                 HAL_GPIO_WritePin(RS485_GPIO_Port, TXD_EN_Pin, GPIO_PIN_RESET)	

#define ENABLE_RXD()                  HAL_GPIO_WritePin(RS485_GPIO_Port, RXD_EN_Pin, GPIO_PIN_RESET)
#define DISABLE_RXD()                 HAL_GPIO_WritePin(RS485_GPIO_Port, RXD_EN_Pin, GPIO_PIN_SET)	

/* I2C IO口定义 ----------------------------------------------------------------*/
#define I2C_SCL													GPIO_PIN_12
#define I2C_SDA													GPIO_PIN_11
#define I2C_GPIO												GPIOB

#define SDA_IN()                     		{I2C_GPIO->MODER&=~(3<<(11*2)); I2C_GPIO->MODER|=0<<11*2;}      //PA12输入模式
#define SDA_OUT()                    		{I2C_GPIO->MODER&=~(3<<(11*2)); I2C_GPIO->MODER|=1<<11*2;}      //PA12输出模式


// for eeprom
#define EEPROM_WP_Pin                   GPIO_PIN_10
#define EEPROM_WP_GPIO_Port             GPIOB


/* SPI IO口定义 ----------------------------------------------------------------*/
#define SPI1_SCK_PIN 										GPIO_PIN_5
#define SPI1_SCK_GPIO_Port 							GPIOA
#define RCC_SPI_SCK_CLK_ENABLE() 				__HAL_RCC_GPIOA_CLK_ENABLE();

#define SPI1_MISO_PIN 									GPIO_PIN_6
#define SPI1_MISO_GPIO_Port 						GPIOA
#define RCC_SPI_MISO_CLK_ENABLE() 			__HAL_RCC_GPIOA_CLK_ENABLE();

#define SPI1_MOSI_PIN 									GPIO_PIN_7
#define SPI1_MOSI_GPIO_Port 						GPIOA
#define RCC_SPI_MOSI_CLK_ENABLE() 			__HAL_RCC_GPIOA_CLK_ENABLE();

#define SPI1_GPIO_AF 										GPIO_AF0_SPI1

/* LHA7928 IO口定义 ----------------------------------------------------------------*/
#define ADC_CS_Pin                     	GPIO_PIN_4
#define ADC_CS_GPIO_Port               	GPIOA

#define ADC_CSB_Pin                     GPIO_PIN_1
#define ADC_CSB_GPIO_Port               GPIOB








#endif

