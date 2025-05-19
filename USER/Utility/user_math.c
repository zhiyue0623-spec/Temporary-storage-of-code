#include "../User/Main/HeaderFileList.h"
#include "../User/Utility/user_math.h"
#include <math.h>

/* Function ------------------------------------------------------------------*/
/**
  * @brief  BCDToHEX()
  * @param  BCDBuffer
  * @retval none
  */
u8 BCDToHEX(u8 BCDBuffer)
{
   return (((BCDBuffer & 0xf0)>>4)*10 + (BCDBuffer & 0x0f));
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  HEXToBCD()
  * @param  BCDBuffer
  * @retval none
  */
u16 HEXToBCD(u8 HEXBuffer)
{
  u16 tempBCD;
  
  tempBCD    = HEXBuffer/100;
  HEXBuffer -= tempBCD * 100;
  tempBCD <<= 4;
  tempBCD   |= HEXBuffer / 10;
  HEXBuffer -= (tempBCD & 0x000f) * 10;    
  tempBCD <<= 4;
  tempBCD   |= HEXBuffer;
  
  return  tempBCD;
  //return ((((u16)HEXBuffer / 100) << 8) | ((HEXBuffer / 10) << 4) | (HEXBuffer % 10));
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ConvertHEXToBCDArray()
  * @param  convertHex : 待转化值
            resultPointer : 结果保存数组地址
            covertLen : 转换位数
            order : 转换结果是低位在前还是高位在前
  * @retval none
  */
void ConvertHEXToBCDArray(u32 convertHex, u8 *resultPointer, u16 covertLen, u16 order)
{
   u16 I;
   s16 adrBuf;
   u32 covertBuf;
      
   if(order == LOW_FIRST) adrBuf = 1;
   else
   {
      resultPointer += covertLen-1;
      adrBuf = -1;
   }
        
   for(I=0; I<covertLen; I++)
   {
      covertBuf      = convertHex / (u32)10;
      *resultPointer = (u8)(convertHex-covertBuf*10);
      convertHex     = covertBuf;
      
      resultPointer += adrBuf; 
      //if(order == LOW_FIRST) resultPointer++; 
      //else                   resultPointer--;
   }
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  SecondaryCompute()
  * @param  Secondary : 待转化值
  * @retval none
  */
u16 SecondaryCompute(void)
{
  s32 fTemp;
	s32 tmpSLA, tmpSLB;
  
  tmpSLA  = Secondary.ValueH;
  tmpSLA -= Secondary.ValueL;
  fTemp   = tmpSLA;
      
  tmpSLB  = Secondary.NodeX;
  tmpSLB -= Secondary.NodeL;

  //tmpSLA *= tmpSLB;   
  fTemp  *= tmpSLB;
  
  tmpSLB  = Secondary.NodeH;
  tmpSLB -= Secondary.NodeL;
  //tmpSLA /= tmpSLB;
  if(tmpSLB != 0) fTemp  /= tmpSLB;
  else            return 0;
  
  tmpSLA  = fTemp;
  tmpSLA += Secondary.ValueL;
	
	return tmpSLA;
	
//  if(tmpSLA < 0) return 0;
//  else           return (u16)tmpSLA;   
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  WordSubFunction()   两个值相减，返回以32768为中心
  * @param  
  * @retval none
  */
u16 WordSubFunction(u16 minuend, u16 subtractor)
{
  u16 subResult;
  
  subResult  = minuend - subtractor;
  if(minuend >= subtractor) 
  {
    if(subResult < 32768) subResult += 32768;
    else                  subResult  = 65535;
  }
  else
  {
    if(subResult < 32768) subResult = 0;
    else                  subResult -= 32768;
  }
  
  return subResult;
}

u8 atohex(u8 data)
{

  if (data <= '9')
    return (data-'0');
  else
    return (data-('A'-10));
}
u8 hextoa(u8 data)
{

  if (data <= 9)
    return (data+'0');
  else
    return (data+('A'-10));
}

int hex_to_int(char *str, int len) {
    int num = 0;
    char c;

    for (int i = 0; i < len; i++) {
        c = str[i];
        if (c >= '0' && c <= '9') {
            num = num * 16 + (c - '0');
        } else if (c >= 'A' && c <= 'F') {
            num = num * 16 + (c - 'A' + 10);
        } else {
            break; 
        }
    }

    return num;
}


