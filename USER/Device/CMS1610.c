#include "../User/Main/HeaderFileList.h"
#include "../User/Device/CMS1610.h"

/* ENABLE_USE_CMS1610 define start--------------------------------------------------*/
#if(ENABLE_USE_CMS1610)
/* -------------------------------------------------------------------------------*/

/******************************************************************************/
void WritePressureCommand(u8 cmd)
{
  I2C_Start();
  I2C_Write(PRESS_DEVADDR);
  I2C_Write(cmd);
  I2C_Stop();	
}

/******************************************************************************/
void ReadPressureData(void)
{
  float tempF;

  I2C_Start();                                                                  // 发起始条件
  if(I2C_Write(PRESS_DEVADDR | RD))                                             // 发传感器地址 + 读操作
  {
    workState.EnablePress = 0;
    GASPressure = 0;
    tempL.DWord = GASPressure;
    GasPressureH = tempL.Word[1];
    GasPressureL = tempL.Word[0];  
    return;
  }
  
  // 读取格式：状体值、压力高内码、压力中内码、压力低内码
  // 压力内码总共24bit，只取高16bit进行计算
  tempL.Byte[3] = I2C_Read();  
  I2C_Ack();	  
  tempL.Byte[1] = I2C_Read();  
  I2C_Ack();
  tempL.Byte[0] = I2C_Read();  
  I2C_Ack();
  I2C_Read();                                                                   // 读返回的数据
  I2C_NoAck();                                                                  // 收到数据，发非应答位，以停止接收数据
  I2C_Stop();                                                                   // 发停止条件
  
  if(tempL.Byte[3] & POWERED)
  {
    workState.EnablePress = 1;
    //启动下一次转换
    WritePressureCommand(PRESS_CMD_SAMP_16);
    
    PRESSIndex++;
    PRESSIndex &= dataMask;
    Pressure[PRESSIndex] = tempL.Word[0];
    voltageDetected[PRSS] = HalfWordMovingAverage(&Pressure[0], tempL.Word[0], FRINDEX_UPDATE_SCALE);
    
    // PSI=(PAMX-PMIN)*((Pcode-0.1*MAX)/(0.8*MAX))+PMIN
    // 减去零点: 0.1*MAX
    tmpSLA  = (u32)voltageDetected[PRSS];
    tmpSLA -= (u32)pressureOffset;                                              // Pcode-0.1*MAX
    tempF   = (float)tmpSLA;
    tempF  *= (float)(maxPressure - PRESS_MIN);                                 // (PAMX-PMIN)*((Pcode-0.1*MAX)
    tempF  /= (float)PRESS_KB;                                                  // (PAMX-PMIN)*((Pcode-0.1*MAX)/(0.8*MAX))
    tempF  += (float)PRESS_MIN;                                                 // PSI=(PAMX-PMIN)*((Pcode-0.1*MAX)/(0.8*MAX))+PMIN
        
//    // 计算压力
//    tmpSLA  = (s32)voltageDetected[PRSS];
//    tmpSLA -= (u32)PRESS_KA;  
//    // compute offset
//    tmpSLB  = (s32)PRESS_CODE_OFFSET;
//    tmpSLB -= (s32)pressureOffset;
//    tmpSLA += tmpSLB;
//    
//    tempF  = (float)tmpSLA;
//    tempF *= PRESS_KD;
//    tempF += (s32)PRESS_MIN;
  } 
  else
  {
    workState.EnablePress = 0;
    tempF = 0;
  }
    
#ifndef ENABLE_DISPLAY_COMBINE_PRESS_UNIT 
#pragma message("**[undefined]** ENABLE_DISPLAY_COMBINE_PRESS_UNIT")
#elif(ENABLE_DISPLAY_COMBINE_PRESS_UNIT)
  if(language == ENGLISH) pressUnit = ENABLE_ENDLISH_COMBINE_BAR_PRESS_UNIT;
  else                    pressUnit = ENABLE_CHINESE_COMBINE_BAR_PRESS_UNIT;
  
  switch(pressUnit)
  {
    case KPA: tempF *= ONE_STD_TO_KPA; break;
    case PSI: tempF *= ONE_STD_TO_PSI; break;
    case BAR: tempF *= ONE_STD_TO_BAR; break;
  }  
#endif

  GASPressure = (s32)tempF;
  tempL.DWord = GASPressure;
  GasPressureH = tempL.Word[1];
  GasPressureL = tempL.Word[0];   
}

/* CMS1610 define endif-----------------------------------------------------------*/
#endif