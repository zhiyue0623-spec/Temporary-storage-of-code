#include "uDMA.h"


void uDMA_Init(void)
{
	/* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

	#if (uUart1_Tx_DMA_EN && uUart1_Tx_DMA_INT_EN)
		HAL_NVIC_SetPriority(uUart1_Tx_DMAchannel_IRQn, uUart1_Tx_DMA_INT_PriLevel, uUart1_Tx_DMA_INT_SubLevel);
    HAL_NVIC_EnableIRQ(uUart1_Tx_DMAchannel_IRQn);
	#else
		HAL_NVIC_DisableIRQ(uUart1_Tx_DMAchannel_IRQn);
	#endif
	#if	(uUart1_Rx_DMA_EN && uUart1_Rx_DMA_INT_EN)
		HAL_NVIC_SetPriority(uUart1_Rx_DMAchannel_IRQn, uUart1_Rx_DMA_INT_PriLevel, uUart1_Rx_DMA_INT_SubLevel);
    HAL_NVIC_EnableIRQ(uUart1_Rx_DMAchannel_IRQn);
	#else
		HAL_NVIC_DisableIRQ(uUart1_Tx_DMAchannel_IRQn);
	#endif
}



