#include "../User/Main/HeaderFileList.h"


#if SPI1_EN
/******************************************************************************/
void SPIDelay(void)
{

}

/******************************************************************************/
void SPIInit(u32 Polarity,u32 Phase)
{
	hspi1.Init.CLKPolarity = Polarity;
	hspi1.Init.CLKPhase = Phase;
	if (HAL_SPI_Init(&hspi1) != HAL_OK)
	{
	Error_Handler();
	}
	SPI1_GPIO_Init();
}

void SPI1_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	__HAL_RCC_SPI1_CLK_ENABLE();
	RCC_SPI_SCK_CLK_ENABLE();
	RCC_SPI_MISO_CLK_ENABLE();
	RCC_SPI_MOSI_CLK_ENABLE();

	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	GPIO_InitStruct.Alternate = SPI1_GPIO_AF;

	GPIO_InitStruct.Pin = SPI1_SCK_PIN;
	HAL_GPIO_Init(SPI1_SCK_GPIO_Port, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = SPI1_MISO_PIN;
	HAL_GPIO_Init(SPI1_MISO_GPIO_Port, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = SPI1_MOSI_PIN;
	HAL_GPIO_Init(SPI1_MOSI_GPIO_Port, &GPIO_InitStruct);

}

/******************************************************************************/
void EnableSPI(u8 mode)
{

}

/******************************************************************************/
void DisableSPI(void)
{

}

/******************************************************************************/
void SPIWriteData(u8 wData)
{
  SPI_Transmit(&wData, 1);
  //HAL_SPI_Transmit(&hspi1, &wData, 1, 100);
  //HAL_SPI_TransmitReceive(&hspi1, &wData, &wData, 1, 500);
}

/******************************************************************************/
u8 SPIReadData(void)
{
  u8 rData;

  SPI_Receive(&rData, 1);
  //HAL_SPI_Receive(&hspi1, &rData, 1, 100);
  //HAL_SPI_TransmitReceive(&hspi1, &rData, &rData, 1, 100);
  
  return rData;
}

/******************************************************************************/
void SPIWriteMultiData(u8 *wData, u8 size)
{
  SPI_Transmit(wData, size);
  //HAL_SPI_Transmit(&hspi1, &wData, 1, 100);
  //HAL_SPI_TransmitReceive(&hspi1, &wData, &wData, 1, 500);
}

/******************************************************************************/
void SPIReadMultiData(u8 *WData, u8 *rData, u8 size)
{
  SPI_TransmitReceive(WData, rData, size);
  //SPI_Receive(rData, size);
  //HAL_SPI_Receive(&hspi1, &rData, 1, 100);
  //HAL_SPI_TransmitReceive(&hspi1, &rData, &rData, 1, 100);
}

/******************************************************************************/
u8 SPIWriteReadData(u8 wData)
{
  u8 rData;
  
  SPI_TransmitReceive(&wData, &rData, 1);
  //HAL_SPI_TransmitReceive(&hspi1, &wData, &rData, 1, 500);
  
  return rData;
}
#endif
