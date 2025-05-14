#include "../User/Main/HeaderFileList.h"
#include "../User/Compute/TemperatureCorrect.h"
//==============================================================================

s16 deltaTGas;
u16 codeCoeff;

#if 0

/******************************************************************************/
void FlowRateCorrectionInit(void)
{
  //==============================================================================
  // for TA Correct
  correctTA = (s16)ReadParameterFromEEPROM(TA_CORRECT, TA_CORRECT_WIDTH, TA_CORRECT_DEFAULT);
  deltaTA   = (s16)ReadParameterFromEEPROM(TA_DELTA, TA_DELTA_WIDTH, TA_DELTA_DEFAULT);
  
  // for read caluibration temperation
  calibTemperature = (s16)ReadParameterFromEEPROM(CALIB_TEMPERATURE, CALIB_TEMPERATURE_WIDTH, CALIB_TEMPERATURE_DEFAULT); 
  
  codeCoeff = (s16)ReadParameterFromEEPROM(CODE_CORREF, CODE_CORREF_WIDTH, CODE_CORREF_DEFAULT);
  deltaTGas = (s16)ReadParameterFromEEPROM(TGAS_DELTA, TGAS_DELTA_WIDTH, TGAS_DELTA_DEFAULT);
  
  temperatureFactor = (s16)ReadParameterFromEEPROM(TEMP_FACTOR, TEMP_FACTOR_WIDTH, TEMP_FACTOR_DEFAULT);
  
  resFactor = (u16)ReadParameterFromEEPROM(RES_FACTOR, RES_FACTOR_WIDTH, RES_FACTOR_DEFAULT);
    
  GasTemperature = calibTemperature;
  
#ifndef ENABLE_MULTI_PONIT_TA_CORR
#pragma message("[**undefined**] ENABLE_MULTI_PONIT_TA_CORR")
#elif(ENABLE_MULTI_PONIT_TA_CORR)
  ReadTempCurveFromMemory();
#endif
}

/******************************************************************************/
// 计算温度代码
/* RR上的实际温度(校准前) */
s16 ComputeGasTemperature(u16 TRCode)
{
  //Y = AX^2 + BX + C
  //Y = 0.0001144*B27^2-0.7283283*B27+1111.5137938
  static const f32 CalTempeCoeffA = 0.0001144;
  static const f32 CalTempeCoeffB = -0.7283283;
  static const f32 CalTempeCoeffC = 1111.5137938;	
  
  float Temp;
  
  Temp = TRCode*TRCode*CalTempeCoeffA + TRCode*CalTempeCoeffB + CalTempeCoeffC;
  Temp = Temp * 100;
  
  return (s16)Temp;
}

/******************************************************************************/
/* 计算温度传感器系数差 */
u16 ComputeCodeCoeff(u16 TRCode, u16 CalTempe)
{
  //Y = AX^2 + BX + C  
  //0.0192705*B20^2-6.7585383*B20+2543.2075399
  static const float CalCodeCoeffA = 0.0192705;
  static const float CalCodeCoeffB = -6.7585383;
  static const float CalCodeCoeffC = 2543.2075399;	
  
  float Temp;
  
  Temp = CalTempe / 100;
  Temp = Temp*Temp*CalCodeCoeffA + Temp*CalCodeCoeffB + CalCodeCoeffC;
  Temp /= TRCode;
  Temp *= (float)CODE_COEFF_GIAN;
  
  return  (u16)Temp;	
}

/******************************************************************************/
/* 计算D9V2 温度*/
void GetTGasTemperature(void)
{
  tmpLA  = (u32)voltageDetected[RRIDX];
  tmpLA *= (u32)codeCoeff;
  tmpLA /= (u32)CODE_COEFF_GIAN;
  GasTemperature  = ComputeGasTemperature((u16)tmpLA);
  GasTemperature += deltaTGas;
  
  voltageDetected[TGAS] = GasTemperature + TEMPRETURE_OFFSET;
}

/******************************************************************************/
//modbus写命令
//温度零点 同步计算TR温度零点差值及MCU温度差值
void CorrectGasTemperature(void)
{
  // step 1 接收标准温度
  // step 2 通过标准温度、VRR内码计算需要修正到标准内码的修正因子并保存
  // step 3 用经过修正的VRR内码计算当前温度，并计算与标准温度的差值并保存
  codeCoeff = ComputeCodeCoeff(voltageDetected[RRIDX], correctTA);  //step 1
  
  tmpLA  = (u32)voltageDetected[RRIDX];
  tmpLA *= (u32)codeCoeff;
  tmpLA /= (u32)CODE_COEFF_GIAN;
  
  deltaTGas = correctTA - ComputeGasTemperature(tmpLA);
  
  tempL.Word[0] = codeCoeff;
  WriteShortParameterToEEPROM(CODE_CORREF, CODE_CORREF_WIDTH);
  
  tempL.Word[0] = deltaTGas;
  WriteShortParameterToEEPROM(TGAS_DELTA, TGAS_DELTA_WIDTH);
}

