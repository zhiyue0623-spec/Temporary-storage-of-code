#include "../User/Main/HeaderFileList.h"
#include "../User/Compute/Correct.h"

//==============================================================================

#if 0
u32 dcoefNode[DCOEF_MAX];
u16 dcoef, dcoefVal[DCOEF_MAX];
float GCFParaA, GCFParaB, GCFParaC;

//******************************************************************************
// Routines for device coefficients
//保存二次修正曲线节点流量
void StoreDevCoefNodeAndValue(u8 I)
{
  tempL.DWord= dcoefNode[I];
  tempDev.Word[2] = tempL.Word[1];
  tempDev.Word[1] = tempL.Word[0];
  tempDev.Word[0] = dcoefVal[I];
  
  WriteParameterToEEPROM(DCOEF_BASE+I*DCOEF_WIDTH, DCOEF_WIDTH);
}

//******************************************************************************
//读二次修正曲线节点流量
bool ReadDevCoefNodeAndValue(u8 I)
{
  ReadMultiByteFromEEPROM(DCOEF_BASE + I * DCOEF_WIDTH, &tempDev.Byte[0], DCOEF_WIDTH, PARA_EEPROM);
  if(tempDev.Byte[DCOEF_CRC] == CRC8(tempDev.Byte, DCOEF_CRC))
  {
    tempDev.Byte[DCOEF_CRC] = 0;
    
    dcoefVal[I]   = tempDev.Word[0];      
    tempL.Word[0] = tempDev.Word[1];
    tempL.Word[1] = tempDev.Word[2];
    dcoefNode[I]  = tempL.DWord;
    return 0;
  }
  else
  {
    dcoefNode[I] = 0;
    dcoefVal[I]  = 0;
    return 1;
  }
}
//******************************************************************************
//默认的二次修正曲线参数
void DefaultDevCoef(void)
{
  u16 I;
  //u32 flowRateMax;
  
  dcoefNode[0] = (maxFlowRate *  1) / 100;                                     // 1% 1028
  dcoefNode[1] = 1000;
  dcoefNode[2] = (maxFlowRate *  10) / 100;                                    // 10%
  //dcoefNode[3] = (maxFlowRate *  20) / 100;
  //dcoefNode[4] = (maxFlowRate *  40) / 100;
  dcoefNode[3] = maxFlowRate >> 1;                                             // 50%
  dcoefNode[4] = maxFlowRate;                                                  // 100%  
  
  if(dcoefNode[0] < 500)   dcoefNode[0] = 500;
  if(dcoefNode[1] <= dcoefNode[0]) dcoefNode[1] = (maxFlowRate * 5) / 100;     //dcoefNode[1] = (dcoefNode[0] + dcoefNode[2])>>1;
  if(dcoefNode[2] <= dcoefNode[1]) dcoefNode[2] = (dcoefNode[1] + dcoefNode[3]) >> 1;
  if(dcoefNode[3] <= dcoefNode[2]) dcoefNode[3] = (dcoefNode[2] + dcoefNode[4]) >> 1;
  
  dcoefNum = 5;
  tempDev.Word[0] = dcoefNum;
  dcoefNum = (u16)WriteParameterToEEPROM(DCOEF_NUM, DCOEF_NUM_WIDTH);
  
  for (I = 0; I < dcoefNum; I++)
  {
    dcoefVal[I] = METER_PARAMETER_DEFAULT;
    //dcoefNode[I] = ConvertFlowrate(dcoefNode[I], flowComUnit, FR_STD_UNIT);
    
    StoreDevCoefNodeAndValue(I);
  }
}

//******************************************************************************
//读二次修正曲线参数
void RetriveDevCoef(void)
{
  u16 I;
  //u32 flowRateMax;
  
  ReadMultiByteFromEEPROM(DCOEF_NUM, tempL.Byte, DCOEF_NUM_WIDTH, PARA_EEPROM); 
  if(tempL.Byte[1] != CRC8(tempL.Byte, 1)) goto RetResetDevCoef;
  
  dcoefNum = tempL.Byte[0];
  if((dcoefNum > DCOEF_MAX)||(dcoefNum < 3)) goto RetResetDevCoef;

  //flowRateMax = GetFlowRate(MAX_INDEX-1, CTYPE_FR);
  //flowRateMax = ConvertFlowrate(flowRateMax, flowComUnit, FR_STD_UNIT);
  
  if(ReadDevCoefNodeAndValue(0))       goto RetResetDevCoef;
  for (I = 1; I < dcoefNum; I++)
  {
    if(ReadDevCoefNodeAndValue(I))     goto RetResetDevCoef;
    if(dcoefNode[I] <= dcoefNode[I-1]) goto RetResetDevCoef;
    //if(dcoefNode[I] > flowRateMax)     goto RetResetDevCoef;  
  }
  return;
  
RetResetDevCoef:     
  DefaultDevCoef();
  return;
}
//******************************************************************************
void JudgeDevCoef(void)
{
  u16 I;
  
  for (I = 1; I < dcoefNum; I++)
  {
    if(dcoefNode[I] <= dcoefNode[I-1]) { RetriveDevCoef(); return; }
  }
}
//******************************************************************************
//根据流量计算二次修正值
u16 GetDevCoefFactor(u32 dcoefFlowRate)
{
  u32 I;

  for(I = 0; I < dcoefNum-1; I++)
  {
    if(dcoefNode[I] > dcoefFlowRate) break;
  }
  
  if(I == 0) return dcoefVal[0];
  
  Secondary.NodeX  = dcoefFlowRate;
  Secondary.NodeH  = dcoefNode[I];
  Secondary.NodeL  = dcoefNode[I-1];
  
  Secondary.ValueH = dcoefVal[I];
  Secondary.ValueL = dcoefVal[I-1];
  return SecondaryCompute();
}

