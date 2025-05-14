#include "../User/Main/HeaderFileList.h"
#include "../User/Compute/UnitConverter.h"


long double lastUnit, currentUnit;

#if 0

/******************************************************************************/
void CombinedUnitByFlowRate(void)
{
  flowUnit &= ~UNIT_MASK;
  switch(flowDisUnit)
  {
  #ifndef ENABLE_SCCM_SL 
  #pragma message("**[undefined]** ENABLE_SCCM_SL")
  #elif(ENABLE_SCCM_SL)
  case SCCM: flowUnit |= SCCM_SL; break;
  #endif
  
  case SLPM:
    if(AccDisUnit == SL)       flowUnit |= SLPM_SL;
    else if(AccDisUnit == NM3) flowUnit |= SLPM_NM3;
    else                       flowUnit |= SLPM_NM3;
    break;
    
  #ifndef ENABLE_NCMH_NM3 
  #pragma message("**[undefined]** ENABLE_NCMH_NM3")
  #elif(ENABLE_NCMH_NM3)
  case NCMH: flowUnit |= NCMH_NM3; break;
  #endif
  
  #ifndef ENABLE_SCFM_SCF 
  #pragma message("**[undefined]** ENABLE_SCFM_SCF")
  #elif(ENABLE_SCFM_SCF)
  case SCFM: flowUnit |= SCFM_SCF; break;
  #endif
    
  #ifndef ENABLE_KGH_KG 
  #pragma message("**[undefined]** ENABLE_KGH_KG")
  #elif(ENABLE_KGH_KG)
  case KGH:  flowUnit |= KGH_KG;   break;
  #endif
  
  #ifndef ENABLE_SCFH_SCF 
  #pragma message("**[undefined]** ENABLE_SCFH_SCF")
  #elif(ENABLE_SCFH_SCF)
  case SCFH: flowUnit |= SCFH_SCF; break;
  #endif
  }
}

/******************************************************************************/
void CombinedUnitByACC(void)
{
  flowUnit &= ~UNIT_MASK;
  switch(AccDisUnit)
  {
  case SL:
    if(flowDisUnit == SLPM)      flowUnit |= SLPM_SL;
    else if(flowDisUnit == NM3)  flowUnit |= SLPM_NM3;
    
    #ifndef ENABLE_SCCM_SL 
    #pragma message("**[undefined]** ENABLE_SCCM_SL")
    #elif(ENABLE_SCCM_SL)
    else if(flowDisUnit == SCCM) flowUnit |= SCCM_SL;
    #endif
    else flowUnit |= SLPM_NM3;
    break;
    
  case NM3: 
    if(flowDisUnit == SLPM)     flowUnit |= SLPM_NM3;
    #ifndef ENABLE_NCMH_NM3 
    #pragma message("**[undefined]** ENABLE_NCMH_NM3")
    #elif(ENABLE_NCMH_NM3)
    else if(flowDisUnit == NM3) flowUnit |= NCMH_NM3;
    #endif
    else flowUnit |= SLPM_NM3;
    break;
  
  case SCF: 
    #ifndef ENABLE_SCFM_SCF 
    #pragma message("**[undefined]** ENABLE_SCFM_SCF")
    #elif(ENABLE_SCFM_SCF)
    flowUnit |= SCFM_SCF;
    #endif
    
    #ifndef ENABLE_SCFH_SCF 
    #pragma message("**[undefined]** ENABLE_SCFH_SCF")
    #elif(ENABLE_SCFH_SCF)
    flowUnit |= SCFH_SCF;
    #endif
    break;
    
  #ifndef ENABLE_KGH_KG 
  #pragma message("**[undefined]** ENABLE_KGH_KG")
  #elif(ENABLE_KGH_KG)
  case KGH:  flowUnit |= KGH_KG;   break;
  #endif
  }
}

