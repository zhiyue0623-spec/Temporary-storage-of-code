#ifndef  __usser_math_h__
#define  __usser_math_h__

#define LOW_FIRST   0
#define HIGH_FIRST  1

typedef struct 
{
   u32 NodeX;
   u32 NodeH;
   u32 NodeL;
   u16 ValueH;
   u16 ValueL;
} TypeSecondary;



u8 BCDToHEX(u8 BCDBuffer);
u16 HEXToBCD(u8 HEXBuffer);
void ConvertHEXToBCDArray(u32 convertHex, u8 *resultPointer, u16 covertLen, u16 order);
u16 SecondaryCompute(void);
u16 WordSubFunction(u16 minuend, u16 subtractor);
u8 atohex(u8 data);
u8 hextoa(u8 data);
int hex_to_int(char *str, int len);

#endif
