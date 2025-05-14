#include "../User/Main/HeaderFileList.h"
#include "../User/Device/AD5420.h"

/* ENABLE_USE_AD5420 define start--------------------------------------------------*/
#if(ENABLE_USE_AD5420)
/* --------------------------------------------------------------------------------*/

/* Function ------------------------------------------------------------------*/
/** StartRxd()
  * @brief  设置外设为接收状态
  * @param  none
  * @retval none
  */
void WriteAD5420Chip( u8 reg,  u16 data )
{   
   EnableChipInput(); 
   
   SPIBuf.Byte[0] = reg;
   SPIBuf.Byte[1] = data>>8;
   SPIBuf.Byte[2] = (u8)data;   
   SPIWriteMultiData(&SPIBuf.Byte[0], 3);   
   //SPIDelay();
   DisableChipInput();
}

/* Function ------------------------------------------------------------------*/
/** StartRxd()
  * @brief  设置外设为接收状态
  * @param  none
  * @retval none
  */
void AD5420Init(void)
{  
   LatchPinInit();
   WriteAD5420Chip(RESET_REG, 0x01);
      
   WriteAD5420Chip( CON_REG, (CON_OUTEN | CON_SREN | CON_4_20) );                   // out enable, 4~20mA output  
   //WriteCurrentLoopChip( CON_REG, (CON_OUTEN | CON_SREN | CON_0_24) );            // out enable, 0~24mA output  
   WriteAD5420Chip(DATA_REG, 0); 
}

/* Function ------------------------------------------------------------------*/
/** StartRxd()
  * @brief  设置外设为接收状态
  * @param  none
  * @retval none
  */
void AD5420Output(u16 outputValue)
{
   WriteAD5420Chip( CON_REG, CON_OUTEN | CON_4_20);  
   WriteAD5420Chip( DATA_REG, outputValue); 
}

/* AD5420 define endif-----------------------------------------------------------*/
#endif