/******************************************************************************/
u8 JudgeflowUserUnit(u16 judgeUnit)
{
  switch(judgeUnit)
  {
#ifndef ENABLE_SCCM 
#pragma message("**[undefined]** ENABLE_SCCM")
#elif(ENABLE_SCCM)
  case SCCM: return 1;    
#endif
  
#ifndef ENABLE_SLPM 
#pragma message("**[undefined]** ENABLE_SLPM")
#elif(ENABLE_SLPM)
  case SLPM: return 1;  
#endif
  
#ifndef ENABLE_NCMH 
#pragma message("**[undefined]** ENABLE_NCMH")
#elif(ENABLE_NCMH)
  case NCMH: return 1;  
#endif
  
#ifndef ENABLE_SCFM
#pragma message("**[undefined]** ENABLE_SCFM")
#elif(ENABLE_SCFM)
  case SCFM: return 1; 
#endif
  
#ifndef ENABLE_SCFH
#pragma message("**[undefined]** ENABLE_SCFH")
#elif(ENABLE_SCFH)
  case SCFH: return 1; 
#endif
    
#ifndef ENABLE_KGH
#pragma message("**[undefined]** ENABLE_KGH")
#elif(ENABLE_KGH)
  case KGH:  return 1; 
#endif
  
  default:  return 0; 
  }
}

/******************************************************************************/
u8 JudgeflowUserMetricUnit(u16 judgeUnit)
{
  switch(judgeUnit)
  {
#ifndef ENABLE_SCCM 
#pragma message("**[undefined]** ENABLE_SCCM")
#elif(ENABLE_SCCM)
  case SCCM: return 1;    
#endif
  
#ifndef ENABLE_SLPM 
#pragma message("**[undefined]** ENABLE_SLPM")
#elif(ENABLE_SLPM)
  case SLPM: return 1;  
#endif
  
#ifndef ENABLE_NCMH 
#pragma message("**[undefined]** ENABLE_NCMH")
#elif(ENABLE_NCMH)
  case NCMH: return 1;  
#endif
    
//#ifndef ENABLE_KGH
//#pragma message("**[undefined]** ENABLE_KGH")
//#elif(ENABLE_KGH)
//  case KGH:  return 1; 
//#endif
  
  default:  return 0; 
  }
}

/******************************************************************************/
u8 JudgeflowAccUnit(u16 judgeUnit)
{
  switch(judgeUnit)
  {
#ifndef ENABLE_ML 
#pragma message("**[undefined]** ENABLE_ML")
#elif(ENABLE_ML)
  case ML: return 1;    
#endif
  
#ifndef ENABLE_SL 
#pragma message("**[undefined]** ENABLE_SL")
#elif(ENABLE_SL)
  case SL: return 1;  
#endif
  
#ifndef ENABLE_NM3 
#pragma message("**[undefined]** ENABLE_NM3")
#elif(ENABLE_NM3)
  case NM3: return 1;  
#endif
  
#ifndef ENABLE_SCF 
#pragma message("**[undefined]** ENABLE_SCF")
#elif(ENABLE_SCF)
  case SCF: return 1; 
#endif
  
#ifndef ENABLE_KG
#pragma message("**[undefined]** ENABLE_KG")
#elif(ENABLE_KG)
  case KG:  return 1; 
#endif
  
  default:  return 0; 
  }
}

/******************************************************************************/
u8 JudgeflowAccMetricUnit(u16 judgeUnit)
{
  switch(judgeUnit)
  {
#ifndef ENABLE_ML 
#pragma message("**[undefined]** ENABLE_ML")
#elif(ENABLE_ML)
  case ML: return 1;    
#endif
  
#ifndef ENABLE_SL 
#pragma message("**[undefined]** ENABLE_SL")
#elif(ENABLE_SL)
  case SL: return 1;  
#endif
  
#ifndef ENABLE_NM3 
#pragma message("**[undefined]** ENABLE_NM3")
#elif(ENABLE_NM3)
  case NM3: return 1;  
#endif
  
#ifndef ENABLE_KG
#pragma message("**[undefined]** ENABLE_KG")
#elif(ENABLE_KG)
  case KG:  return 1; 
#endif
  
  default:  return 0; 
  }
}

