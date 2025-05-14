#include "../User/Main/HeaderFileList.h"
#include "../User/Compute/AdjustOffset.h"


u16 ATypeWiper, CTypeWiper, MaxCTypeWiper, MinCTypeWiper;
u16 ATypeRC, actualRC, RRRHRatio;
u16 OffsetHigh, OffsetLow, MEMSRatio;
u32 isEnableRecordOffset;

#if 0

/******************************************************************************/
void ComputRRRHRatio(void)
{
#ifndef ENABLE_COMPUTE_RATIO 
#pragma message("**[undefined]** ENABLE_COMPUTE_RATIO")
#elif(ENABLE_COMPUTE_RATIO)
  
  float TempF;
  
  TempF  = (float)ATYPE_PER_POT;
  TempF *= (float)ATypeWiper;
  
  actualRC  = (u16)TempF;
  RRRHRatio = ATYPE_ADJUST_RES - actualRC;
  actualRC += ATypeRC*10;
  
  RRRHRatio += ATYPE_RA;
  tmpLA  = (u32)RRRHRatio;
  tmpLA *= 10;
  tmpLA /= (u32)VHH_R56;     
  RRRHRatio = (u16)tmpLA;
#endif
}

/******************************************************************************/
void AutoAdjustCTypeWiper(void)
{
//------------------------------------------------------------------------------
#ifndef POT_INC_AND_VALUE_DEC 
#pragma message("**[undefined]** POT_INC_AND_VALUE_DEC")
#elif(POT_INC_AND_VALUE_DEC)
//------------------------------------------------------------------------------
  u16 lastWiper;
    
  lastWiper = CTypeWiper;
  if(voltageNIDX > 32788)
  {
    MinCTypeWiper = CTypeWiper;
    CTypeWiper    = (CTypeWiper + MaxCTypeWiper)>>1;
  }
  else if(voltageNIDX < 32748)
  {
    MaxCTypeWiper = CTypeWiper;
    CTypeWiper    = (CTypeWiper + MinCTypeWiper)>>1;
  }
    
  if(lastWiper == CTypeWiper)
  {
    tempDev.Word[0] = CTypeWiper;
    CTypeWiper = (u16)WriteParameterToEEPROM(CTYPE_WIPER, CTYPE_WIPER_WIDTH);
    
    tempDev.Word[0]  = voltageNIDX; //voltageDetected[NIDX]; 
    offsetGas = (u16)WriteParameterToEEPROM(OFFSET_GAS, OFFSET_GAS_WIDTH);
    calibType = 0;
    return;
  }
#endif  
  
//------------------------------------------------------------------------------
#ifndef POT_INC_AND_VALUE_INC 
#pragma message("**[undefined]** POT_INC_AND_VALUE_INC")
#elif(POT_INC_AND_VALUE_INC)
  
  u16 lastWiper;
  
  lastWiper = CTypeWiper;
  if(voltageNIDX > 32788)
  {
    MaxCTypeWiper = CTypeWiper;
    CTypeWiper    = (CTypeWiper + MinCTypeWiper)>>1;
  }
  else if(voltageNIDX < 32748)
  {
    MinCTypeWiper = CTypeWiper;
    CTypeWiper    = (CTypeWiper + MaxCTypeWiper)>>1;
  }
    
  if(lastWiper == CTypeWiper)
  {
    tempDev.Word[0] = CTypeWiper;
    CTypeWiper = (u16)WriteParameterToEEPROM(CTYPE_WIPER, CTYPE_WIPER_WIDTH);
    
    tempDev.Word[0]  = voltageNIDX; //voltageDetected[NIDX]; 
    offsetGas = (u16)WriteParameterToEEPROM(OFFSET_GAS, OFFSET_GAS_WIDTH);
    calibType = 0;
    return;
  }
  
//------------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------
}

/******************************************************************************/
void AutoAdjustATypeWiper(void)
{
  u16 lastWiper;
  
  ANXIndex = 0;
    
  lastWiper = ATypeWiper;
  if(voltageDetected[NVRH] < 1700)
  {
    MaxCTypeWiper = ATypeWiper;
    ATypeWiper    = (ATypeWiper + MinCTypeWiper)>>1;
  }
  else if(voltageDetected[NVRH] > 1720)
  {
    MinCTypeWiper = ATypeWiper;
    ATypeWiper    = (ATypeWiper + MaxCTypeWiper)>>1;
  }
  
  if(lastWiper == ATypeWiper)
  {
    tempDev.Word[0] = ATypeWiper;
    ATypeWiper = (u16)WriteParameterToEEPROM(ATYPE_WIPER, ATYPE_WIPER_WIDTH);
    calibType = 0;
    return;
  }
}

/******************************************************************************/
void AdjustOffsetInit(void)
{
#ifndef ENABLE_USE_CTYPE_DCP 
#pragma message("**[undefined]** ENABLE_USE_CTYPE_DCP")
#elif(ENABLE_USE_CTYPE_DCP)
  CTypeWiper = (u16)ReadParameterFromEEPROM(CTYPE_WIPER, CTYPE_WIPER_WIDTH, CTYPE_WIPER_DEFAULT);
#endif
  
  //----------------------------------------------------------------------------
  #ifndef ENABLE_USE_ATYPE_DCP 
  #pragma message("**[undefined]** ENABLE_USE_ATYPE_DCP")
  #elif(ENABLE_USE_ATYPE_DCP)
  ATypeWiper = (u16)ReadParameterFromEEPROM(ATYPE_WIPER, ATYPE_WIPER_WIDTH, ATYPE_WIPER_DEFAULT);  
  
    #ifndef ENABLE_COMPUTE_RATIO 
    #pragma message("**[undefined]** ENABLE_COMPUTE_RATIO")
    #elif(ENABLE_COMPUTE_RATIO)
    ATypeRC    = (u16)ReadParameterFromEEPROM(ATYPE_RC, ATYPE_RC_WIDTH, ATYPE_RC_DEFAULT);
    MEMSRatio = (u16)ReadParameterFromEEPROM(MEMS_RATIO, MEMS_RATIO_WIDTH, 0);
    ComputRRRHRatio();
    #endif
  //----------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------
  
  isEnableRecordOffset = 0;
  OffsetLow = (u16)ReadParameterFromEEPROM(OFFSET_0, OFFSET_0_WIDTH, 32768);
  if(isReadParameterOK == 0) isEnableRecordOffset = 1;
  else if(OffsetLow == 0)    isEnableRecordOffset = 1;
  
  OffsetHigh = (u16)ReadParameterFromEEPROM(OFFSET_50, OFFSET_50_WIDTH, 32768);
  if(isReadParameterOK == 0) isEnableRecordOffset = 1;
  else if(OffsetHigh == 0)    isEnableRecordOffset = 1;
  
}


#endif
