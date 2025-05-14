#include "../User/Main/HeaderFileList.h"
#include "../User/Device/DAC8760.h"

/* ENABLE_USE_DAC8760 define start--------------------------------------------------*/
#if(ENABLE_USE_DAC8760)
/* --------------------------------------------------------------------------------*/

/******************************************************************************/
void LatchPinInit(u32 channel)
{
  if(channel == FR_LOOP_OUTPUT)
  {
     GPIO_InitStruct.Pin = LOOP_LATCH_PIN;
     GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
     GPIO_InitStruct.Pull = GPIO_NOPULL;
     GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
     HAL_GPIO_Init(LOOP_LATCH_GPIO_Port, &GPIO_InitStruct);
  }
  
  //----------------------------------------------------------------------------
  #if(ENABLE_4_20MA_PRESS_OUTPUT)
  else if(channel == PRESS_LOOP_OUTPUT)
  {
     GPIO_InitStruct.Pin  = PRESS_LOOP_LATCH_PIN;
     GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
     GPIO_InitStruct.Pull = GPIO_NOPULL;
     GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
     HAL_GPIO_Init(PRESS_LOOP_LATCH_GPIO_Port, &GPIO_InitStruct);
  }
  #endif
}

/******************************************************************************/
void DisableChipInput(u32 channel)
{
  if(channel == FR_LOOP_OUTPUT)         HAL_GPIO_WritePin(LOOP_LATCH_GPIO_Port, LOOP_LATCH_PIN, GPIO_PIN_SET);  
  //----------------------------------------------------------------------------
  #if(ENABLE_4_20MA_PRESS_OUTPUT)
  else if(channel == PRESS_LOOP_OUTPUT) HAL_GPIO_WritePin(PRESS_LOOP_LATCH_GPIO_Port, PRESS_LOOP_LATCH_PIN, GPIO_PIN_SET);  
  #endif
}

/******************************************************************************/
void EnableChipInput(u32 channel)
{
  if(channel == FR_LOOP_OUTPUT)         HAL_GPIO_WritePin(LOOP_LATCH_GPIO_Port, LOOP_LATCH_PIN, GPIO_PIN_RESET);  
  //----------------------------------------------------------------------------
  #if(ENABLE_4_20MA_PRESS_OUTPUT)
  else if(channel == PRESS_LOOP_OUTPUT) HAL_GPIO_WritePin(PRESS_LOOP_LATCH_GPIO_Port, PRESS_LOOP_LATCH_PIN, GPIO_PIN_RESET);
  #endif  
}

/******************************************************************************/
void WriteDAC8760Chip(u8 reg,  u16 data, u32 channel)
{
  EnableChipInput(channel); 
  
  SPIBuf.Byte[0] = reg;
  SPIBuf.Byte[1] = data>>8;
  SPIBuf.Byte[2] = (u8)data;   
  SPIWriteMultiData(&SPIBuf.Byte[0], 3);   
  //SPIDelay();
  DisableChipInput(channel);
}

//******************************************************************************
u16 ReadDAC8760Chip(u16 data, u32 channel)
{
  EnableChipInput(channel); 
  SPIBuf.Byte[0] = READBACK_REG;
  SPIBuf.Byte[1] = data>>8;
  SPIBuf.Byte[2] = (u8)data;
  SPIWriteMultiData(&SPIBuf.Byte[0], 3);   
  DisableChipInput(channel); 
  //SPIDelay();  
  
  EnableChipInput(channel); 
  SPIBuf.Byte[0] = 0;
  SPIBuf.Byte[1] = 0;
  SPIBuf.Byte[2] = 0;
  SPIReadMultiData(&SPIBuf.Byte[0], &SPIBuf.Byte[0], 3);
  DisableChipInput(channel);
  
  SPIBuf.Byte[3] =  SPIBuf.Byte[1];
  return SPIBuf.Word[1];
}

//******************************************************************************
void CurrentLoopLopwerMode(void)
{
  
}

/******************************************************************************/
void DAC8760Config(u32 channel)
{
  if(SysLoopChip == DAC8760)
  {
    WriteDAC8760Chip(CONFIG_REG, CFG_DUALOUTEN | CFG_IOUT_4_20MA, channel);
    SPIDelay();  
    WriteDAC8760Chip(CON_REG, CON_OUTEN | CON_VOUT_0_5V, channel);
  }
  else WriteDAC8760Chip( CON_REG, (CON_OUTEN | CON_SREN | CON_IOUT_4_20MA) , channel);  // out enable, 4~20mA output  

  SPIDelay();  
}

/******************************************************************************/
void DAC8760Output(u16 outputValue, u32 channel)
{
  LatchPinInit(channel);
  // 4~20mA output 
  
  WriteDAC8760Chip(DATA_REG, outputValue, channel);
}

/******************************************************************************/
void DAC8760Init(u32 channel)
{
  LatchPinInit(channel);
  WriteDAC8760Chip(RESET_REG, 0x01, channel);
  
  DAC8760Config(channel);
  DAC8760Output(0, channel);
}

/* ENABLE_USE_DAC8760 define start--------------------------------------------------*/
#endif

