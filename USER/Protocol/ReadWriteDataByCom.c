#include "../Main/HeaderFileList.h"
#include "../User/Protocol/ReadWriteDataByCom.h"

#if 0
static u16 calibAddr, calibDepth;

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ReadTimeBase 读取时间
  * @param  
  * @retval 
  */
void ReadTimeBase(void)
{
  //===========================================================================
#ifndef ENABLE_EXT_RTC 
#pragma message("[undefined] ENABLE_EXT_RTC")
#elif(ENABLE_EXT_RTC)
  if(TestExtRTCReady()) ExtRTCTimeRead();
  else                  ReadCurrentTime();
#else
  ReadCurrentTime();
#endif
//LYY  
//  MBBuf.RxPointer[MBBuf.Index++] = timer[YEAR];
//  MBBuf.RxPointer[MBBuf.Index++] = timer[MONTH];
//  MBBuf.RxPointer[MBBuf.Index++] = timer[DATE];
//  MBBuf.RxPointer[MBBuf.Index++] = timer[HOUR];
//  MBBuf.RxPointer[MBBuf.Index++] = timer[MINUTE];
//  MBBuf.RxPointer[MBBuf.Index++] = timer[SECOND]; 
//  MBBuf.DataByte = 6;
//  ModbusVariablePointerDec();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  WriteTimeBase 设置时间
  * @param  
  * @retval 
  */
void WriteTimeBase(void)
{
  MBBuf.DataByte = 6;
  if(MBBuf.ByteNumber < 6)
  {
    MBBuf.ByteNumber = 0;
    MBBuf.BusError = ILLEGAL_DATA_VALUE;
    return;
  }
//LYY  
//  timer[YEAR]   = MBBuf.RxPointer[MBBuf.Index++];
//  timer[MONTH]  = MBBuf.RxPointer[MBBuf.Index++];
//  timer[DATE]   = MBBuf.RxPointer[MBBuf.Index++];
//  timer[HOUR]   = MBBuf.RxPointer[MBBuf.Index++];
//  timer[MINUTE] = MBBuf.RxPointer[MBBuf.Index++];
//  timer[SECOND] = MBBuf.RxPointer[MBBuf.Index++];
  
  //===========================================================================
#ifndef ENABLE_EXT_RTC 
#pragma message("[undefined] ENABLE_EXT_RTC")
#elif(ENABLE_EXT_RTC)
  if(TestExtRTCReady()) ExtRTCTimeSet();
#endif

}

/******************************************************************************/
u16 ReadSecond(void)
{
//  u16 newSecond = RTCHOUR;
//  
//  if(newSecond > 11) newSecond -= 12;
//  newSecond *= 60;
//  newSecond += (u16)RTCMIN;
//  newSecond *= 60;
//  newSecond += (u16)RTCSEC;
    
// return newSecond; 
	return 1;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  SaveFactorySetting 保存工厂设置
  * @param  
  * @retval 
  */
void SaveFactorySetting(void)                                                   // Save the factory setting
{
  u16 I;
  u8 temp[64];
  
  for(I=0; I< SAVE_PARA_MAX; I++)
  {
    ReadMultiByteFromEEPROM(I*64, temp, 64);
    WriteMultiByteToEEPROM(I*64, temp, 64);
  }
  //LYY
  //WriteaAnAlarmData(0);
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  RestoreFactorySetting 恢复工厂设置
  * @param  
  * @retval 
  */
void RestoreFactorySetting(void)  
{
  u16 I;
  unsigned char temp[64];
  
  for(I=0; I< SAVE_PARA_MAX; I++)
  {
    ReadMultiByteFromEEPROM(I*64, temp, 64);
    WriteMultiByteToEEPROM(I*64, temp, 64);
  }
  //LYY
  //SystemParameterInit();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  WriteMEMSRatio 写MEMS比例
  * @param  
  * @retval 
  */
void WriteMEMSRatio(void)
{
//  tmpLA = (u32)(NRHHigh - NRHLow);
//  tmpLA *= (u32)RRRHRatio;
//  tmpLA /= (u32)(RHHighTa - RHLowTa);
//  tempL.Word[0] = (u16)tmpLA;
//  
//  MEMSRatio = WriteShortParameterToEEPROM(MEMS_RATIO, MEMS_RATIO_WIDTH);
//FY
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ReadCalibFAC 读取校准数据压缩比
  * @param  
  * @retval 
  */
void ReadCalibFAC(void)
{
  tempL.Word[0] = 0x8000;

//------------------------------------------------------------------------------
#ifndef ENABLE_ONE_CURVE 
#pragma message("[undefined] ENABLE_ONE_CURVE")
#elif(ENABLE_ONE_CURVE)  
    calibType = INTCMD_CTYPE_CURVE;
#endif
//------------------------------------------------------------------------------
   
//if(calibType == INTCMD_CTYPE_CURVE)        //LYY 
		tempL.Word[0] |= DATA_COMP_FAC;
//------------------------------------------------------------------------------
#ifndef ENABLE_2ND_CURVE 
#pragma message("[undefined] ENABLE_2ND_CURVE")
#elif(ENABLE_2ND_CURVE)
  else if(calibType == INT_2ND_CURVE_CMD)   tempL.Word[0] |= DATA_COMP_FAC2; 
#endif
  
//------------------------------------------------------------------------------
#ifndef ENABLE_3RD_CURVE 
#pragma message("[undefined] ENABLE_3RD_CURVE")
#elif(ENABLE_3RD_CURVE)
  else if(calibType == INT_3RD_CURVE_CMD) tempL.Word[0] |= DATA_COMP_FAC3; 
#endif
//------------------------------------------------------------------------------
//  else tempL.Word[0] = 0;
//  													//LYY
//  curveMode |= 0x0005;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ReadCalibDepth 读取校准数据帧数
  * @param  
  * @retval 
  */
void ReadCalibDepth(void)
{
//------------------------------------------------------------------------------
#ifndef ENABLE_ONE_CURVE 
#pragma message("[undefined] ENABLE_ONE_CURVE")
#elif(ENABLE_ONE_CURVE)
  calibType = INTCMD_CTYPE_CURVE;
#endif
//------------------------------------------------------------------------------
    
  if(calibType == INTCMD_CTYPE_CURVE)   
  {
    tempL.Word[0] = CALIB_DEPTH; 
  }
//------------------------------------------------------------------------------
#ifndef ENABLE_2ND_CURVE 
#pragma message("[undefined] ENABLE_2ND_CURVE")
#elif(ENABLE_2ND_CURVE)
  else if(calibType == INT_2ND_CURVE_CMD)  tempL.Word[0] = CALIB_DEPTH2; 
#endif
//------------------------------------------------------------------------------
#ifndef ENABLE_3RD_CURVE 
#pragma message("[undefined] ENABLE_3RD_CURVE")
#elif(ENABLE_3RD_CURVE)
  else if(calibType == INT_3RD_CURVE_CMD)  tempL.Word[0] = CALIB_DEPTH3; 
#endif
//------------------------------------------------------------------------------
  else  tempL.Word[0] = 0; 

  curveMode |= 0x00a0;  
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ReadCalibDepth 读取校准数据帧宽度
  * @param  
  * @retval 
  */
void ReadCalibWidth(void)
{
  tempL.Word[0] = CALIB_WIDTH; 
  //        if(calibType == ('C'<<8)+'T')  tempL.Word[0] = CALIB_WIDTH; 
  //   else if(calibType == ('A'<<8)+'T')  tempL.Word[0] = CALIB_WIDTH2; 
  //#if(ENABLE_A_TYPE_FLOWRATE)
  //   else if(calibType == ('A'<<8)+'F')  tempL.Word[0] = CALIB_WIDTH2; 
  //#endif
  //   else                                tempL.Word[0] = 0;
  curveMode |= 0xa500;  
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ReadCalbrationDataByCom 读取校准数据
  * @param  
  * @retval 
  */
u8 JudgeCalibDataAddress(void)
{
  if(calibType == INTCMD_CTYPE_CURVE){
		calibAddr  = CALI_DATA_ADDR;
		calibDepth = MAX_OPERATE_DEPTH;
	}
	//------------------------------------------------------------------------------------------------------
  #ifndef ENABLE_2ND_CURVE 
  #pragma message("[undefined] ENABLE_2ND_CURVE")
  #elif(ENABLE_2ND_CURVE)
  else if(calibType == INT_2ND_CURVE_CMD){
		calibAddr  = CALI_DATA2_ADDR;
		calibDepth = MAX_OPERATE_DEPTH2;
	}
  #endif
	
	//------------------------------------------------------------------------------------------------------  
  #ifndef ENABLE_3RD_CURVE 
  #pragma message("[undefined] ENABLE_3RD_CURVE")
  #elif(ENABLE_3RD_CURVE)
  else if(calibType == INT_3RD_CURVE_CMD ) {
		calibAddr  = CALI_DATA3_ADDR;
		calibDepth = MAX_OPERATE_DEPTH3;
	}
  #endif
	//------------------------------------------------------------------------------------------------------  
  else {
		MBBuf.BusError = SLAVE_DEVICE_FAILURE;
    return 1;
	}
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ReadCalbrationDataByCom 读取校准数据
  * @param  
  * @retval 
  */
void ReadCalbrationDataByCom(void)
{
  if(JudgeCalibDataAddress() return;
	
	//------------------------------------------------------------------------------------------------------  
  MBBuf.StartAddr &= 0x0fff;
  if((MBBuf.StartAddr  >= MAX_OPERATE_DEPTH) || (MBBuf.ByteNumber >  CALIB_WIDTH))
  {
    MBBuf.ByteNumber = 0;
    MBBuf.BusError = ILLEGAL_DATA_ADDRESS;
    return;
  }
  
  MBBuf.StartAddr *= CALIB_WIDTH;
  MBBuf.StartAddr += calibAddr;
  
  disable_interrupts();
  ReadCalbrationData(MBBuf.StartAddr, &MBBuf.RxPointer[3], MBBuf.ByteNumber, PARA_EEPROM);
  enable_interrupts();
  
  //systemProcessing |= WRITE_DATA_HANDLE;
  MBBuf.ByteNumber = 0;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  WriteCalbrationDataByCom 写校准数据
  * @param  
  * @retval 
  */
void WriteCalbrationDataByCom(u16 calibAddr, u16 calibDepth)
{   
  //---------------------------------------------------------------------------   
  if((securityID != (u32)COM_PASSWORD1) && (securityID != (u32)COM_PASSWORD2)) return;   
  IDvalidTime = 0;
	
  //---------------------------------------------------------------------------
  if(JudgeCalibDataAddress() return;
	
  //---------------------------------------------------------------------------
  MBBuf.StartAddr &= 0x0fff;
  if((MBBuf.StartAddr  >= calibDepth) || (MBBuf.ByteNumber >  CALIB_WIDTH))
  {
    MBBuf.ByteNumber = 0;
    MBBuf.BusError = ILLEGAL_DATA_ADDRESS;
    return;
  }
  
  disable_interrupts();  
  if(MBBuf.StartAddr == 0) WriteMeterBasicData();
  MBBuf.StartAddr *= CALIB_WIDTH;
  MBBuf.StartAddr += calibAddr;

  WriteMultiByteToEEPROM(MBBuf.StartAddr, &MBBuf.RxPointer[MBBuf.Index], MBBuf.ByteNumber, PARA_EEPROM);
  enable_interrupts();
  
  MBBuf.ByteNumber = 0;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ReadEEPROMByCom 通过总线读取EEPROM数据
  * @param  
  * @retval 
  */
void ReadEEPROMByCom(u16 RDAdr, u16 RDLen)
{
  ReadMultiByteFromEEPROM(RDAdr, &MBBuf.RxPointer[MBBuf.Index], MBBuf.ByteNumber, PARA_EEPROM);
  MBBuf.DataByte = RDLen;
  MBBuf.Index += RDLen;
  ModbusVariablePointerDec();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ReadEEPROMByCom 通过总线读取FLASH数据
  * @param  
  * @retval 
  */
void ReadFlashByCom(const unsigned char *RDAdr, u16 RDLen)
{
  u16 I;
  
  for(I=0; I<RDLen; I++)  MBBuf.RxPointer[MBBuf.Index++] = *(RDAdr+I); 
  
  MBBuf.DataByte = RDLen;
  ModbusVariablePointerDec();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ReadEEPROMByCom 通过总线读取数组数据
  * @param  
  * @retval 
  */
void ReadArrayByCom(unsigned char *RDAdr, u16 RDLen)
{
  u16 I;
  
  for(I=0; I<RDLen; I++)  MBBuf.RxPointer[MBBuf.Index++] = *(RDAdr+I); 
  
  MBBuf.DataByte = RDLen;
  ModbusVariablePointerDec();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ReadEEPROMByCom 通过总线读取数组数据
  * @param  
  * @retval 
  */
void ReadDByteByCom(u16 RDValue)
{
  tempL.DWord = RDValue;
  MBBuf.RxPointer[MBBuf.Index++] = tempL.Byte[1]; 
  MBBuf.RxPointer[MBBuf.Index++] = tempL.Byte[0]; 
  MBBuf.DataByte = 2;
  ModbusVariablePointerDec();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ReadEEPROMByCom 通过总线读取4字节数据
  * @param  
  * @retval 
  */
void ReadDWordByCom(u32 RDValue)
{
  tempL.DWord = RDValue;
  MBBuf.RxPointer[MBBuf.Index++] = tempL.Byte[3]; 
  MBBuf.RxPointer[MBBuf.Index++] = tempL.Byte[2]; 
  MBBuf.RxPointer[MBBuf.Index++] = tempL.Byte[1]; 
  MBBuf.RxPointer[MBBuf.Index++] = tempL.Byte[0]; 
  MBBuf.DataByte = 4;
  ModbusVariablePointerDec();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  WriteEEPROMByCom 通过总线直接向EEPROM数据
  * @param  
  * @retval 
  */
void WriteEEPROMByCom(u16 WRAdr, u16 WRLen)
{
  MBBuf.DataByte = WRLen;
  if(MBBuf.ByteNumber < WRLen)
  {
    MBBuf.ByteNumber = 0;
    MBBuf.BusError = ILLEGAL_DATA_ADDRESS;
    return;
  }
  
  WriteMultiByteToEEPROM(WRAdr, &MBBuf.RxPointer[MBBuf.Index], WRLen, PARA_EEPROM);
  MBBuf.Index += WRLen;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  WriteWordByCom 通过总线直接写入寄存器16bit数据并保存
  * @param  
  * @retval 
  */
u8 WriteWordByCom(u16 *WRSource, u16 WRAddr,
                    u16 WRLen,     u16 WRMax, 
                    u16 WRMin                   )
{
  //---------------------------------------------------------------------------
  MBBuf.BusError = ILLEGAL_DATA_VALUE;
  //---------------------------------------------------------------------------
  
  MBBuf.DataByte = 2;
  if(MBBuf.ByteNumber < MBBuf.DataByte) 
  {
    MBBuf.ByteNumber = 0;
    return ABORD_OPERATION; 
  }
  
  u16 I;
  
  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
  tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];
  
  //---------------------------------------------------------------------------
  MBBuf.BusError = ACKNOWLEDGE;   
  if((securityID != 0x0000AA55) && (securityID != COM_PASSWORD1) && (securityID != COM_PASSWORD2)) return ABORD_OPERATION;   
  MBBuf.BusError = 0;    //V2004
  IDvalidTime = 0;
  
  //---------------------------------------------------------------------------
  if(tempL.Word[0] > WRMax)      return ABORD_OPERATION;
  else if(tempL.Word[0] < WRMin) return ABORD_OPERATION;
  // MBBuf.BusError = 0;  V2004
  
  I = *WRSource;
  if(tempL.Word[0] == I) return ABORD_OPERATION;  
  *WRSource = WriteShortParameterToEEPROM(WRAddr, WRLen);
	
	return ABORD_OPERATION;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  WriteWordByCom 通过总线直接任意写入寄存器16bit数据
  * @param  
  * @retval 
  */
u8 FreeWriteWordByCom(u16 *WRSource, u16 WRAddr,
                        u16 WRLen,     u16 WRMax, 
                        u16 WRMin                           )
{
  //---------------------------------------------------------------------------
  MBBuf.BusError = ILLEGAL_DATA_VALUE;
  //---------------------------------------------------------------------------
  
  MBBuf.DataByte = 2;
  if(MBBuf.ByteNumber < MBBuf.DataByte) 
  {
    MBBuf.ByteNumber = 0;
    return ABORD_OPERATION; 
  }
  
  //---------------------------------------------------------------------------
  MBBuf.BusError = 0;    
  
  u16 I;
  
  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
  tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];
  
  if(tempL.Word[0] > WRMax)      return ABORD_OPERATION;
  else if(tempL.Word[0] < WRMin) return ABORD_OPERATION;
  
  I = *WRSource;
  if(tempL.Word[0] == I) return ABORD_OPERATION;
  //---------------------------------------------------------------------------

  *WRSource = WriteShortParameterToEEPROM(WRAddr, WRLen);
	return NEED_OPERATION;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  WriteDWordByCom 通过总线直接任意写入寄存器32bit数据并保存
  * @param  
  * @retval 
  */
u8 WriteDWordByCom(u32 *WRSource, u16 WRAddr,u16 WRLen, 
                     u32 WRMax, u32 WRMin                    )
{
  //---------------------------------------------------------------------------
  MBBuf.BusError = ILLEGAL_DATA_VALUE;
  //---------------------------------------------------------------------------
  
  MBBuf.DataByte = 4;
  if(MBBuf.ByteNumber < MBBuf.DataByte) 
  {
    MBBuf.ByteNumber = 0;
    return ABORD_OPERATION; 
  }
  
  //---------------------------------------------------------------------------
  tempDev.Byte[3] = MBBuf.RxPointer[MBBuf.Index++];
  tempDev.Byte[2] = MBBuf.RxPointer[MBBuf.Index++];
  tempDev.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
  tempDev.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];
  
  //---------------------------------------------------------------------------
  MBBuf.BusError = ACKNOWLEDGE;   
  if((securityID != 0x0000AA55) && (securityID != COM_PASSWORD1) && (securityID != COM_PASSWORD2)) return ABORD_OPERATION;   
  MBBuf.BusError = 0;    //V2004
  IDvalidTime = 0;
  
  //---------------------------------------------------------------------------
  if(tempDev.DWord[0] > WRMax)      return ABORD_OPERATION;
  else if(tempDev.DWord[0] < WRMin) return ABORD_OPERATION;
  //MBBuf.BusError = 0;  V2004
  
  tempDev.DWord[1] = *WRSource;
  if(tempDev.DWord[0] == tempDev.DWord[1]) return ABORD_OPERATION;
  //---------------------------------------------------------------------------
  
  *WRSource = WriteParameterToEEPROM(WRAddr, WRLen);
	
	return NEED_OPERATION;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  SetWordCmdByCom 通过总线直接设置16bit命令
  * @param  
  * @retval 
  */
u8 SetWordCmdByCom(u16 *WRSource)
{
  //---------------------------------------------------------------------------
  MBBuf.BusError = ILLEGAL_DATA_VALUE;
  //---------------------------------------------------------------------------
  
  MBBuf.DataByte = 2;
  if(MBBuf.ByteNumber < 2) 
  {
    MBBuf.ByteNumber = 0;
    return ABORD_OPERATION; 
  }
  
  //---------------------------------------------------------------------------
  MBBuf.BusError = ACKNOWLEDGE;   
  if((securityID != 0x0000AA55) && (securityID != COM_PASSWORD1) && (securityID != COM_PASSWORD2)) return ABORD_OPERATION;   
  MBBuf.BusError = 0;    //V2004
  IDvalidTime = 0;
  
  //---------------------------------------------------------------------------
 
  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
  tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];
  
  *WRSource = tempL.Word[0];
  return  NEED_OPERATION;	
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  SetWordCmdByCom 通过总线直接任意设置16bit命令
  * @param  
  * @retval 
  */
u8 FreeSetWordCmdByCom(u16 *WRSource)
{
  MBBuf.DataByte = 2;
  if(MBBuf.ByteNumber < 2) 
  {
    MBBuf.ByteNumber = 0;
    MBBuf.BusError = ILLEGAL_DATA_VALUE;
    return ABORD_OPERATION; 
  }
  
  MBBuf.BusError = 0;
    
  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
  tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];
  
  *WRSource = tempL.Word[0];
	
	return NEED_OPERATION;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  SetWordCmdByCom 通过总线直接设置32bit命令
  * @param  
  * @retval 
  */
u8 SetDWordCmdByCom(u32 *WRSource)
{
  //---------------------------------------------------------------------------
  MBBuf.BusError = ILLEGAL_DATA_VALUE;
  
  MBBuf.DataByte = 4;
  if(MBBuf.ByteNumber < MBBuf.DataByte) 
  {
    MBBuf.ByteNumber = 0;
		return ABORD_OPERATION;
  }
  
  //---------------------------------------------------------------------------
  MBBuf.BusError = ACKNOWLEDGE;   
  if((securityID != 0x0000AA55) && (securityID != COM_PASSWORD1) && (securityID != COM_PASSWORD2)) return ABORD_OPERATION;   
  MBBuf.BusError = 0;    //V2004
  IDvalidTime = 0;
 
  tempL.Byte[3] = MBBuf.RxPointer[MBBuf.Index++];
  tempL.Byte[2] = MBBuf.RxPointer[MBBuf.Index++];
  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
  tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];
  
  *WRSource = tempL.DWord;
	
	return NEED_OPERATION;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  SetWordCmdByCom 通过总线直接任意设置32bit命令
  * @param  
  * @retval 
  */
u8 FreeSetDWordCmdByCom(u32 *WRSource)
{
  MBBuf.DataByte = 4;
  if(MBBuf.ByteNumber < MBBuf.DataByte) 
  {
    MBBuf.ByteNumber = 0;
    //---------------------------------------------------------------------------  
    MBBuf.BusError = ILLEGAL_DATA_VALUE;
    //---------------------------------------------------------------------------  
    return ; 
  }
  
  //---------------------------------------------------------------------------  
  MBBuf.BusError = 0;
  //---------------------------------------------------------------------------  
  
  tempL.Byte[3] = MBBuf.RxPointer[MBBuf.Index++];
  tempL.Byte[2] = MBBuf.RxPointer[MBBuf.Index++];
  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
  tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];
  
  *WRSource = tempL.DWord;
  
  return NEED_OPERATION;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  WriteMeterBasicData 保存仪表内部基本信息
  * @param  
  * @retval 
  */
//保存内部采样数据
void WriteMeterBasicData(void)
{
   u16 I,J=0;
   unsigned char temp[ANX*2];
  
   for(I=0; I<ANX; I++)
   {
     temp[J++] = voltageDetected[I] & 0xFF;
     temp[J++] = voltageDetected[I] >> 8;
   }
   WriteMultiByteToEEPROM(BASIC_DATA_BASE, temp, BASIC_DATA_BYTE_MAX, PARA_EEPROM);
}

#endif
