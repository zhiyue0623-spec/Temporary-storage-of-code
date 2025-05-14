#include "../User/Main/HeaderFileList.h"
#include "../User/MCU/mcuSPI.h"

#if SPI1_EN
void SPI_Reconfig(void)
{
	hspi1.Init.BaudRatePrescaler = clocktype.spiclk;
	if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
}

#endif

