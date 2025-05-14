#include "../main/SystemInclude.h"

// for flowrate compute
unsigned short staticLowTemperature, staticHighTemperature;
unsigned short RHLowTa, RHHighTa;
  signed long int RHCalibDeltaVaule, TACalibDeltaVaule, RHTemperature;
    
//******************************************************************************
void StaticTemperatureInit(void)
{
   staticLowTemperature  = ReadShortParameterFromEEPROM(STATIC_LOW_TA, STATIC_LOW_TA_WIDTH, STATIC_LOW_TA_DEFAULT);   
   staticHighTemperature = ReadShortParameterFromEEPROM(STATIC_HIGH_TA, STATIC_HIGH_TA_WIDTH, STATIC_HIGH_TA_DEFAULT);
     
   RHLowTa = ReadShortParameterFromEEPROM(RH_0, RH_0_WIDTH, RH_0_DEFAULT);
   RHHighTa = ReadShortParameterFromEEPROM(RH_50, RH_50_WIDTH, RH_50_DEFAULT);
        
   // 计算温度使用（RH温度，GAS温度）
   //RHCalibDeltaVaule = (unsigned long int)RHHighTa-(unsigned long int)RHLowTa;
   //TACalibDeltaVaule = (unsigned long int)staticHighTemperature-(unsigned long int)staticLowTemperature;
/*
   tmpSLA  = (unsigned long int)NRHRoom-(unsigned long int)RHLowTa;
   tmpSLA *= TACalibDeltaVaule;
   tmpSLA /= RHCalibDeltaVaule;
   tmpSLA += (unsigned long int)staticLowTemperature;
   voltageDetected[TRH] = (unsigned short)tmpSLA;
*/
}

//******************************************************************************
unsigned short ComputeRHTemperature(unsigned short RHRes)
{
   signed long int computeBuf;
   
   RHCalibDeltaVaule = (unsigned long int)RHHighTa-(unsigned long int)RHLowTa;
   TACalibDeltaVaule = (unsigned long int)staticHighTemperature-(unsigned long int)staticLowTemperature;
   
   computeBuf  = (unsigned long int)RHRes-(unsigned long int)RHLowTa;
   computeBuf *= TACalibDeltaVaule;
   computeBuf /= RHCalibDeltaVaule;
   computeBuf += (unsigned long int)staticLowTemperature;
   
   return (unsigned short)computeBuf;
}

//******************************************************************************
void StaticTGasCompute(void)
{
   voltageDetected[TRH] = ComputeRHTemperature(voltageDetected[NRH]);
   
   RHCalibDeltaVaule = (unsigned long int)NRHHigh-(unsigned long int)NRHLow;
   TACalibDeltaVaule = (unsigned long int)staticHighTemperature-(unsigned long int)staticLowTemperature;
   
   tmpSLA  = (unsigned long int)voltageDetected[NRH]-(unsigned long int)NRHLow;
   tmpSLA *= TACalibDeltaVaule;
   tmpSLA /= RHCalibDeltaVaule;
   tmpSLA += (unsigned long int)staticLowTemperature;
   voltageDetected[TGAS] = (unsigned short)tmpSLA;
   
   GasTemperature  = (unsigned short)voltageDetected[TGAS];
   GasTemperature -= (unsigned short)TEMPRETURE_OFFSET;
}