/******************************************************************************/
u8 JudgeflowUnit(u16 judgeUnit)
{
  switch(judgeUnit & UNIT_MASK)
  {
    //--------------------------------------------------------------------------
#ifndef ENABLE_SCCM_SL
#pragma message("**[undefined]** ENABLE_SCCM_SL")
#elif(ENABLE_SCCM_SL)
  case SCCM_SL:    
    flowDisUnit    = SCCM; 
    flowComUnit    = SCCM;      
    
    AccDisUnit     = SL;    
    AccComputeUnit = SL; 
    AccComUnit     = SL;  
    break;
#endif
    
  //-------------------------------------------------------------------------- 
#ifndef ENABLE_SLPM_NM3
#pragma message("**[undefined]** ENABLE_SLPM_NM3")
#elif(ENABLE_SLPM_NM3)
  case SLPM_NM3:
    flowDisUnit    = SLPM;  
    flowComUnit    = SLPM;     
    
    AccDisUnit     = NM3;    
    AccComputeUnit = NM3; 
    AccComUnit     = NM3; 
    break;
#endif
  
  //--------------------------------------------------------------------------
#ifndef ENABLE_NCMH_NM3
#pragma message("**[undefined]** ENABLE_NCMH_NM3")
#elif(ENABLE_NCMH_NM3)   
  case NCMH_NM3:  
    flowDisUnit = NCMH;  
    #ifndef ENABLE_FIXED_UART_FR
    #pragma message("**[undefined]** ENABLE_FIXED_UART_FR")
    #elif(ENABLE_FIXED_UART_FR)
    flowComUnit = SLPM;
    #else
    flowComUnit = NCMH;
    #endif    
    
    AccDisUnit     = NM3;    
    AccComputeUnit = NM3; 
    AccComUnit     = NM3;  
    break;
#endif
  
  //--------------------------------------------------------------------------
#ifndef ENABLE_SCFM_SCF
#pragma message("**[undefined]** ENABLE_SCFM_SCF")
#elif(ENABLE_SCFM_SCF)   
  case SCFM_SCF: 
    flowDisUnit    = SCFM;  
    flowComUnit    = SCFM;  
    
    AccDisUnit     = SCF;    
    AccComputeUnit = SCF; 
    AccComUnit     = SCF;  
    break;
#endif
    
  //--------------------------------------------------------------------------
#ifndef ENABLE_KGH_KG
#pragma message("**[undefined]** ENABLE_KGH_KG")
#elif(ENABLE_KGH_KG) 
  case KGH_KG: 
    flowDisUnit    = KGH;  
    flowComUnit    = KGH;  
    
    AccDisUnit     = KG;    
    AccComputeUnit = KG; 
    AccComUnit     = KG;  
    break;
#endif
  
  //-------------------------------------------------------------------------- 
#ifndef ENABLE_SLPM_SL
#pragma message("**[undefined]** ENABLE_SLPM_SL")
#elif(ENABLE_SLPM_SL)
  case SLPM_SL:  
    flowDisUnit    = SLPM;  
    flowComUnit    = SLPM;  
    
    AccDisUnit     = SL;    
    AccComputeUnit = ACC_STD_UINT; 
    
    #ifndef ENABLE_FIXED_UART_FR
    #pragma message("**[undefined]** ENABLE_FIXED_UART_FR")
    #elif(ENABLE_FIXED_UART_FR)
    AccComUnit     = ACC_STD_UINT;  
    #else
    AccComUnit     = SL;  
    #endif
    break;
#endif
  
  //--------------------------------------------------------------------------
#ifndef ENABLE_SCFH_SCF
#pragma message("**[undefined]** ENABLE_SCFH_SCF")
#elif(ENABLE_SCFH_SCF)   
  case SCFH_SCF: 
    flowDisUnit    = SCFH;  
    flowComUnit    = SCFH;  
    
    AccDisUnit     = SCF;    
    AccComputeUnit = SCF; 
    AccComUnit     = SCF;  
    break;
#endif
  
  default: return 1;
  }
  
  return 0;
}

