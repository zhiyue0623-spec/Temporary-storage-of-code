#include "../User/Main/HeaderFileList.h"
#include "../User/Device/CAT24C512.h"

//==============================================================================

u32 isReadParameterOK;

#if 0
/******************************************************************************/
void EnableWriteEEPROM(void)
{
  HAL_GPIO_WritePin(EEPROM_WP_GPIO_Port, EEPROM_WP_Pin, OUT_LOW);              
}

/******************************************************************************/
void DisableWriteEEPROM(void)
{
  HAL_GPIO_WritePin(EEPROM_WP_GPIO_Port, EEPROM_WP_Pin, OUT_HIGH);  
}

/******************************************************************************/
void EEPROMInit(void)
{
  GPIO_InitStruct.Pin = EEPROM_WP_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(EEPROM_WP_GPIO_Port, &GPIO_InitStruct);
  DisableWriteEEPROM();
  
  //I2C_Init();
}

/******************************************************************************/
void WaitWriteOver(u8 eepromAdr)
{
     u32 I;
     u32 staus;
     
     for(I=0; I<8; I++)
     {
        delay_ms(1);
        I2C_Start();
        staus = I2C_Write(0xa0 | eepromAdr);
        I2C_Stop();  
        if(staus == 0) return;   
     } 
  

  //delay_ms(WAIT_WRITE_OVER);
}

/******************************************************************************/
void WriteByteToEEPROM(u16 address, u8 wrtData, u8 eepromAdr)
{  
   EnableWriteEEPROM();
   
   I2C_Start();
   I2C_Write(0xa0 | eepromAdr);
   I2C_Write(address>>8);
   I2C_Write(address);
   
   I2C_Write(wrtData);  
   I2C_Stop();
   
   WaitWriteOver(eepromAdr);
   
   DisableWriteEEPROM();
}

/******************************************************************************/
u8 ReadByteFromEEPROM(u16 address, u8 eepromAdr) 
{
  u8 data;
  
  //I2C_Mem_Read(0xa0 | eepromAdr, address, I2C_MEMADD_SIZE_16BIT, &data, 1);
  
   I2C_Start();
   I2C_Write(0xa0 | eepromAdr);
   I2C_Write(address>>8);
   I2C_Write(address);
   
   I2C_Start();
   I2C_Write(0xa1 | eepromAdr);
   data = I2C_Read();
   I2C_Stop();
   
  return data;
}

/******************************************************************************/
void ResetWriteAddr(u16 address, u8 eepromAdr)
{
  I2C_Stop();
  WaitWriteOver(eepromAdr);
  
  I2C_Start();
  I2C_Write(0xa0 | eepromAdr);
  I2C_Write(address>>8);
  I2C_Write((u8)address);
}

/******************************************************************************/
void WriteMultiByteToEEPROM(u16 address, u8 *wrtData, u16 dataLenth, u8 eepromAdr)
{
// u8 tempAdr;
  
// EnableWriteEEPROM();
  
//  while(1)
//  {
//    tempAdr = 0x40 -  (u8)(address & 0x003f);
//    if(tempAdr >= dataLenth)
//    {
//      //I2C_Mem_Write(0xa0 | eepromAdr, address, I2C_MEMADD_SIZE_16BIT, wrtData, dataLenth);
//      WaitWriteOver(eepromAdr);         
//      break;
//    }
//    else
//    {
//      I2C_Mem_Write(0xa0 | eepromAdr, address, I2C_MEMADD_SIZE_16BIT, wrtData, tempAdr);
//      WaitWriteOver(eepromAdr);
//      
//      wrtData += tempAdr;
//      address += tempAdr;
//      dataLenth -= tempAdr;
//    }
//  } 
  
// DisableWriteEEPROM(); 

   u16 temp, I;

   EnableWriteEEPROM();
   
   I2C_Start();
   I2C_Write(0xa0 | eepromAdr);
   I2C_Write(address>>8);
   I2C_Write((u8)address);
   for(I=0; I<dataLenth; I++) 
   {
      I2C_Write(*wrtData); 
      wrtData++;
      address++;     
      temp  = address;
      temp &= 0x00ff;
           if(temp == 0x0000) ResetWriteAddr(address, eepromAdr);
      else if(temp == 0x0040) ResetWriteAddr(address, eepromAdr);
      else if(temp == 0x0080) ResetWriteAddr(address, eepromAdr);
      else if(temp == 0x00C0) ResetWriteAddr(address, eepromAdr);
   }
   
   I2C_Stop();
   WaitWriteOver(eepromAdr);   
   
   DisableWriteEEPROM(); 
  
}

