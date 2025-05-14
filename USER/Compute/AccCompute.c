#include "../User/Main/HeaderFileList.h"
#include "../User/Compute/AccCompute.h"

//==============================================================================
u8 Total[ACC_MAX];
u64 flowTotalBuffer;
u32 lastRemaining;
u16 totalPulse, flowIntoAccDisUnit; 
u16 MemoryPointer;
u16 flowAccumulationRemaining;

#if 0

/******************************************************************************/
void ReleaseTotalToDisArray(void)
{
  for(u32 I=0, J=0; I<6; I++)
  {
    Dis2[J++] = Total[I] >> 4;   
    Dis2[J++] = Total[I] & 0x0f; 
  }
  
  Dis2[12] = Total[MIN_BIT] >> 4;   
  Dis2[13] = Total[MIN_BIT] & 0x0f;  
}

/******************************************************************************/
void ReleaseToIntAndDecimalBuf(void)
{
  u32 I;
  
  flowTotalBuffer = 0;  
  for(I=0; I<= ACC_DOT6; I++)
  {
    flowTotalBuffer *= 10;  
    flowTotalBuffer += Dis2[I];
  }
}

/******************************************************************************/
void ReleaseToIntAndDecimalBufForUart(void)
{ 
  u32 I;
  u32 DotStartBit;
  
  flowAccumulationInteger = 0;
  flowAccumulationDecimal = 0;
  
  // Update V2006
  DotStartBit = ACC_DOT1;
  switch(AccComUnit)
  {
  case ML:  DotStartBit = ACC_DOT4; break; 
  case SL:
     if(FR_STD_UNIT == SCCM) DotStartBit = ACC_DOT1; 
     else                    DotStartBit = ACC_DOT4;       
     break; 
     //case NM3: DotStartBit = ACC_DOT1; break; 
     //case SCF: DotStartBit = ACC_DOT1; break; 
     //case PPM:  lastUnit = (float)ONE_PPM_TO_STD_ACC; break; 
     //case KG:  DotStartBit = ACC_DOT1; break; 
  default:  ;
  }

#ifndef ACC_INT_8BIT 
#pragma message("**[undefined]** ACC_INT_8BIT")
#elif(ACC_INT_8BIT)
  I = DotStartBit - 8;
#endif
  
#ifndef ACC_INT_7BIT 
#pragma message("**[undefined]** ACC_INT_7BIT")
#elif(ACC_INT_7BIT)
  I = DotStartBit - 7;
#endif
  
#ifndef ACC_INT_6BIT 
#pragma message("**[undefined]** ACC_INT_6BIT")
#elif(ACC_INT_6BIT)
  I = DotStartBit - 6;
#endif
    
  for(; I<DotStartBit; I++)
  {
    flowAccumulationInteger *= 10;  
    flowAccumulationInteger += Dis2[I];
  }

  for(I=DotStartBit; I<DotStartBit+3; I++)
  {
    flowAccumulationDecimal *= 10;  
    flowAccumulationDecimal += Dis2[I];
  }  

  tempDev.DDWord  = ((u64)flowAccumulationInteger * (u64)1000) + (u64)flowAccumulationDecimal;
  //tempDev.DDWord *= (u64)1000;
  //tempDev.DDWord += (u64)flowAccumulationDecimal;
  
  flowAccumulationHexH = tempDev.DWord[1];
  flowAccumulationHexL = tempDev.DWord[0];
}

/******************************************************************************/
void SendToTotalArray(void)
{
  for(u32 I=0, J=0; I<6; I++)
  {
    Total[I]   = Dis2[J++];
    Total[I] <<= 4;
    Total[I]  += Dis2[J++];
  }
    
  Total[CRC_CHK] = CRC8(Total, 6);  //检验码
  
  Total[MIN_BIT]   = Dis2[12];
  Total[MIN_BIT] <<= 4;
  Total[MIN_BIT]  += Dis2[13];
}