//******************************************************************************
// Routines for calculating the following expression without overflow:
u32 CorrectionExpression(u32 target, u16 factor, u16 base)
{
  float tempF; 
  
  tempF = (float)target; 
  
#ifndef CORRECT_METHOD
#pragma message("[**undefined**] CORRECT_METHOD")
#elif(CORRECT_METHOD)
  
  tempF  *= (float)base;
  tempF  /= (float)factor;
  
#else
  
  tempF  /= (float)base;
  tempF  *= (float)factor;
  
#endif
  
  return (u32)tempF;
}

/******************************************************************************/
void FlowRateSecondaryCorrection(void)
{
  // retrieve the GDCF factor & device coefficients
  // account in the GDCF factor & device coefficients
#ifndef ENABLE_DCOEF
#pragma message("[**undefined**] ENABLE_DCOEF")
#elif(ENABLE_DCOEF) 
  dcoef = GetDevCoefFactor(currentFlowRate);
  currentFlowRate = CorrectionExpression(currentFlowRate, dcoef, METER_PARAMETER_STD);
#endif
  
#ifndef ENABLE_METERFACTOR
#pragma message("[**undefined**] ENABLE_METERFACTOR")
#elif(ENABLE_METERFACTOR)
  currentFlowRate = CorrectionExpression(currentFlowRate, MeterFactor, METER_PARAMETER_STD);
#endif
  
  if(workState.CalibMode) return;    
  
 
  //------------------------------------------------------------------------------
#ifndef ENABLE_GAS_RECOGNITION
#pragma message("[**undefined**] ENABLE_GAS_RECOGNITION")
#elif(ENABLE_GAS_RECOGNITION)
  if(!isCurrentGas) return;
  float tempF;    
  if((alarmState & IS_GAS_CH4) == IS_GAS_CH4)       tempF = (float)GDCFactor;
  else if((alarmState & IS_GAS_2ND)  == IS_GAS_2ND) tempF = (float)GDCFactor2nd;
  else return;    
#else
  
  float tempF;  
  tempF  = (float)GDCFactor;    
#endif    

  tempF *= (float)currentFlowRate;
  tempF /= (float)GCF_PARAMETER_STD;
  currentFlowRate = (u32)tempF;
}

/******************************************************************************/
//void ReadCorrectByCom(void)
//{
//   u16 I;   
//   
//   I  = startAddr;
//   I -= INT_DCOEF1_NODE1;
//   I /= INT_DCOEF_WIDTH;      
//   tempL.DWord = dcoefNode[I];  
//   TxdData[Index++] = 0;
//   TxdData[Index++] = tempL.Byte[2];
//   TxdData[Index++] = tempL.Byte[1];
//   TxdData[Index++] = tempL.Byte[0];
//   
//   tempL.DWord = dcoefVal[I];  
//   TxdData[Index++] = tempL.Byte[1];
//   TxdData[Index++] = tempL.Byte[0];
//         
//   dataByte = DCOEF_DATA_WIDTH;  
//   ModbusVariablePointerDec();
//}

/******************************************************************************/
//void WriteCorrectByCom(void)
//{    
//   dataByte = DCOEF_DATA_WIDTH;  
//   if(byteNumber < dataByte) 
//   {
//      byteNumber = 0;
//      modBusError = ILLEGAL_DATA_VALUE;
//      return;
//   }
//         
//   u16 I;
//   
//   I  = startAddr;
//   I -= INT_DCOEF1_NODE1;
//   I /= INT_DCOEF_WIDTH;
//            
//   tempDev.Byte[5] = RxdData[Index++];
//   tempDev.Byte[4] = RxdData[Index++];  
//   tempDev.Byte[3] = RxdData[Index++];
//   tempDev.Byte[2] = RxdData[Index++];  
//   tempDev.Byte[1] = RxdData[Index++];
//   tempDev.Byte[0] = RxdData[Index++]; 
//
//   WriteParameterToEEPROM(DCOEF_BASE+I*DCOEF_WIDTH, DCOEF_WIDTH);
//   dcoefVal[I]     = tempDev.Word[0];
//   tempDev.Word[0] = tempDev.Word[1];
//   tempDev.Word[1] = tempDev.Word[2];
//   dcoefNode[I]    = tempDev.DWord[0];
//   dcoefNode[I]   &= 0x00ffffff;
//}



#endif
