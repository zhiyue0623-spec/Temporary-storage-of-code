#ifndef __mcuTimer_h__
#define __mcuTimer_h__

extern __TIMER_HandleBitTypeDef Timer6, Timer7;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);

void StartTimer6Timing(u16 timingValue);
void ResetTimer6(u16 timingValue);
void StopTimer6(u16 timingValue);
void DisableTimer6Interrupt(void);
__weak void Timer6Processing(void);

void StartTimer7Timing(u16 timingValue);
void ResetTimer7(u16 timingValue);
void DisableTimer7Interrupt(void);
void StopTimer7(void);
__weak void Timer7Processing(void);




#endif