/******************************************************************************/
u32 ConvertFlowrate(u32 flowRateBuf, u16 targetUnit, u16 originalUnit)
{
  if(targetUnit == originalUnit) return flowRateBuf;
    
  long double flowRateTemp;
  switch(originalUnit)
  {
  case SCCM: lastUnit = (long double)ONE_SCCM_TO_STD_FR; break; 
  case SLPM: lastUnit = (long double)ONE_SLPM_TO_STD_FR; break; 
  case NCMH: lastUnit = (long double)ONE_NCMH_TO_STD_FR; break; 
  case SCFM: lastUnit = (long double)ONE_SCFM_TO_STD_FR; break; 
  //----------------------------------------------------------------------------
  case KGH:
  #ifndef ENABLE_USER_INPUT_MASS_DENSITY
  #pragma message("[**undefined**] ENABLE_USER_INPUT_MASS_DENSITY")
  #elif(ENABLE_USER_INPUT_MASS_DENSITY)
     lastUnit  = (long double)ONE_NCMH_TO_STD_FR*1000;
     lastUnit /= (long double)massDensity; 
  #else
     lastUnit = (long double)ONE_KGH_TO_STD_FR;        
  #endif
     break;
  //----------------------------------------------------------------------------
  case SCFH: lastUnit = (long double)ONE_SCFH_TO_STD_FR; break; 
  default: 
     lastUnit = 1;
     break;
  }
  
  switch(targetUnit)
  {
  case SCCM: flowRateTemp = (long double)ONE_STD_FR_TO_SCCM; break; 
  case SLPM: flowRateTemp = (long double)ONE_STD_FR_TO_SLPM; break; 
  case NCMH: flowRateTemp = (long double)ONE_STD_FR_TO_NCMH; break; 
  case SCFM: flowRateTemp = (long double)ONE_STD_FR_TO_SCFM; break; 
  //----------------------------------------------------------------------------
  case KGH: 
  #ifndef ENABLE_USER_INPUT_MASS_DENSITY
  #pragma message("[**undefined**] ENABLE_USER_INPUT_MASS_DENSITY")
  #elif(ENABLE_USER_INPUT_MASS_DENSITY)
     flowRateTemp  = (long double)ONE_STD_FR_TO_NCMH;
     flowRateTemp *= (long double)massDensity;                                  // for kg/h
     flowRateTemp /= 1000;
  #else
     flowRateTemp = (long double)ONE_STD_FR_TO_KGH;        
  #endif
  break;
  //----------------------------------------------------------------------------
  case SCFH: flowRateTemp = (long double)ONE_STD_FR_TO_SCFH; break; 
  default:  
    flowRateTemp = 1;
    break;
  }

  flowRateTemp *= (long double)lastUnit;
  flowRateTemp *= (long double)flowRateBuf;
  
  return (u32)flowRateTemp;
}

/******************************************************************************/
u32 UpdateNewMassDensity(u32 updateFlow, u16 newMassDensity)
{
  long double tempFloat;
  
  tempFloat  = (long double)newMassDensity;
  tempFloat /= (long double)massDensity;
  tempFloat *= (long double)updateFlow;
 
  return (u32)tempFloat;
}

/******************************************************************************/
void ConvertAllFlowWithNewMassDensity(u16 newMassDensity)
{
  if(flowComUnit != KGH) return;
  if(newMassDensity == massDensity) return;
    
  tempDev.DWord[0] = UpdateNewMassDensity(maxFlowRate, newMassDensity);
  maxFlowRate      = WriteParameterToEEPROM(MAX_FLOW, MAX_FLOW_WIDTH);
  tempL.DWord      = maxFlowRate;
  maxFlowRateH = tempL.Word[1]; 
  maxFlowRateL = tempL.Word[0]; 

  tempDev.DWord[0]   = UpdateNewMassDensity(alarmUpperFlowRate, newMassDensity);
  alarmUpperFlowRate = WriteParameterToEEPROM(HIGH_FLOW_ALARM, HIGH_FLOW_ALARM_WIDTH);
        
  tempDev.DWord[0]   = UpdateNewMassDensity(alarmLowerFlowRate, newMassDensity); 
  alarmLowerFlowRate = WriteParameterToEEPROM(LOW_FLOW_ALARM, LOW_FLOW_ALARM_WIDTH);
}

