/****************************************************************************
** mcuRTC.c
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
#include "../User/MCU/mcuRTC.h"

__TIMER_HandleBitTypeDef RTCTimer;
Timercount_HandleTypeDef RTCTimercount;

/* Function ------------------------------------------------------------------*/
/**
  * @brief  定时以ms为基准单位
  * @param  timingValue：最小125ms，250/500/1000/2000/4000ms
  * @retval none
  */
void StartRtcWakeUpTimer(u16 time)
{
	// RTC WakeUp clock = RTC_CLOCK/2
	// RTC_CLOCK = 32768
  switch(time)
	{
		case 125:  time = 2047;  break;
	  case 250:  time = 4095;  break;
	  case 500:  time = 8191;  break;
    case 1000: time = 16383; break;
    case 2000: time = 32767; break;
	  case 4000: time = 65535; break;
		default:   time = 8191;  break;
	}
	
	//HAL_RTCEx_DeactivateWakeUpTimer(&hrtc);	
	if (HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, time, RTC_WAKEUPCLOCK_RTCCLK_DIV2) != HAL_OK)
	{
			Error_Handler();
	}
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  停止RTC Wakeup定时器
  * @param  timingValue：最小125ms，250/500/1000/2000/4000ms
  * @retval none
  */
void StopRtcWakeUpTimer(void)
{
	HAL_RTCEx_DeactivateWakeUpTimer(&hrtc);	
	HAL_NVIC_DisableIRQ(RTC_TAMP_IRQn);
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  停止RTC Wakeup定时器
  * @param  timingValue：最小125ms，250/500/1000/2000/4000ms
  * @retval none
  */
u16 GetRtcWakeUpTimerCounter(void)
{
  return hrtc.Instance->WUTR;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  停止RTC Wakeup定时器
  * @param  timingValue：最小125ms，250/500/1000/2000/4000ms
  * @retval none
  */
void GetRtcWakeUpTimerTarget(u32 WakeUpCounter)
{
  hrtc.Instance->WUTR = (uint32_t)WakeUpCounter;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  Wake Up Timer callback.
  * @param  hrtc RTC handle
  * @retval None
  */
void HAL_RTCEx_WakeUpTimerEventCallback(RTC_HandleTypeDef *hrtc)
{
   RTCTimer.TimedEnd = 1;
	 RTCTimer.Flag = 1;
	 if(RTCTimercount.number == 0xFFFFFFFF)RTCTimercount.number=0;
	 RTCTimercount.number++;
}




	