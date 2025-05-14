/****************************************************************************
** mcuSystemClock.c
**
** Copyright (c) Siargo Ltd. 2025
** All Rights Reserved.
**
** BY FY/LYY
**
** 重新定义系统时钟，可设置系统时钟(4-16MHz)，外设工作频率固定在4MHz
** Note: 
** 文件历史
** 2025-03-18 冯勇创建
*****************************************************************************/

#include "../User/Main/HeaderFileList.h"
#include "../User/MCU/mcuSystemClock.h"

__CLKType_HandleTypeDef clocktype = { .rtcclk = RTCCLK_1000MS,
																			.sysclk = SYSCLK_32M,
																			#if SPI1_EN
																			.spiclk = SPICLK_4M
																			#endif
};
																			


void SystemClock_Reconfig(CLKType SysFrequency)
{
	RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
	
	HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);
	
	HAL_PWR_EnableBkUpAccess();
  __HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);
	
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI
                              |RCC_OSCILLATORTYPE_LSE;
	
	RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV4;
	RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
	RCC_OscInitStruct.LSIState = RCC_LSI_ON;
	switch(SysFrequency)
	{
		case SYSCLK_4M:
			RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
			if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
			{
				Error_Handler();
			}
			RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
			RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
			RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
			RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

			if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
			{
				Error_Handler();
			}
			clocktype.sysclk = SYSCLK_4M;
			#if SPI1_EN
			clocktype.spiclk = SPICLK_4M;
			#endif
			
		break;
		case SYSCLK_32M:
			
			RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
			RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
			RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
			RCC_OscInitStruct.PLL.PLLN = 8;
			RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
			RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV4;
		if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
		{
			Error_Handler();
		}
		RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
		RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
		RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
		RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

		if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
		{
			Error_Handler();
		}
		HAL_RCC_MCOConfig(RCC_MCO1, RCC_MCO1SOURCE_SYSCLK, RCC_MCODIV_1);
		clocktype.sysclk = SYSCLK_32M;
		#if SPI1_EN
		clocktype.spiclk = SPICLK_32M;
		#endif
		
		break;
		default:
			SystemClock_Reconfig(SYSCLK_4M);
		break;
		
		DeviceInit();
		
	}
}



void SoftReset(void) 
{ 
	__disable_irq();      // 关闭全部中断
 
	NVIC_SystemReset();// 复位 
} 

void DeviceInit(void)
{
	#if SPI1_EN
	SPI_Reconfig();
	#endif
	MX_USART1_UART_Init();
	Uart1_Init(9600);
}

