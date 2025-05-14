#include "../User/Main/HeaderFileList.h"
#include "../User/Device/MB85RS16.h"

#if 0

/******************************************************************************/
void FRAMInit(void)
{
   MB85WP_OUT();
   SET_MB85WP();
   
   MB85CS_OUT();
   SET_MB85CS();
}

/******************************************************************************/
void EnableFRAM(void)
{
   MB85CS_OUT();
   CLR_MB85CS();
}

/******************************************************************************/
void DisableFRAM(void)
{
   MB85CS_OUT();
   SET_MB85CS();
}

/******************************************************************************/
void EnableFRAMWrite(void)
{
   MB85WP_OUT();
   EN_FRAM_WRITE();
}

/******************************************************************************/
void DisableFRAMWrite(void)
{
   MB85WP_OUT();
   DIS_FRAM_WRITE();
}

/******************************************************************************/
void ProtectFRAM(void)
{
   EnableFRAMWrite();
   
   EnableFRAM();
   SPIWriteData(FRAM_WREN);
   DisableFRAM();
     
   EnableFRAM();
   SPIWriteData(FRAM_WRSR);
   SPIWriteData(FULL_ARRAY_PROTECTION);
   DisableFRAM();
   
   EnableFRAM();
   SPIWriteData(FRAM_WRDI);
   DisableFRAM();
   DisableFRAMWrite();
}

/******************************************************************************/
void UnProtectFRAM(void)
{  
   EnableFRAMWrite();
   EnableFRAM();
   SPIWriteData(FRAM_WREN);
   DisableFRAM();
   
   EnableFRAM();
   SPIWriteData(FRAM_WRSR);
   SPIWriteData(NO_PROTECTION);
   DisableFRAM();
   
   EnableFRAM();
   SPIWriteData(FRAM_WREN);
   DisableFRAM();   
}

/******************************************************************************/
void WriteByteToFRAM(u16 address, u8 data)
{
   EnableSPI(SPI_MODE1);

   UnProtectFRAM();
   
   EnableFRAM();
   SPIWriteData(FRAM_WRITE);
   SPIWriteData(address>>8);
   SPIWriteData(address);
   SPIWriteData(data);
   DisableFRAM();

   ProtectFRAM();
   DisableSPI();
}

/******************************************************************************/
u8 ReadByteFromFRAM(u16 address)
{
   u8 data;
   
   EnableSPI(SPI_MODE1);
   
   EnableFRAM();   
   SPIWriteData(FRAM_READ);
   SPIWriteData(address>>8);
   SPIWriteData(address);
   data = SPIReadData();
   DisableFRAM();
   
   DisableSPI();
   
   return data;
}

/******************************************************************************/
void WriteMultiByteToFRAM(u16 address, u8 *pointer, u8 length)
{
   u8 I;
     
   EnableSPI(SPI_MODE1);
   UnProtectFRAM();
      
   EnableFRAM();
   SPIWriteData(FRAM_WRITE);
   SPIWriteData(address>>8);
   SPIWriteData(address);
   for(I=0; I<length; I++) 
   {
      SPIWriteData(*pointer); 
      pointer++;
   }

   DisableFRAM();

   ProtectFRAM();
   DisableSPI();
}

/******************************************************************************/
void ReadMultiByteFromFRAM(u16 address, u8 *pointer, u8 length)
{
   u16 I;
   
   EnableSPI(SPI_MODE1);
   
   EnableFRAM();   
   SPIWriteData(FRAM_READ);
   SPIWriteData(address>>8);
   SPIWriteData(address);
   for(I=0; I<length; I++) *(pointer+I) = SPIReadData();
   DisableFRAM();
   DisableSPI();
}

/******************************************************************************/
bool ReadFRAMDeviceID(void)
{
   u8 temp[2];
   
   DisableFRAM();
   EnableSPI(SPI_MODE1);
   delay_10us(10);
   EnableFRAM();
   
   SPIWriteData(FRAM_RDID);
   temp[0] = SPIReadData();
   temp[1] = SPIReadData();
   SPIReadData();
   SPIReadData();
   
   DisableFRAM();
   DisableSPI();
   
   if(temp[0] != 0x04) return 1;
   if(temp[1] != 0x7f) return 1;
   return 0;
}

#endif
