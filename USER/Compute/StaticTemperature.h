/********************************************************************************************************
**                                        HY3106常数与子程序定义头文件
**
**                                      Copyright (c) Siargo, Ltd. 2011
**                                            All Rights Reserved.
**
**-------------------------------------------------------------------------------------------------------
********************************************************************************************************/
#ifndef __StaticTemperature_h__
#define __StaticTemperature_h__

//******************************************************************************
#define STATIC_LOW_TA_DEFAULT   TEMPRETURE_OFFSET
#define STATIC_HIGH_TA_DEFAULT (TEMPRETURE_OFFSET+500)

#define RH_0_DEFAULT   8500
#define RH_50_DEFAULT  10000
// for flowrate compute
extern unsigned short staticLowTemperature, staticHighTemperature;
extern unsigned short RHLowTa, RHHighTa;
extern   signed long int RHCalibDeltaVaule, TACalibDeltaVaule, RHTemperature;
//******************************************************************************
void StaticTemperatureInit(void);
void StaticTGasCompute(void);
unsigned short ComputeRHTemperature(unsigned short RHRes);
#endif