/******************************************************************************/
// save ACC FlowRate to memeroy
bool FRAMWriteTotal(void)
{
  // write to first bank and second bank and update EPROMPointer
  // input: voltAcc, voltAcc0, EPROMPointer
  // output: EPROMPointer
  // 1 record: [ACC 6BYTE] + [CRC 1BYTE] + [ACC 6BYTE] + [CRC 1BYTE] = 14BYTE
  u16 blockAddr;
  u32 I;
  
  MemoryPointer++;
  MemoryPointer &= (u16)REC_DEPTH_MASK;
  for(I=0; I<BLOCK_WIDTH; I++)
  {
    temp[I] = Total[I];   
    temp[I+BLOCK_WIDTH] = Total[I]; 
  }
  
  blockAddr = REC_BASE + MemoryPointer * REC_WIDTH;
  WriteMultiByteToFRAM(blockAddr, temp, BLOCK_WIDTH*2); 
  
  return 0;
}

/******************************************************************************/
// Routines for FRAM  检测实时总流量存储记录 单条  正确返回1  错误返回0
bool FRAMCheckSaveTotalFlow(u8 Pointer)
{
  u16 blockAddr;
  u32 I;
  
  blockAddr  = REC_BASE + Pointer * REC_WIDTH;
  ReadMultiByteFromFRAM(blockAddr, temp, BLOCK_WIDTH*2); 
  
  if(temp[CRC_CHK] != CRC8(temp, CRC_CHK)) return false;
  if(temp[CRC_CHK] != temp[CRC_CHK+BLOCK_WIDTH]) return false;
  for(I=0; I<BLOCK_WIDTH-1; I++) 
  {
    if(temp[I] != temp[I+BLOCK_WIDTH]) return false; 
    
    if((temp[I] & 0x0f) > 0x09) return false;
    if((temp[I] & 0xf0) > 0x90) return false;
  }
  
  return true;  
}

/******************************************************************************/
// Routines for flow calculations
void RetrieveLastAccumulation(void)
{
  u32 I, K;
  
  for (I = 0; I < CRC_CHK; I++) Total[I] = 0;
  
  tmpLA = 0;
  tmpLB = 0;
  tempDev.Byte[1] = 0;
  tempDev.Byte[0] = 0;
  
  MemoryPointer = 0;
  for(I = 0; I < REC_DEPTH; I++)
  {
    if(FRAMCheckSaveTotalFlow(I))
    {
      tempDev.Byte[7] = temp[0];
      tempDev.Byte[6] = temp[1];
      tempDev.Byte[5] = temp[2];
      tempDev.Byte[4] = temp[3];
      tempDev.Byte[3] = temp[4];
      tempDev.Byte[2] = temp[5];
      
      if(tmpLA > tempDev.DWord[1]) continue;
      else if((tmpLA == tempDev.DWord[1]) && (tmpLB > tempDev.DWord[0])) continue;
      
      for (K = 0; K < CRC_CHK; K++) Total[K] = temp[K];
      tmpLA = tempDev.DWord[1];
      tmpLB = tempDev.DWord[0];
      MemoryPointer = I;
    }
  }

  Total[CRC_CHK] = CRC8(Total, CRC_CHK);  
  ReleaseTotalToDisArray();
  flowAccumulationRemaining = 0; 
  lastRemaining = 0;
  Total[MIN_BIT] = 0;
}

