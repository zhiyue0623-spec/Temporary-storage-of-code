#include "../Main/HeaderFileList.h"
#include "../User/Protocol/MODBUS.h"

//==============================================================================
u8 isOldProtocol; 
MODBUS_HandleTypeDef MBBuf;
static u32 mbRegTest;
TypeLong tempL;
int I;





/* Function ------------------------------------------------------------------*/
/**
  * @brief  modbus crc效验
  * @param  Data_Array：待效验的数组地址
	*         DataLength：效应字节长度
  * @retval CRCTemp：16bit效验值
  */
u16 ModBusCRC(u8  *Data_Array , u8 DataLength)   //获取CRC
{
  u32 i, j;
  u16 CRCTemp;
  
  CRCTemp = 0xffff;
  for(i = 0; i<=DataLength; i++)
  {
    CRCTemp = CRCTemp ^ Data_Array[i];
    for(j=0; j<=7; j++)
    {
      if((CRCTemp & 0x0001)==0x0001) 
      {
        CRCTemp >>= 1;
        CRCTemp ^= 0xa001;
      }	
      else CRCTemp >>= 1;
    }
  }
  
  return  CRCTemp;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  modbus 错误帧格式
  * @param  ErrorCode：错误代码
  * @retval none
  */
void ModBusErrorInfo(u8 ErrorCode)
{
  MBBuf.RxPointer[1] |= 0x80; 					                    //返回执行错误
  MBBuf.RxPointer[2]  = 1;					                        //字节长度1	
  MBBuf.RxPointer[3]  = ErrorCode;	                        //返回详细错误代码：功能码错误 本设备不支持此功能
  MBBuf.TxdLen        = 5;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  判断操作寄存器是否完成
  * @param  none
  * @retval 1：还有值， 0：完成
  */
u8 ModbusVariablePointerDec(void)
{
  if(MBBuf.ByteNumber < MBBuf.DataByte) {
    MBBuf.ByteNumber = 0;
    return 1;
  }
 
  MBBuf.ByteNumber -= MBBuf.DataByte;  
  if(MBBuf.ByteNumber < 2) {
    MBBuf.ByteNumber = 0;
    return 1;
	}

  MBBuf.DataByte  >>= 1;
  MBBuf.StartAddr  += MBBuf.DataByte;    
  return 0;
}   

/* Function ------------------------------------------------------------------*/
/**
  * @brief  将读取的值拷贝到发送缓存区，并判断是否完成
  * @param  none
  * @retval none
  */
void CopyDataAndJudgeComplete(void)
{
  u32 I;
  for(I=1; I<= MBBuf.DataByte; I++) MBBuf.RxPointer[MBBuf.Index++] = tempL.Byte[MBBuf.DataByte-I];
  
  ModbusVariablePointerDec();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  MODBUS读取寄存器值，分为厂家寄存器和用户寄存器
  * @param  none
  * @retval none
  */
void ModBusReadMultiByte(void)
{  
  if(MBBuf.StartAddr < INT_PARAMETER_PROTOCOL)  UserReadDataProtocol();
  else                                          InternalReadParameterProtocol();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  MODBUS写入寄存器值，分为厂家寄存器和用户寄存器
  * @param  none
  * @retval none
  */
void ModBusWriteMultiByte(void)
{  
  if(MBBuf.StartAddr < INT_PARAMETER_PROTOCOL) UserWriteDataProtocol();
  else                                         InternalWriteParameterProtocol();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  将待发送数据进行CRC效验
  * @param  none
  * @retval none
  */
void ComputeTxdDataCRC(void)
{
  tempL.Word[0] = ModBusCRC(MBBuf.RxPointer, MBBuf.TxdLen-2);	                        //计算CRC
  MBBuf.RxPointer[MBBuf.TxdLen]   = tempL.Byte[1];
  MBBuf.RxPointer[MBBuf.TxdLen-1] = tempL.Byte[0]; 
  MBBuf.TxdLen++;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  MODBUS数据处理
  * @param  none
  * @retval none
  */
void ModBusDataProcessing(void)
{
  MBBuf.BusError = 0;
	//strncpy( (char *)MBBuf.RxPointer, (char *)MBBuf.RxPointer, 12);
  switch(MBBuf.RxPointer[1])
  { 
  case READ_HOLDING_REGISTERS:                                                  //读取保持寄存器0x03
    MBBuf.StartAddr  = ((u16)MBBuf.RxPointer[2] << 8) | (u16)MBBuf.RxPointer[3]; 
    MBBuf.ByteNumber = ((u16)MBBuf.RxPointer[4] << 8) | (u16)MBBuf.RxPointer[5];
    
    if(MBBuf.ByteNumber > ENABLE_REG_MAX) {
		   MBBuf.BusError = SLAVE_DEVICE_FAILURE; 
		   break; 
		}
    MBBuf.ByteNumber <<= 1;		//乘2，寄存器数转字节数
    MBBuf.TxdLen       = MBBuf.ByteNumber;
    MBBuf.RxPointer[2] = MBBuf.TxdLen;//返回数据的字节数
    MBBuf.TxdLen  += 4;
		// read data
		MBBuf.Index = 3;
		//Test_ModBusDataRead();//把数据放入寄存器
    ModBusReadMultiByte();
    break;
    
  case PRESET_SINGLE_REGISTER:	                                              	//预置单寄存器0x06
    MBBuf.StartAddr  = MBBuf.StartAddr  = ((u16)MBBuf.RxPointer[2] << 8) | (u16)MBBuf.RxPointer[3]; 
    MBBuf.EndAddr    = MBBuf.StartAddr + 1;
    MBBuf.TxdLen  = 7;
    MBBuf.ByteNumber = 2;
	  MBBuf.Index = 4;  // 接收到的数据有效起始
    ModBusWriteMultiByte();
		//Test_ModBusDataWrite();
    break;
    
  case PRESET_MULTIPLE_REGISTERS :	                                            //预置多寄存器0x10
    MBBuf.StartAddr = MBBuf.StartAddr  = ((u16)MBBuf.RxPointer[2] << 8) | (u16)MBBuf.RxPointer[3]; 
    MBBuf.ByteNumber = ((u16)MBBuf.RxPointer[4] << 8) | (u16)MBBuf.RxPointer[5];
    if(MBBuf.ByteNumber > ENABLE_REG_MAX) {
      MBBuf.BusError = SLAVE_DEVICE_FAILURE;
      break; 
    }
    
    MBBuf.EndAddr = MBBuf.StartAddr + MBBuf.ByteNumber;
    MBBuf.ByteNumber <<= 1;
    //准备返回数据
    MBBuf.RxPointer[1] = 0x10;	 
    MBBuf.TxdLen = 7;
		MBBuf.Index  = 7;
    ModBusWriteMultiByte();
    break;
    
  case ERROR_TEST :	                                                                //错误诊断
    if (MBBuf.RxPointer[0] != 0x00)                                                     //如果不是广播地址 则回复 否则静默
      break;
    
  default: //功能码未识别
    MBBuf.BusError = ILLEGAL_FUNCTION;
    break;
  }
  
  if(MBBuf.BusError != 0) ModBusErrorInfo(MBBuf.BusError); 
  if(MBBuf.RxPointer[0] == 0x00) { MBBuf.TxdLen = 0; return; }                             //广播地址 静默
  if(MBBuf.TxdLen == 0) return;
  ComputeTxdDataCRC();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  MODBUS协议判断
  * @param  none
  * @retval 0：协议错误; 1: 协议正确
  */
u8 ModBusProtocolDetection(void)
{
  u16 CRCTempRX, CRCTempCX;
  
  MBBuf.TxdLen = 0;             
  if(MBBuf.RxdLen < 5) return 0; 

  //if((MBBuf.RxPointer[0] != 0) && (MBBuf.RxPointer[0] != localAddress))        // 地址错误
  if(MBBuf.RxPointer[0] != localAddress)  return 0;                              // 地址错误
    
  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.RxdLen-1];
  tempL.Byte[0] = MBBuf.RxPointer[MBBuf.RxdLen-2];
  CRCTempRX = tempL.Word[0];
  CRCTempCX = ModBusCRC(MBBuf.RxPointer, MBBuf.RxdLen-3);                        // 计算CRC
  if(CRCTempRX != CRCTempCX) return 0;                                           // CRC错误

  return 1;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  
  * @param  none
  * @retval 0：协议错误; 1: 协议正确
  */
__weak void UserReadDataProtocol(void)
{
  MBBuf.DataByte = 0;
  while(1)
  {
    if(ModbusVariablePointerDec()) return;		

    MBBuf.DataByte = 2;
		switch(MBBuf.StartAddr)
		{
			case 0: tempL.Word[0] = (u16)mbRegTest; break;
			case 1: tempL.DWord   = mbRegTest; MBBuf.DataByte = 4; break;
			default:
				tempL.Word[0]  = 0; 
			  break;
		}
		
    for(I=1; I<=MBBuf.DataByte; I++) MBBuf.RxPointer[MBBuf.Index++] = tempL.Byte[MBBuf.DataByte-I];
    ModbusVariablePointerDec();
  }
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  
  * @param  none
  * @retval 0：协议错误; 1: 协议正确
  */
__weak void InternalReadParameterProtocol(void)
{
  MBBuf.DataByte = 0;
  while(1)
  {
    if(ModbusVariablePointerDec()) return;		
		
    MBBuf.DataByte = 2;
		switch(MBBuf.StartAddr)
		{
			case 8000: tempL.Word[0] = (u16)mbRegTest; break;
			case 8001: tempL.DWord   = mbRegTest; MBBuf.DataByte = 4; break;
			default:
				tempL.Word[0]  = 0; 
			  break;
		}
    for(I=1; I<=MBBuf.DataByte; I++) MBBuf.RxPointer[MBBuf.Index++] = tempL.Byte[MBBuf.DataByte-I];

  }
}
	

/* Function ------------------------------------------------------------------*/
/**
  * @brief  MODBUS写入寄存器值，分为厂家寄存器和用户寄存器
  * @param  none
  * @retval none
  */
__weak void UserWriteDataProtocol(void)
{
  MBBuf.DataByte = 0;
  while(1)
  {
    if(ModbusVariablePointerDec()) return;
		
    MBBuf.DataByte = 2;		
	  switch(MBBuf.StartAddr)
		{
			case 8000: 
				MBBuf.DataByte = 2;
				if(MBBuf.ByteNumber < MBBuf.DataByte) break;
        tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
        tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];			
			
			  tempL.Word[0] = (u16)mbRegTest; 
		   	break;
			
			case 8001: 
				MBBuf.DataByte = 4; 
				if(MBBuf.ByteNumber < MBBuf.DataByte) break;
        tempL.Byte[3] = MBBuf.RxPointer[MBBuf.Index++];
        tempL.Byte[2] = MBBuf.RxPointer[MBBuf.Index++];		
			  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
        tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];		
			  mbRegTest = tempL.DWord;
			  break;
			
			default:
			  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
        tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];	
			  MBBuf.DataByte = 2; 
			  break;
		}
  }
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  MODBUS写入寄存器值，分为厂家寄存器和用户寄存器
  * @param  none
  * @retval none
  */
__weak void InternalWriteParameterProtocol(void)
{
  MBBuf.DataByte = 0;
  while(1)
  {
    if(ModbusVariablePointerDec()) return;

    MBBuf.DataByte = 2;		
	  switch(MBBuf.StartAddr)
		{
			case 0: 
				MBBuf.DataByte = 2;
				if(MBBuf.ByteNumber < MBBuf.DataByte) break;
        tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
        tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];			
			
			  tempL.Word[0] = (u16)mbRegTest; 
		   	break;
			
			case 1: 
				MBBuf.DataByte = 4; 
				if(MBBuf.ByteNumber < MBBuf.DataByte) break;
        tempL.Byte[3] = MBBuf.RxPointer[MBBuf.Index++];
        tempL.Byte[2] = MBBuf.RxPointer[MBBuf.Index++];		
			  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
        tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];		
			  mbRegTest = tempL.DWord;
			  break;
			
			default:
			  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
        tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];	
			  MBBuf.DataByte = 2; 
			  break;
		}
  }
}
void Test_ModBusDataRead(void)
{
	#ifdef DP2317_MF6600
	u32 I;
  MBBuf.DataByte = 0;
  while(1)
  {
    if(ModbusVariablePointerDec()) return;		
		
    MBBuf.DataByte = 2;
		switch(MBBuf.StartAddr)
		{
			case 0x8000: //ADC_CS
				tempL.Word[0] = sample.ExtADCResultCS; 
			break;
			case 0x8001: //ADC_CSB_AIN0
				tempL.Word[0] = sample.V_IRH;
			break;
			case 0x8006:
				tempL.Word[0] = sample.V_VRH;
			break;
			case 0x8007:
				tempL.Word[0] = sample.ExtADCResultCS_code;
			break;
			case 0x8008:
				tempL.Word[0] = sample.V_IRH_code;
			break;
			case 0x8009:
				tempL.Word[0] = sample.V_VRH_code;
			break;
			case 0x8002:
				tempL.Word[0] = voltagedetected.SystemVoltage;
			break;
			case 0x8003:
				tempL.Word[0] = voltagedetected.PCBtemperature;
			break;
			case 0x8004:
				tempL.Word[0] = clocktype.sysclk;
			break;
			case 0x8005:
				tempL.Word[0] = clocktype.rtcclk;
			break;
			default:
				tempL.Word[0]  = 0; 
			break;
		}
    for(I=1; I<=MBBuf.DataByte; I++) 
		MBBuf.RxPointer[MBBuf.Index++] = tempL.Byte[MBBuf.DataByte-I];

  }
	#endif
}

void Test_ModBusDataWrite(void)
{
	MBBuf.DataByte = 0;
  while(1)
  {
    if(ModbusVariablePointerDec()) return;
		
    MBBuf.DataByte = 2;		
	  switch(MBBuf.StartAddr)
		{
			case 0x8000: 
				MBBuf.DataByte = 2;
				if(MBBuf.ByteNumber < MBBuf.DataByte) break;
        tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
        tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];			
			
			  tempL.Word[0] = (u16)mbRegTest; 
		   	break;
			
			case 0x8004: 
				MBBuf.DataByte = 2; 
				if(MBBuf.ByteNumber < MBBuf.DataByte) break;	
			  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
        tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];		
			  clocktype.sysclk = tempL.Word[0];
				clocktype.state.sysclk_flag = 1;
			  break;
			
			case 0x8005: 
				MBBuf.DataByte = 2; 
				if(MBBuf.ByteNumber < MBBuf.DataByte) break;	
			  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
        tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];		
			  clocktype.rtcclk = tempL.Word[0];
				clocktype.state.rtcclk_flag = 1;
			  break;
			
			
			
			default:
			  tempL.Byte[1] = MBBuf.RxPointer[MBBuf.Index++];
        tempL.Byte[0] = MBBuf.RxPointer[MBBuf.Index++];	
			  MBBuf.DataByte = 2; 
			  break;
		}
  }
}

