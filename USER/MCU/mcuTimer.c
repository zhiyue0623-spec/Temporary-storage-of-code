/****************************************************************************
** mcuTimer.c
**
** Copyright (c) Siargo Ltd. 2025
** All Rights Reserved.
**
** BY FY/LYY
**
** 定时器设置
** Note: 
** 文件历史
** 2025-03-18 冯勇创建
*****************************************************************************/

#include "../User/Main/HeaderFileList.h"
#include "../User/MCU/mcuTimer.h"

__TIMER_HandleBitTypeDef Timer6, Timer7;

u32 timecounttemp=0;

/* Function ------------------------------------------------------------------*/
/**
  * @brief  定时以ms为基准单位
  * @param  timingValue：最小1ms，最大125ms
  * @retval none
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if(htim->Instance == TIM6) {
		Timer6.TimedEnd = 1;
		timecounttemp++;
		//Timer6Processing();
		//return;
	}
  
  if(htim->Instance == TIM7) {
		Timer7.TimedEnd = 1;
		Timer7Processing();
    //return;
	}
}
	
/* Function ------------------------------------------------------------------*/
/**
  * @brief  定时以ms为基准单位
  * @param  timingValue：最小1ms，最大125ms
  * @retval none
  */
void StartTimer6Timing(u16 timingValue)
{
	TIM_MasterConfigTypeDef sMasterConfig = {0};
		
  timingValue *= 400;
  htim6.Instance = TIM6;
  htim6.Init.Prescaler = 9;                    // Prescaler + 1
  htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim6.Init.Period = timingValue-1;
  htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
  {
    Error_Handler();
  }
	
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_ENABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  
  __HAL_TIM_CLEAR_IT(&htim6, TIM_IT_UPDATE);
  HAL_TIM_Base_Start_IT(&htim6);
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  定时以ms为基准单位
  * @param  timingValue：最小1ms，最大125ms
  * @retval none
  */
void ResetTimer6(u16 timingValue)
{
  htim6.Instance->ARR = timingValue*400-1;// 
  htim6.Instance->CNT = 0;
  htim6.Instance->EGR |= TIM_EGR_UG; 
  __HAL_TIM_CLEAR_IT(&htim6, TIM_IT_UPDATE);
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  停止定时器
  * @param  
  * @retval none
  */
void StopTimer6(u16 timingValue)
{
  HAL_TIM_Base_Stop_IT(&htim6);
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  禁止Timer6中断
  * @param  none
  * @retval none
  */
void DisableTimer6Interrupt(void)
{
  __HAL_TIM_CLEAR_IT(&htim6, TIM_IT_UPDATE);
  HAL_TIM_Base_Stop_IT(&htim6);
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  Timer6中断处理程序，可重定义，此处主要用于测试
  * @param  none
  * @retval none
  */
__weak void Timer6Processing(void)
{
	 HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_2);
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  定时以ms为基准单位
  * @param  timingValue：最小1ms，最大4000ms
  * @retval none
  */
void StartTimer7Timing(u16 timingValue)
{
  TIM_MasterConfigTypeDef sMasterConfig = {0};
		
  timingValue *= 400;

  htim7.Instance = TIM7;
  htim7.Init.Prescaler = 9;                    // Prescaler + 1
  htim7.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim7.Init.Period = timingValue-1;
  htim7.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
  {
    Error_Handler();
  }
	
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim7, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  
  __HAL_TIM_CLEAR_IT(&htim7, TIM_IT_UPDATE);
  HAL_TIM_Base_Start_IT(&htim7);
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  定时以ms为基准单位
  * @param  timingValue：最小1ms，最大125ms
  * @retval none
  */
void ResetTimer7(u16 timingValue)
{
  htim7.Instance->ARR = timingValue*400-1;// 
  htim7.Instance->CNT = 0;
  htim7.Instance->EGR |= TIM_EGR_UG; 
  __HAL_TIM_CLEAR_IT(&htim7, TIM_IT_UPDATE);
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  禁止Timer7中断
  * @param  none
  * @retval none
  */
void DisableTimer7Interrupt(void)
{
  __HAL_TIM_CLEAR_IT(&htim7, TIM_IT_UPDATE);
  HAL_TIM_Base_Stop_IT(&htim7);
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  停止定时器
  * @param  
  * @retval none
  */
void StopTimer7(void)
{
  HAL_TIM_Base_Stop_IT(&htim7);
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  Timer7中断处理程序，可重定义，此处主要用于测试
  * @param  none
  * @retval none
  */
__weak void Timer7Processing(void)
{
	 HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_15);
}

