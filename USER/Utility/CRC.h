#ifndef __CRC_h__
#define __CRC_h__

#define CRC16_POLY          0x1021;
#define CRC16_INIT_VAL      0

unsigned char CRC8(unsigned char *ucDptr, unsigned char ucLen);   
unsigned int SlowCRC16(unsigned int sum, unsigned long int codeAdr, unsigned int Len);
unsigned char  CRC8_Talbe_I2CWord(unsigned short int Data);
#endif
