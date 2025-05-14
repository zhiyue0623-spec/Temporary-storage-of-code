/********************************************************************************************************
**                                        HY3106常数与子程序定义头文件
**
**                                      Copyright (c) Siargo, Ltd. 2011
**                                            All Rights Reserved.
**
**-------------------------------------------------------------------------------------------------------
********************************************************************************************************/
#ifndef __TemperatureCorrect_h__
#define __TemperatureCorrect_h__

#define CODE_COEFF_GIAN  10000

extern s16 deltaTGas;
extern u16 codeCoeff;

/******************************************************************************/
void FlowRateCorrectionInit(void);
s16 ComputeGasTemperature(u16 TRCode);
u16 ComputeCodeCoeff(u16 TRCode, u16 CalTempe);
void GetTGasTemperature(void);
void CorrectGasTemperature(void); 
void TemperatureCorrection(void);
void ReadTempCurveFromMemory(void);
void FindFlowRateIndexNode(u16 flowIndex);
u16 FindTAInCalibCurve(u16 calibIndex);

#endif