/******************************************************************************/
// compute acc flowrate
void ComputeFlowRateToTotal(void)
{
  u32 tempInt;
  u16 Symbol, I;
  u8 tempF[14];
   
  u64 flowRateTemp, flowRateMod;
  switch(flowIntoAccDisUnit)
  {
  case SCCM: flowRateTemp = 60;    break;   // ACC_UNIT = SL           
  case SLPM: flowRateTemp = 60;    break;   // ACC_UNIT = NM3        
  case SCFM: flowRateTemp = 60000; break;   // ACC_UNIT = SCF
  default:
      flowRateTemp = 1000;  
      break;
  }
  flowRateTemp *= (u64)flowRate;
  flowRateTemp += (u64)flowAccumulationRemaining; 
  flowRateMod = flowRateTemp;
    
  tmpLA   = (u32)FRUnitForHour[0];  
  //tempInt = (u32)(flowRateTemp / (u64)tmpLA);
  flowRateTemp /= (u64)tmpLA;
  tempInt = (u32)flowRateTemp;

  flowRateTemp *= (u64)tmpLA;
  flowRateMod  -= flowRateTemp;
  flowAccumulationRemaining = (u16)flowRateMod;

  tempF[0] = 0;
  tempF[1] = 0;
  tempF[2] = 0;
  tempF[3] = 0;
  tempF[4] = 0;
  tempF[5] = 0;
  ConvertHEXToBCDArray(tempInt, &tempF[6], 8, HIGH_FIRST);
  //---------------------------------------------------------------------------
  // Save the remainder
  if(Total[CRC_CHK] != CRC8(Total, 6)) RetrieveLastAccumulation();  
  ReleaseTotalToDisArray();
  
  // compute ACC flowrate
  Symbol = 0;
  for(I=13; ; I--)
  {
    Dis2[I] += tempF[I];
    Dis2[I] += Symbol;                                            
    if(Dis2[I] >= 10) { Symbol = 1; Dis2[I] -= 10; }
    else                Symbol = 0;    
    
    if(I==0)  break;
  }
  
  if(Symbol) 
  {
   for(I=0; I <= REC_DEPTH; I++) FRAMWriteTotal(); 
   workState.EnableSaveACC = 0;
  }
   
  SendToTotalArray();
  ReleaseToIntAndDecimalBufForUart();
  //---------------------------------------------------------------------------
  
  // for Output Pulse 
#ifndef ENABLE_ACCPULSE 
#pragma message("**[undefined]** ENABLE_ACCPULSE")
#elif(ENABLE_ACCPULSE)
  lastRemaining += (u32)tempInt;
  totalPulse     = (u16)(lastRemaining / unitPerPulse);
  lastRemaining -= (u32)totalPulse * (u32)unitPerPulse;
  if(totalPulse > MAX_PULSE) totalPulse = MAX_PULSE;
  //if(totalPulse > MaxPulseOutput[samplingInterval]) totalPulse = MaxPulseOutput[samplingInterval];
#endif
  
  if(workState.EnableSaveACC)
  {
     FRAMWriteTotal();  
     workState.EnableSaveACC = 0;
     displayMode = NO_DIS_UPDATE; 
  }
}

/******************************************************************************/
void ReadACCFRByCom(void)
{
  u32 I;
  
  for(I=0; I<12; I++)  TxdData[Index++] = Dis2[I]+0x30;    
  dataByte = 12;
  ModbusVariablePointerDec();
}

/******************************************************************************/
void SetupACCArray(void)
{
   lastRemaining = 0;
   flowAccumulationRemaining = 0;
   
   SendToTotalArray();
   //ReleaseToIntAndDecimalBufForUart();   

   u32 I;
      
   for(I=0; I <= REC_DEPTH; I++)
   {
     clear_WDT();
     FRAMWriteTotal();        
   }
}

/******************************************************************************/
void WriteACCFRByCom(void)
{
  dataByte = 12;
  if(byteNumber < 12)
  {
    byteNumber = 0;
    modBusError = ILLEGAL_DATA_VALUE;
    return;
  }
  
  u8 I, K;
  
  for(I=0; I<12; I++)  
  {
    K = RxdData[Index++];
    
    if(K == 0x20) Dis2[I] = 0;
    else if((K < 0x30) || (K > 0x39))
    {
      modBusError = ILLEGAL_DATA_VALUE;
      byteNumber = 0;
      return;
    }
    else Dis2[I] = K & 0x0f;  
  }   
  
  SetupACCArray();
}

/******************************************************************************/
void ClearACC(void)
{
  u32 I;
  
  for(I=0; I<14; I++) Dis2[I] = 0; 
  SetupACCArray();
}

#endif
