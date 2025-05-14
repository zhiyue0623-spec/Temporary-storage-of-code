#include "../User/Main/HeaderFileList.h"
#include "../User/Compute/FlowRateCompute.h"

//==============================================================================

u32 flowRateSample[4];

#if 0

/******************************************************************************/
//u8 ReadCalibData(u16 addr)
//{
//   return ReadByteFromEEPROM(addr, PARA_EEPROM);
//}

/******************************************************************************/
u32 GetFlowRate(u16 flowIndex, u16 curveType)
{
  u16 indexL, dataCompFac;
  
  switch(curveType)
  {
  case CURVE_1ST:
    dataCompFac = DATA_COMP_FAC;
    indexL      = CALI_DATA_ADDR;
    if(flowIndex< zeroSuppression) return 0;
    //if (flowIndex < dataCompFac) return 0;
    break;
    
  case CURVE_2ND:
    dataCompFac = DATA_COMP_FAC2;
    indexL      = CALI_DATA2_ADDR;
    break;
    
  case CURVE_3RD:
    dataCompFac = DATA_COMP_FAC3;
    indexL      = CALI_DATA3_ADDR;
    break;
    
  default: return 0;  
  }
  
  //==============================================================================
//#ifndef FLOWRATE_BLCOK_PARD_RECORD 
//#pragma message("**[undefined]** FLOWRATE_BLCOK_PARD_RECORD")
//#elif(FLOWRATE_BLCOK_PARD_RECORD)

//  u32 flowRate0, flowRate1, index0, indexD;
//  u16 indexM, indexH;
//  
//  index0 = flowIndex / dataCompFac;
//  if(index0 >= EPROM_BIT) 
//  {
//    indexL += (u16)EPROM_BIT-1;
//    indexM  = indexL + (u16)EPROM_BIT;
//    indexH  = indexM + (u16)EPROM_BIT;
//    
//    tempL.Byte[3] = 0;
//    tempL.Byte[2] = ReadByteFromEEPROM(indexH, PARA_EEPROM);
//    tempL.Byte[1] = ReadByteFromEEPROM(indexM, PARA_EEPROM);
//    tempL.Byte[0] = ReadByteFromEEPROM(indexL, PARA_EEPROM);
//    
//    if(tempL.DWord > (u32)CALLIB_MAX_FR) return 0;
//    return tempL.DWord;
//  }
//  
//  indexD  = flowIndex - index0 * dataCompFac;
//  indexL += index0;
//  indexM  = indexL + (u16)EPROM_BIT;
//  indexH  = indexM + (u16)EPROM_BIT;
//  
//  tempL.Byte[3] = 0;
//  tempL.Byte[2] = ReadByteFromEEPROM(indexH, PARA_EEPROM);
//  tempL.Byte[1] = ReadByteFromEEPROM(indexM, PARA_EEPROM);
//  tempL.Byte[0] = ReadByteFromEEPROM(indexL, PARA_EEPROM);
//  flowRate0 = tempL.DWord;
//  if(flowIndex > MAX_INDEX-dataCompFac) return flowRate0;
//  
//  tempL.Byte[2] = ReadByteFromEEPROM(indexH+1, PARA_EEPROM);
//  tempL.Byte[1] = ReadByteFromEEPROM(indexM+1, PARA_EEPROM);
//  tempL.Byte[0] = ReadByteFromEEPROM(indexL+1, PARA_EEPROM);
//  flowRate1 = tempL.DWord;
//  
//  flowRate   = flowRate0 * (dataCompFac - indexD);
//  flowRate  += flowRate1 * indexD;
//  flowRate  /= dataCompFac;
//  
//  if(flowRate > (u32)CALLIB_MAX_FR) return 0;
//  return flowRate;
  
  //==============================================================================
//#else
  if(flowIndex >= MAX_INDEX) flowIndex = MAX_INDEX - dataCompFac;    
  
  u16 index0, indexD;   
  u32 computeFR;
  
  index0  = flowIndex / dataCompFac;
  indexD  = flowIndex - index0 * dataCompFac;
  index0 *= 3;
  indexL += index0;
  
  ReadMultiByteFromEEPROM(indexL, &tempDev.Byte[0], 6, PARA_EEPROM);
  tempDev.Byte[7] = 0;
  tempDev.Byte[6] = tempDev.Byte[5];
  tempDev.Byte[5] = tempDev.Byte[4];
  tempDev.Byte[4] = tempDev.Byte[3];
  
  tempDev.Byte[3] = 0;
  tmpLA = tempDev.DWord[0];
  tmpLB = tempDev.DWord[1];
  
  computeFR   = tmpLA * (dataCompFac - indexD);
  computeFR  += tmpLB * indexD;
  computeFR  /= (u32)dataCompFac;
  
  if(computeFR > (u32)CALLIB_MAX_FR) return 0;
  return computeFR;
//#endif
 
}

//******************************************************************************
void FlowRateAlarmJudgment(void)
{  
  alarmState &= ~FR_ALARM;
  if(currentFlowRate > maxAlarmFlowRate)    //1.25Qmax
  {
    currentFlowRate = maxAlarmFlowRate;
    alarmState |= FR_ALARM;
  }
  
  //if(currentFlowRate > factoryMaxFlowRate)  alarmState |= FR_ALARM; //95%Ð£×¼ÇúÏß¶¥¶Ë
}

#endif