/******************************************************************************/
void ReadMultiByteFromEEPROM(u16 address, u8 *wrtData, u16 dataLenth, u8 eepromAdr)
{
  //I2C_Mem_Read(0xa0 | eepromAdr, address, I2C_MEMADD_SIZE_16BIT, wrtData, dataLenth);
  
   u16 I;

   //EnableWriteEEPROM();
   
   I2C_Start();
   I2C_Write(0xa0 | eepromAdr);
   I2C_Write(address>>8);
   I2C_Write((u8)address);
   
   I2C_Start();
   I2C_Write(0xa1 | eepromAdr);
   *wrtData = I2C_Read();
   for(I=1; I<dataLenth; I++) 
   {
      I2C_Ack();
      wrtData++;     
      *wrtData = I2C_Read();
   }
   I2C_Stop();
}

/******************************************************************************/
void ClearMultiByteToEEPROM(u16 address, u8 dataLenth, u8 eepromAdr)
{
  //   u8 I;
  //   u16 temp;
  //   
  EnableWriteEEPROM();
  //   
  //   I2C_Start();
  //   I2C_Write(0xa0 | eepromAdr);
  //   I2C_Write(address>>8);
  //   I2C_Write((u8)address);
  //   for(I=0; I<dataLenth; I++) 
  //   {
  //      I2C_Write(0xff); 
  //      address++;     
  //      temp  = address;
  //      temp &= 0x00ff;
  //           if(temp == 0x0000) ResetWriteAddr(address, eepromAdr);
  //      else if(temp == 0x0040) ResetWriteAddr(address, eepromAdr);
  //      else if(temp == 0x0080) ResetWriteAddr(address, eepromAdr);
  //      else if(temp == 0x00C0) ResetWriteAddr(address, eepromAdr);
  //   }
  //   
  //   I2C_Stop();
  //   WaitWriteOver(eepromAdr);   
  DisableWriteEEPROM();
}

/******************************************************************************/
u32 ReadParameterFromEEPROM(u16 parameterAdr, u16 parameterLen, u32 parameterDefault)
{
  // for meter factor
  tempDev.DWord[0] = 0;
  ReadMultiByteFromEEPROM(parameterAdr, tempDev.Byte, parameterLen, PARA_EEPROM);
  parameterLen--;
  
  if(tempDev.Byte[parameterLen] != CRC8(tempDev.Byte, parameterLen))
  {
     tempDev.DWord[0] = (u32)parameterDefault;
     isReadParameterOK = 0;
  }
  else  
  {
     tempDev.Byte[parameterLen] = 0;
     isReadParameterOK = 1;
  }
  
  return tempDev.DWord[0];
}

/******************************************************************************/
u32 WriteParameterToEEPROM(u16 WRAddr, u16 WRLen)
{
  u16 I;
  
  I = WRLen - 1;
  tempDev.Byte[I] = CRC8(tempDev.Byte, I);
  WriteMultiByteToEEPROM(WRAddr, tempDev.Byte, WRLen, PARA_EEPROM); 
  tempDev.DWord[0] = 0;
  ReadMultiByteFromEEPROM(WRAddr, tempDev.Byte, WRLen, PARA_EEPROM); 
  tempDev.Byte[I] = 0;
  return tempDev.DWord[0];
}

/******************************************************************************/
u16 WriteShortParameterToEEPROM(u16 WRAddr, u16 WRLen)
{
   u16 I;
   
   I = WRLen - 1;
   tempL.Byte[I] = CRC8(tempL.Byte, I);
   WriteMultiByteToEEPROM(WRAddr, tempL.Byte, WRLen, PARA_EEPROM); 
   ReadMultiByteFromEEPROM(WRAddr, tempL.Byte, WRLen, PARA_EEPROM); 

   tempL.Byte[I] = 0;
   return tempL.Word[0];
}

#endif
