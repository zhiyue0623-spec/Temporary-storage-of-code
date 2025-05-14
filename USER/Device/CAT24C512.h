#ifndef __CAT24C512_H_
#define __CAT24C512_H_

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE_USE_CAT24C512 define start -------------------------------------------------*/
#ifndef ENABLE_USE_CAT24C512
#define ENABLE_USE_CAT24C512      0
#endif
#if(ENABLE_USE_CAT24C512)
/* --------------------------------------------------------------------------------*/

#ifndef EEPROM_SIZE
#define EEPROM_SIZE   65536
#endif
    
#define  WAIT_WRITE_OVER   5
#define  I2C_TIME_OUT      10
#define  I2C_Master_Transmit(DevAddress, pData, Size)                   HAL_I2C_Master_Transmit(&hi2c1, DevAddress, pData, Size, I2C_TIME_OUT);
#define  I2C_Master_Receive(DevAddress, pData, Size)                    HAL_I2C_Master_Receive(&hi2c1, DevAddress, pData, Size, I2C_TIME_OUT);
#define  I2C_Mem_Write(DevAddress, MemAddress, MemAddSize, pData, Size) HAL_I2C_Mem_Write(&hi2c1, DevAddress, MemAddress, MemAddSize, pData, Size, I2C_TIME_OUT);
#define  I2C_Mem_Read(DevAddress, MemAddress, MemAddSize, pData, Size)  HAL_I2C_Mem_Read(&hi2c1, DevAddress, MemAddress, MemAddSize, pData, Size, I2C_TIME_OUT);

#define  WriteMultiByteToFRAM(address, wrtData, dataLenth)   WriteMultiByteToEEPROM(address, wrtData, dataLenth, PARA_EEPROM);
#define  ReadMultiByteFromFRAM(address, wrtData, dataLenth)  ReadMultiByteFromEEPROM(address, wrtData, dataLenth, PARA_EEPROM);

extern u32 isReadParameterOK;
//******************************************************************************
void EnableWriteEEPROM(void);
void DisableWriteEEPROM(void);
void EEPROMInit(void);
void WaitWriteOver(u8 eepromAdr);
void WriteByteToEEPROM(u16 address, u8 wrtData, u8 eepromAdr);
u8 ReadByteFromEEPROM(u16 address, u8 eepromAdr);
void ResetWriteAddr(u16 address, u8 eepromAdr);
void WriteMultiByteToEEPROM(u16 address, u8 *wrtData, u16 dataLenth, u8 eepromAdr);
void ReadMultiByteFromEEPROM(u16 address, u8 *wrtData, u16 dataLenth, u8 eepromAdr);
void ClearMultiByteToEEPROM(u16 address, u8 dataLenth, u8 eepromAdr);
u32 ReadParameterFromEEPROM(u16 parameterAdr, u16 parameterLen, u32 parameterDefault);
u32 WriteParameterToEEPROM(u16 WRAddr, u16 WRLen);
u16 WriteShortParameterToEEPROM(u16 WRAddr, u16 WRLen);

#if(!REC_ACC_USE_FRAM)
//void WriteMultiByteToFRAM(u16 address, u8 *wrtData, u8 dataLenth);
//void ReadMultiByteFromFRAM(u16 address, u8 *wrtData, u8 dataLenth);
#endif

 /* --------------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_CAT24C512 define endif------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* __CAT24C512_H__ */
