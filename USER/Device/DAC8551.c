#include "../User/Main/HeaderFileList.h"
#include "../User/Device/DAC8551.h"

/* ENABLE_USE_DAC8551 define start--------------------------------------------------*/
#if(ENABLE_USE_DAC8551)
/* --------------------------------------------------------------------------------*/

/******************************************************************************/
void DACPinInit(void)
{
   GPIO_InitStruct.Pin = DAC_LATCH_pin;
   GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
   GPIO_InitStruct.Pull = GPIO_NOPULL;
   GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
   HAL_GPIO_Init(DAC_LATCH_GPIO_Port, &GPIO_InitStruct);
   
   GPIO_InitStruct.Pin = DAC_SCLK_Pin | DAC_MOSI_Pin;
   GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
   GPIO_InitStruct.Pull = GPIO_PULLUP;
   GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
   HAL_GPIO_Init(DAC_SPI_GPIO_Port, &GPIO_InitStruct);
}

//==============================================================================
void WriteDAC8551(u8 outMode, u16 ucData)
{
   u8 I;

   DAC_LATCH_OUT();
   DAC_MOSI_OUT();
   DAC_SCLK_OUT();
  
   if(ucData < 32768) ucData += 32768;
   else               ucData -= 32768;
     
   CLR_DAC8551();  
     
   for(I = 0; I < 8; I++)
   {
      if(outMode < 0x80) CLR_DAC_MOSI();
      else               SET_DAC_MOSI();

      CLR_DAC_SCLK();
      __NOP();
      __NOP();
      __NOP();
      outMode <<= 1;
      SET_DAC_SCLK();
   }
   
   for(I = 0; I < 16; I++)
   {
      if(ucData < 0x8000) CLR_DAC_MOSI();
      else                SET_DAC_MOSI();

      CLR_DAC_SCLK();
      __NOP();
      __NOP();
      __NOP();
      ucData <<= 1;
      SET_DAC_SCLK();
   }

   SET_DAC8551();  
}

//==============================================================================
void DAC8551LowPower(void)
{
   DAC_LATCH_OUT();
   DAC_MOSI_OUT();
   DAC_SCLK_OUT(); 
   
   CLR_DAC8551();  
   CLR_DAC_MOSI();
   CLR_DAC_SCLK();
}

/* ENABLE_USE_DAC8551 define endif--------------------------------------------------*/
#endif
