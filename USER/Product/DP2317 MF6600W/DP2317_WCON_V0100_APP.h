#ifndef __DP2317_WCON_V0100_APP_h__
#define __DP2317_WCON_V0100_APP_h__

#include "../User/Main/HeaderFileList.h"

extern u32 tmpLB;
extern u16 systemVoltage,voltageDetected[ANX],systemVref;
extern s16 initialTemperature;



/* 函数指向定义 ------------------------------------------------------------------*/

void SystemHardWareInit(void);
void SystemPolling(void);



/* 内部2字节参数初始值定义 -------------------------------------------------------*/
#define  VRHCalib             WRegisterValue[INT_WREG_1]
#define  VRH_LOW              INT_WREG_1_ADR
#define  VRH_LOW_WIDTH        INT_WREG_WIDTH
#define  VRH_LOW_CRC          INT_WREG_CRC
#define  VRH_LOW_DEFAULT      3000
#define  INT_WREG_1_MIN       0
#define  INT_WREG_1_MAX       5000
   

#endif

