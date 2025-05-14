/****************************************************************************
** mcuLowPower.c
**
** Copyright (c) Siargo Ltd. 2025
** All Rights Reserved.
**
** BY FY/LYY
**
** 重新定义Uart1功能相关函数
** 使用时需要使能相关宏定义
** ENABLE_USE_UART1
** ENABLE_UART1_TX_USE_PA9/ENABLE_UART1_TX_USE_PB6	 
** ENABLE_UART1_RX_USE_PA10/ENABLE_UART1_RX_USE_PB7
** Note1: 
** 文件历史
** 2025-03-18 冯勇创建
//---------------------------------------------------------------------------

*****************************************************************************/

#include "../User/Main/HeaderFileList.h"
#include "../User/MCU/mcuLowPower.h"

/* Function ------------------------------------------------------------------*/
/** EnterStopMode()
  * @brief  设置外设为接收状态
  * @param  none
  * @retval none
  */
void EnterStopMode(void) 
{
	HAL_IWDG_Refresh(&hiwdg);
  HAL_PWR_EnterSTOPMode(PWR_LOWPOWERREGULATOR_ON, PWR_STOPENTRY_WFI);
	HAL_PWREx_EnableLowPowerRunMode();

//  HAL_PWR_EnableWakeUpPin(PWR_WAKEUP_PIN1); // 配置唤醒引脚
//  __HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);        // 清除唤醒标志
//  HAL_PWR_EnterSTOPMode(PWR_LOWPOWERREGULATOR_ON, PWR_STOPENTRY_WFI);
//  SystemClock_ReConfig();                   // STOP模式恢复后重新配置系统时钟
}

/* Function ------------------------------------------------------------------*/
/** ExitStopMode()
  * @brief  设置外设为接收状态
  * @param  none
  * @retval none
  */
void ExitStopMode(void)
{
	HAL_IWDG_Refresh(&hiwdg);
	SystemClock_Config(); // STOP?￡ê????′oó??D??????μí3ê±?ó
}	