/******************************************************************************/
void TemperatureCorrection(void)
{
  if(workState.EnableD9V2 == 0) 
  {
    voltageDetected[TCOE] = 10000;
    return;
  }
    
  float tempF;

//------------------------------------------------------------------------------
#ifndef ENABLE_CORR_USE_RR_RES
#pragma message("[**undefined**] ENABLE_CORR_USE_RR_RES")
#elif(ENABLE_CORR_USE_RR_RES)
//------------------------------------------------------------------------------
  #ifndef ENABLE_MULTI_PONIT_TA_CORR
  #pragma message("[**undefined**] ENABLE_MULTI_PONIT_TA_CORR")
  #elif(ENABLE_MULTI_PONIT_TA_CORR)
  tmpSLB  = (s32)FindTAInCalibCurve(voltageDetected[CTYPE_FR]); 
  #else
  tmpSLB  = (s32)NRRCalib[TROOM];
  #endif
  
  if(tmpSLB == 0)
  {
    voltageDetected[TCOE] = 0;
    return;
  }
  
  tmpSLA  = (s32)voltageDetected[NRR];
  tmpSLA -= (s32)tmpSLB;
  tmpSLA *= (s32)temperatureFactor;
  tmpSLA *= (s32)10000;
  
  tmpSLB *= (s32)resFactor;
  tmpSLA /= tmpSLB;
  tmpSLA += (s32)10000;
//------------------------------------------------------------------------------
#else
//------------------------------------------------------------------------------
  #ifndef ENABLE_MULTI_PONIT_TA_CORR
  #pragma message("[**undefined**] ENABLE_MULTI_PONIT_TA_CORR")
  #elif(ENABLE_MULTI_PONIT_TA_CORR)
  tmpSLB  = (s32)FindTAInCalibCurve(voltageDetected[CTYPE_FR]); 
  #else
  tmpSLB  = (s32)calibTemperature;
  #endif
  
  if(tmpSLB == 0)
  {
    voltageDetected[TCOE] = 0;
    return;
  }
  
  if((tmpSLB > 13000) || (tmpSLB < 10700))
  {
     voltageDetected[TCOE] = 10000;
     return;
  }

  #ifndef ENABLE_CORR_USE_TA
  #pragma message("[**undefined**] ENABLE_CORR_USE_TA")
  #elif(ENABLE_CORR_USE_TA)
  tmpSLA  = (s32)PCBTemperature;
  #else
  tmpSLA  = (s32)GasTemperature;
  #endif

  tmpSLA -= tmpSLB;
  tmpSLA *= (s32)temperatureFactor;
  tmpSLA /= (s32)100;
  tmpSLA += (s32)10000;
#endif
//------------------------------------------------------------------------------
  
  if(tmpSLA > 12000)       tmpSLA = 12000;
  else if(tmpSLA < 8000)   tmpSLA = 8000;
  voltageDetected[TCOE] = (u16)tmpSLA;
  tempF   = (float)tmpSLA;
  tempF  /= (float)10000;
  tempF  *= (float)currentFlowRate;
  
  currentFlowRate = (u32)tempF;
}

/******************************************************************************/
void ReadTempCurveFromMemory(void)
{
  u16 I;
  
  curveTANum = (u16)ReadParameterFromEEPROM(TACURVE_NUM, TACURVE_NUM_WIDTH, TACURVE_NUM_DEFAULT); 
  for(I=0; I<curveTANum; I++)
  {
    ReadMultiByteFromEEPROM(TACURVE_DATA_BASE + I * TACURVE_DATA_WIDTH, tempDev.Byte, TACURVE_DATA_WIDTH, PARA_EEPROM);
    if(tempDev.Byte[TACURVE_DATA_CRC] == CRC8(tempDev.Byte, TACURVE_DATA_CRC))
    {
      tempDev.Byte[TACURVE_DATA_CRC] = 0;
      calibTANode[I] = tempDev.Word[1];
      calibTAVal[I] = tempDev.Word[0]; 
    }
    else
    {
      calibTAVal[I]  = 0;      
      calibTANode[I] = 0; 
    } 
  }
}

/******************************************************************************/
void FindFlowRateIndexNode(u16 flowIndex)
{
  u16 J;
  
  if((curveTANum < 3) || (curveTANum > CURVE_DATA_MAX))
  {
    flowCTypeIndex = 0xff;
    return;
  }
  
  J = curveTANum - 1;
  for(flowCTypeIndex = 1; flowCTypeIndex < J; flowCTypeIndex++)
  {
    if(calibTANode[flowCTypeIndex] > flowIndex) break;
  }
}

/******************************************************************************/
u16 FindTAInCalibCurve(u16 calibIndex)
{
  u32 I;
    
  if((curveTANum < 3) || (curveTANum > CURVE_DATA_MAX))
  {
    return 0;
  }
  
  for(I = 0; I < curveTANum - 1; I++)
  {
    if(calibTANode[I] > 32767) continue;
    if(calibTANode[I] > calibIndex) break;
  }
  
  if(I == 0) return calibTAVal[0];
 
  Secondary.NodeX  = calibIndex;
  
  if(calibTANode[I] > 32767) Secondary.NodeH  = 0;
  else                       Secondary.NodeH  = calibTANode[I];
  
  if(calibTANode[I-1] > 32767) Secondary.NodeL = 0;
  else                         Secondary.NodeL = calibTANode[I-1];
  Secondary.ValueH = calibTAVal[I];
  Secondary.ValueL = calibTAVal[I-1];
  return SecondaryCompute();
}

#endif