/******************************************************************************/
void ConvertAllFlowRateAndSave(u16 NewFlowUnit)
{
  u32 I;
  long double totalFlowRateCompute;
  u32 originalFlowUnit, originalAccComputeUnit;
  
  #ifndef ENABLE_PRESS_UNIT_SET
  #pragma message("**[undefined]** ENABLE_PRESS_UNIT_SET")
  #elif(ENABLE_PRESS_UNIT_SET)   
  if(JudgePressUnit(NewFlowUnit)) return;
  #endif
  
  originalFlowUnit       = flowComUnit;
  originalAccComputeUnit = AccComputeUnit;
  if(JudgeflowUnit(NewFlowUnit)) return;
  
  #ifndef ENABLE_CHN_DISPLAY_FIXED_ACC_UNIT
  #pragma message("[**undefined**] ENABLE_CHN_DISPLAY_FIXED_ACC_UNIT")
  #elif(ENABLE_CHN_DISPLAY_FIXED_ACC_UNIT)
  if((language == CHINESE) && (AccComputeUnit != ACC_STD_UINT))
  {
     JudgeflowUnit(flowUnit);
     return;
  }
//  {
//    if(originalAccComputeUnit != AccComputeUnit)
//    {
//      JudgeflowUnit(flowUnit);
//      return;
//    }
//  }
  #endif

  disable_interrupts();
  // flowUnit
  // max flowRate
  maxFlowRate = ConvertFlowrate(maxFlowRate, flowComUnit, originalFlowUnit);
  tempDev.DWord[0] = maxFlowRate;
  maxFlowRate = WriteParameterToEEPROM(MAX_FLOW, MAX_FLOW_WIDTH);
  tempL.DWord = maxFlowRate;
  maxFlowRateH = tempL.Word[1]; 
  maxFlowRateL = tempL.Word[0]; 

  alarmUpperFlowRate = ConvertFlowrate(alarmUpperFlowRate, flowComUnit, originalFlowUnit); 
  tempDev.DWord[0]   = alarmUpperFlowRate; 
  alarmUpperFlowRate = WriteParameterToEEPROM(HIGH_FLOW_ALARM, HIGH_FLOW_ALARM_WIDTH);
        
  alarmLowerFlowRate = ConvertFlowrate(alarmLowerFlowRate, flowComUnit, originalFlowUnit); 
  tempDev.DWord[0]   = alarmLowerFlowRate; 
  alarmLowerFlowRate = WriteParameterToEEPROM(LOW_FLOW_ALARM, LOW_FLOW_ALARM_WIDTH);

  // correct data
  for(I = 0; I < (u16)dcoefNum; I++)
  {
    dcoefNode[I] = ConvertFlowrate(dcoefNode[I], flowComUnit, originalFlowUnit);  
    StoreDevCoefNodeAndValue(I);
  }
  
  // Convert ACC FlowRate
  // to STD flowunit
  if(originalAccComputeUnit != AccComputeUnit)
  {
    // 校准流量为SLPM时，总量为NM3,6位小数
    switch(originalAccComputeUnit)
    {
    //case ML:  lastUnit = (long double)ONE_ML_TO_STD_ACC;  break; 
    case SL:  lastUnit = (long double)ONE_SL_TO_STD_ACC;  break; 
    case NM3: lastUnit = (long double)ONE_NCM_TO_STD_ACC; break; 
    case SCF: lastUnit = (long double)ONE_SCF_TO_STD_ACC; break; 

    //--------------------------------------------------------------------------
    case KG: 
    #ifndef ENABLE_USER_INPUT_MASS_DENSITY
    #pragma message("[**undefined**] ENABLE_USER_INPUT_MASS_DENSITY")
    #elif(ENABLE_USER_INPUT_MASS_DENSITY)
       lastUnit  = 1000.0/(long double)massDensity;   // massDensity: 放大1000倍
    #else
       lastUnit = (long double)ONE_KG_TO_STD_ACC;  
    #endif
       break; 

  //----------------------------------------------------------------------------
  
    default:  
      lastUnit = 1; 
      break;      
    }
    
    // to User FlowUnit
    switch(AccComputeUnit)
    {
    //case ML:  totalFlowRateCompute = (long double)ONE_STD_ACC_TO_ML;  break; 
    case SL:  
      totalFlowRateCompute = (long double)ONE_STD_ACC_TO_SL;  
      break; 
    
    case NM3: 
      totalFlowRateCompute = (long double)ONE_STD_ACC_TO_NCM; 
      break; 
      
    case SCF: 
      totalFlowRateCompute = (long double)ONE_STD_ACC_TO_SCF; 
      break; 
      
    //--------------------------------------------------------------------------
    case KG: 
    #ifndef ENABLE_USER_INPUT_MASS_DENSITY
    #pragma message("[**undefined**] ENABLE_USER_INPUT_MASS_DENSITY")
    #elif(ENABLE_USER_INPUT_MASS_DENSITY)
       totalFlowRateCompute  = 0.001;
       totalFlowRateCompute *= ((long double)massDensity); 
    #else
       totalFlowRateCompute = (long double)ONE_STD_ACC_TO_KG; 
    #endif
       break; 
       
    //--------------------------------------------------------------------------  
    default:  
      totalFlowRateCompute = 1;
      break;
    }
    
    ReleaseTotalToDisArray();
    ReleaseToIntAndDecimalBuf(); 
    totalFlowRateCompute *= (long double)flowTotalBuffer;
    totalFlowRateCompute *= lastUnit;
    flowTotalBuffer = (u64)totalFlowRateCompute;

    // convert HEX TO BCD
    tmpQWordA  = flowTotalBuffer;
    tmpQWordA /= 1000000000;
    tmpLA      = (u32)tmpQWordA;
    tmpQWordA *= 1000000000;
    flowTotalBuffer -= tmpQWordA;
    tmpLB      = (u32)flowTotalBuffer;

    ConvertHEXToBCDArray(tmpLB, &Dis2[5], 9, HIGH_FIRST);
    ConvertHEXToBCDArray(tmpLA, &Dis2[0], 5, HIGH_FIRST);
    SendToTotalArray();
    
    ReleaseToIntAndDecimalBufForUart();
    for(I=0; I <= REC_DEPTH; I++) FRAMWriteTotal();            
    
    lastRemaining = 0;
    flowAccumulationRemaining = 0; 
  }
  
  //===========================================================================
  tempDev.Word[0]  = NewFlowUnit;
  #ifndef ENABLE_PRESS_UNIT_SET
  #pragma message("**[undefined]** ENABLE_PRESS_UNIT_SET")
  #elif(ENABLE_PRESS_UNIT_SET)   
  tempDev.Word[0] |= pressUnit;
  #endif
  flowUnit = WriteParameterToEEPROM(WORK_UNIT, WORK_UNIT_WIDTH);
}

