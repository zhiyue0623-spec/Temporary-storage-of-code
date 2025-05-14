#include "../User/Main/HeaderFileList.h"
#include "../User/Device/MCP9808.h"

/* ENABLE_USE_MCP9808 define start--------------------------------------------------*/
#if(ENABLE_USE_MCP9808)
/* --------------------------------------------------------------------------------*/

void WriteWordRegister(u8 regBuf, u16 regData)
{
  I2CReadByteAddrData(regBuf, regData, 2, MCP_ADR);
}

u16 ReadWordRegister(u8 regBuf)
{
   TypeWord tempInt;
   
   I2CReadByteAddrData(regBuf, tempInt, 2,MCP_ADR);
   return tempInt.Word;   
}

void WriteByteRegister(u8 regBuf, u8 regData)
{ 
	 I2CWriteByteAddrData(regBuf, regData, 1, MCP_ADR);
}

u16 ReadByteRegister(u8 regBuf)
{
   u8 temp;
   
   I2CReadByteAddrData(regBuf, temp, 1, MCP_ADR);
   return temp;   
}

void MCP9808Init(void)
{
  WriteWordRegister(CONFIG, CONVERSION);
  WriteByteRegister(RREG, RESULT_0_25_BIT);
}

s16 ReadMCP9808Temperature(void)
{
  s32 tempLongInt;
  
  tempLongInt = (u32)ReadWordRegister(TA);
  WriteWordRegister(CONFIG, SHUT_DOWN);
  tempLongInt &= 0x1fff;
	if(tempLongInt >= 0x1000){
	  tempLongInt &= 0xFFF;
	  tempLongInt  = 0xFFF - tempLongInt;
    tempLongInt  *= 6400;                                                        // 0.0625*1024*100 
    tempLongInt >>= 10;  
		tempLongInt  *= -1;
  }
	else {
    tempLongInt  *= 6400;                                                        // 0.0625*1024*100 
    tempLongInt >>= 10;                                                          // /1024
  }
	
	return (s16)tempLongInt;
}

void MCP9808LowPowerMode(void)
{
  WriteWordRegister(CONFIG, SHUT_DOWN);
}

/* ENABLE_USE_MCP9808 define endif--------------------------------------------------*/
#endif
