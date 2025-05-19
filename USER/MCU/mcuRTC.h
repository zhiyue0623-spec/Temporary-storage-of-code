#ifndef __mcuRTC_h__
#define __mcuRTC_h__

#ifdef __cplusplus
extern "C" {
#endif
/* --------------------------------------------------------------------------------*/

void StartRtcWakeUpTimer(u16 time);
void StopRtcWakeUpTimer(void);
u16 GetRtcWakeUpTimerCounter(void);
void GetRtcWakeUpTimerTarget(u32 WakeUpCounter);


extern __TIMER_HandleBitTypeDef RTCTimer;	
extern Timercount_HandleTypeDef RTCTimercount;
	
 /* ----------------------------------------------------------------------------- */
#ifdef __cplusplus
}
#endif

/* __mcuRTC_h__ */
#endif 