//******************************************************************************
u32 ReturnStartUnitBit(u32 stdBit)
{
  switch(AccComputeUnit)
  {
  case SL:
    if(AccComUnit == ML) stdBit += 3;
    break;
    
  case NM3: 
    if(AccComUnit == SL) stdBit += 3;
    break;
    
  }
  
  return stdBit;
}

//******************************************************************************
u8 JudgePressUnit(u16 judgeUnit)
{
  switch(judgeUnit & PRESS_UNIT_MASK)
  {
    case KPA: pressUnit = KPA; break;
    case PSI: pressUnit = PSI; break;
    case BAR: pressUnit = BAR; break;
    default: 
//       pressUnit = KPA;
//       flowUnit &= ~PRESS_UNIT_MASK;
//       flowUnit |=  PRESS_UNIT_DEFAULT;
       return 1;
  }
  
  return 0;
}

//******************************************************************************
void UnitConverterInit(void)
{
  //ReadMultiByteFromEEPROM(CALIB_DIAMETER, tempL.Byte, CALIB_DIAMETER_WIDTH, PARA_EEPROM); 
  //if(tempL.Byte[CALIB_DIAMETER_CRC] != CRC8(tempL.Byte, CALIB_DIAMETER_CRC)) flowUnit = CALIB_DIAMETER_DEFAULT;
  //else                                                                       flowUnit = tempL.Word[0];
  
  flowUnit = (u16)ReadParameterFromEEPROM(WORK_UNIT, WORK_UNIT_WIDTH, WORK_UNIT_DEFAULT); 
  if(JudgeflowUnit(flowUnit))
  {
    flowUnit &= ~UNIT_MASK;
    flowUnit |=  FLOW_UNIT_DEFAULT;
    JudgeflowUnit(flowUnit);
  }
  
#ifndef ENABLE_PRESS_UNIT_SET
#pragma message("**[undefined]** ENABLE_PRESS_UNIT_SET")
#elif(ENABLE_PRESS_UNIT_SET)
  if(JudgePressUnit(flowUnit))
  {
     pressUnit = KPA;
     flowUnit &= ~PRESS_UNIT_MASK;
     flowUnit |=  PRESS_UNIT_DEFAULT;
  }
#endif  
  
#ifndef ENABLE_USER_INPUT_MASS_DENSITY
#pragma message("[**undefined**] ENABLE_USER_INPUT_MASS_DENSITY")
#elif(ENABLE_USER_INPUT_MASS_DENSITY)
   massDensity = (u16)ReadParameterFromEEPROM(MASS_DENSITY, MASS_DENSITY_WIDTH, MASS_DENSITY_DEFAULT); 
#endif
}

#endif
