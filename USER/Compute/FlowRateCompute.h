/********************************************************************************************************
**                                        HY3106常数与子程序定义头文件
**
**                                      Copyright (c) Siargo, Ltd. 2011
**                                            All Rights Reserved.
**
**-------------------------------------------------------------------------------------------------------
********************************************************************************************************/
#ifndef __FlowRateCompute_h__
#define __FlowRateCompute_h__

#define CURVE_1ST       0    
#define CURVE_2ND       1    
#define CURVE_3RD       2

#define CALLIB_MAX_FR   4000000

u8 ReadCalibData(u16 addr);
//u32 GetFlowRate(u16 flowIndex);
u32 GetFlowRate(u16 flowIndex, u16 curveType);
void FlowRateAlarmJudgment(void);
bool FlowRateModeDetect(void);
#endif