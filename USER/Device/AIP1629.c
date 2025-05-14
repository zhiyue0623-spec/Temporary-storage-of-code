#include "../User/Main/HeaderFileList.h"
#include "../User/Device/AIP1629.h"

/* ENABLE_LED_AIP1629 define start--------------------------------------------------*/
#if(ENABLE_LED_AIP1629)
/* --------------------------------------------------------------------------------*/

/*******************************************************************************
数字符号编码
********************************************************************************/                                                                                                                                                                                                                                                                                                                                                                                                                                                                        
// for flowRate display
const u8 LedSegmentCode[]={
  A_LED_SEG+B_LED_SEG+C_LED_SEG+D_LED_SEG+E_LED_SEG+F_LED_SEG,                  //"0"
  B_LED_SEG+C_LED_SEG,                                                  //"1"
  A_LED_SEG+B_LED_SEG            +D_LED_SEG+E_LED_SEG            +G_LED_SEG,  //"2"
  A_LED_SEG+B_LED_SEG+C_LED_SEG+D_LED_SEG                        +G_LED_SEG,  //"3"
  B_LED_SEG+C_LED_SEG                        +F_LED_SEG+G_LED_SEG,  //"4"
  A_LED_SEG            +C_LED_SEG+D_LED_SEG            +F_LED_SEG+G_LED_SEG,  //"5"
  A_LED_SEG            +C_LED_SEG+D_LED_SEG+E_LED_SEG+F_LED_SEG+G_LED_SEG,  //"6"
  A_LED_SEG+B_LED_SEG+C_LED_SEG,                                                  //"7"
  A_LED_SEG+B_LED_SEG+C_LED_SEG+D_LED_SEG+E_LED_SEG+F_LED_SEG+G_LED_SEG,  //"8"
  A_LED_SEG+B_LED_SEG+C_LED_SEG+D_LED_SEG            +F_LED_SEG+G_LED_SEG,  //"9"
  A_LED_SEG+B_LED_SEG+C_LED_SEG            +E_LED_SEG+F_LED_SEG+G_LED_SEG,  //"A" 10
  C_LED_SEG+D_LED_SEG+E_LED_SEG+F_LED_SEG+G_LED_SEG,  //"B" 11
  A_LED_SEG                        +D_LED_SEG+E_LED_SEG+F_LED_SEG            ,  //"C" 12
  B_LED_SEG+C_LED_SEG+D_LED_SEG+E_LED_SEG            +G_LED_SEG,  //"D" 13
  A_LED_SEG                        +D_LED_SEG+E_LED_SEG+F_LED_SEG+G_LED_SEG,  //"E" 14
  A_LED_SEG                                    +E_LED_SEG+F_LED_SEG+G_LED_SEG,  //"F" 15
  A_LED_SEG            +C_LED_SEG+D_LED_SEG+E_LED_SEG+F_LED_SEG            ,  //"G" 16
  B_LED_SEG+C_LED_SEG            +E_LED_SEG+F_LED_SEG+G_LED_SEG,  //"H" 17
  E_LED_SEG+F_LED_SEG,              //"I" 18
  B_LED_SEG+C_LED_SEG+D_LED_SEG,                                      //"J" 19
  A_LED_SEG            +C_LED_SEG            +E_LED_SEG+F_LED_SEG+G_LED_SEG,  //"K" 20
  D_LED_SEG+E_LED_SEG+F_LED_SEG,              //"L" 21
  A_LED_SEG+B_LED_SEG                                    +F_LED_SEG        ,      //"M" 22
  C_LED_SEG            +E_LED_SEG            +G_LED_SEG,  //"N" 23
  C_LED_SEG+D_LED_SEG+E_LED_SEG            +G_LED_SEG,  //"O" 24
  A_LED_SEG+B_LED_SEG                        +E_LED_SEG+F_LED_SEG+G_LED_SEG,  //"P" 25
  A_LED_SEG+B_LED_SEG+C_LED_SEG                        +F_LED_SEG+G_LED_SEG,  //"Q" 26
  E_LED_SEG            +G_LED_SEG,  //"R" 27
  A_LED_SEG            +C_LED_SEG+D_LED_SEG            +F_LED_SEG+G_LED_SEG,  //"S" 28
  A_LED_SEG+B_LED_SEG+C_LED_SEG,                                                  //"T" 29
  B_LED_SEG+C_LED_SEG+D_LED_SEG+E_LED_SEG+F_LED_SEG,              //"U" 30
  B_LED_SEG            +D_LED_SEG            +F_LED_SEG,              //"V" 31
  B_LED_SEG                                    +F_LED_SEG+G_LED_SEG,  //"W" 32
  C_LED_SEG                        +F_LED_SEG+G_LED_SEG,  //"X" 33
  B_LED_SEG+C_LED_SEG+D_LED_SEG            +F_LED_SEG+G_LED_SEG,  //"Y" 34
  A_LED_SEG+B_LED_SEG            +D_LED_SEG+E_LED_SEG            +G_LED_SEG,  //"Z" 35
  G_LED_SEG,  //"-" 36
  0,                                                                                    //" " 37
};

/******************************************************************************/
void SoftSPIGPIOInit(void)					//几us的延时
{
  GPIO_InitStruct.Pin = SOFT_SCLK_Pin | SOFT_MOSI_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(SOFT_SPI_GPIO_Port, &GPIO_InitStruct);
  
  SOFT_MISO_IN();
  SOFT_MOSI_OUT();
}

/******************************************************************************/
void delay(void)					//几us的延时
{
  __NOP();
  __NOP();
  __NOP();
  __NOP();
  __NOP();
}

/******************************************************************************/
void AIP1629WriteData(u8 writeData)							//写数据
{
  u32 I;
  
  CLR_AIP1629();
  SOFT_MOSI_OUT();
  
  for(I=0; I<8; I++)
  {
    CLR_SOFT_SCLK();
    delay();
    if(writeData & 0x01) SET_SOFT_MOSI();                                            //低位先传
    else                 CLR_SOFT_MOSI();
      
    SET_SOFT_SCLK();
    delay();
    writeData >>= 1;
  }
  delay();
}	

/******************************************************************************/
void AIP1629WriteCmd(u16 command)                                               //写指令
{
  SET_AIP1629();
  delay();
  
  CLR_AIP1629();
  delay();
  
  AIP1629WriteData(command);                                                    //STB 下降沿后的DATA输入的第一个字节为一条指令
}

/******************************************************************************/
u8 AIP1629ReadData(void)				                        //读数据
{
  u32 I;
  u8  readData = 0;
  
  //CLR_AIP1629();
  SOFT_MISO_IN();
  delay();
  
  for(I=0; I<8; I++)
  {
    CLR_SOFT_SCLK();
    delay();
    delay();
    readData |= HAL_GPIO_ReadPin(SOFT_SPI_GPIO_Port, SOFT_MISO_Pin);  
    SET_SOFT_SCLK();
    delay();
    
    //if(i<7) readData <<=1;
    readData <<=1;
  }
  
  return readData;	
}

/******************************************************************************/
u8 AIP1629ReadKey(void)				                        //读按键数据
{
  u8 readKey;
  
  AIP1629WriteCmd(READ_DATA);
  readKey = AIP1629ReadData();
  //AIP1629ReadData();
  //AIP1629ReadData();
  //AIP1629ReadData();
  SET_AIP1629();
  
  return readKey;
}

/******************************************************************************/
void LedModeInit(void)
{
  GPIO_InitStruct.Pin   = AIP1629_CS_Pin;
  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull  = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(AIP1629_CS_GPIO_Port, &GPIO_InitStruct);
  SET_AIP1629();
  
  SoftSPIGPIOInit();
  //AIP1629Display(0x00);
}

/******************************************************************************/
void LedWriteDisplay(void)
{
#ifndef ENABLE_RF_UART
#pragma message("[**undefined**] ENABLE_RF_UART")
#elif(ENABLE_RF_UART)
  if(comState.AutoSendingData)
  {
    if((display_data[RF_FLAG] & RF_FLAG_BIT) == 0) display_data[RF_FLAG] |= RF_FLAG_BIT;
    else                                           display_data[RF_FLAG] &= ~RF_FLAG_BIT;
  } 
  else if(comState.AutoSenTData){
    display_data[RF_FLAG] |= RF_FLAG_BIT;
  }
  else{
    display_data[RF_FLAG] &= ~RF_FLAG_BIT;
  }

#endif
  
  SoftSPIGPIOInit();

  AIP1629WriteCmd(ADDR_AUTO_INC);					        // 数据设置：普通模式，地址自加，写数据到显示寄存器
  AIP1629WriteCmd(ADDR_SET | 0x00);					        // 地址设置 ：00H
  AIP1629WriteData(display_data[FLOW_4]);	                                // DIGI1: BIT0-BIT7
  AIP1629WriteData(display_data[ACC_8]);                                        // DIGI1: BIT8-BIT15
  AIP1629WriteData(display_data[FLOW_3]);                                       // DIGI2: BIT0-BIT7
  AIP1629WriteData(display_data[ACC_7]);                                        // DIGI2: BIT8-BIT15
  AIP1629WriteData(display_data[FLOW_2]);                                       // DIGI3: BIT0-BIT7
  AIP1629WriteData(display_data[ACC_6]);                                        // DIGI3: BIT8-BIT15
  AIP1629WriteData(display_data[FLOW_1]);                                       // DIGI4: BIT0-BIT7
  AIP1629WriteData(display_data[ACC_5]);                                        // DIGI4: BIT8-BIT15
  AIP1629WriteData(display_data[ACC_4]);                                        // DIGI5: BIT0-BIT7
  AIP1629WriteData(display_data[11]);                                           // DIGI5: BIT8-BIT15
  AIP1629WriteData(display_data[ACC_3]);                                        // DIGI6: BIT0-BIT7
  AIP1629WriteData(display_data[12]);                                           // DIGI6: BIT8-BIT15
  AIP1629WriteData(display_data[ACC_2]);                                        // DIGI7: BIT0-BIT7
  AIP1629WriteData(display_data[13]);                                           // DIGI7: BIT8-BIT15
  AIP1629WriteData(display_data[ACC_1]);                                        // DIGI8: BIT0-BIT7
  AIP1629WriteData(display_data[14]);                                           // DIGI8: BIT8-BIT15

  AIP1629WriteCmd(DISPLAY_ON | DISPLAY_10_16);                                  // 开显示
  SET_AIP1629();
}

/******************************************************************************/
void DisplayAll(u8 disData)
{
  u32 I;
  
  LedModeInit();
  
  SoftSPIGPIOInit();
  AIP1629WriteCmd(ADDR_AUTO_INC);					        // 数据设置：普通模式，地址自加，写数据到显示寄存器
  AIP1629WriteCmd(ADDR_SET | 0x00);					        // 地址设置 ：00H  
  for(I=0; I<16; I++)
  {
     display_data[I] = disData;
     AIP1629WriteData(display_data[I]);
  }
  AIP1629WriteCmd(DISPLAY_ON | DISPLAY_10_16);                                  // 开显示
  SET_AIP1629();
  
  //LedWriteDisplay();  
}

/******************************************************************************/
void SetDisplayArray(u8 setData)
{
  u32 I;
  for(I=0; I<16; I++) display_data[I] = setData;
}

/******************************************************************************/
//void ClearDisplay(void)
//{
//  u32 i;
//  for(i=0; i<16; i++) display_data[i] = 0;
//  LedWriteDisplay();  
//}

/******************************************************************************/
void ClearACCDisplay(void)
{
  // display acc flowrate
  //ACC 最高位
  u32 I;
  for(I=ACC_1; I<=ACC_8; I++) display_data[I] &= (u8)BIT0;
}

/******************************************************************************/
void FlowrateDisplay(u16 FRUnit)
{
  u32 I, J, minIntBit=4;  
  u8 flowSCFHBit, flowSLPMBit, flowNCMHBit;
    
  if(FRUnit == SLPM) minIntBit = SLPM_BIT;  // 1 bit
  else               minIntBit = CMH_BIT;   // 2 bit
    
  ConvertHEXToBCDArray(displayUpdate, &Dis1[0], 7, HIGH_FIRST);
  //max： 4位整数，3位小数  1234.567
  //for 4bit LED, 最多显示2位小数
  for(I=0, J=FLOW_1; J<=FLOW_4; I++)
  {
    if(minIntBit != 0)
    {
      if(Dis1[I] == 0)
      {
        if(I < minIntBit) continue;
        if(I < 3)
        {
          display_data[J] = LedSegmentCode[WORD_NULL];
          J++;
          continue;
        }        
      }
    }
    
    display_data[J] = LedSegmentCode[Dis1[I]];  
    if(I == 3) display_data[J] |= DOT_LED_SEG; 
    minIntBit = 0;
    J++;
  }
  
  //----------------------------------------------------------------------------  
  if(language == ENGLISH)
  {
     flowSCFHBit = EN_FLOW_SCFH_BIT;
     flowSLPMBit = EN_FLOW_SLPM_BIT;
     flowNCMHBit = EN_FLOW_NCMH_BIT;
  }
  else 
  {
     flowSCFHBit = FLOW_SCFH_BIT;
     flowSLPMBit = FLOW_SLPM_BIT;
     flowNCMHBit = FLOW_NCMH_BIT;
  }
  
  display_data[FLOW_NCMH] = 0;
  display_data[FLOW_SLPM] = 0;
  if(FRUnit == NCMH)      display_data[FLOW_NCMH] |= (u8)flowNCMHBit;           //  NM3
  else if(FRUnit == SLPM) display_data[FLOW_SLPM] |= (u8)flowSLPMBit;           //  SL
  else if(FRUnit == SCFH) display_data[FLOW_SCFH] |= (u8)flowSCFHBit;  
}

/******************************************************************************/
void FullScreenFlashing(void)
{
  DisplayAll(CLEAR_DISPLAY);
  delay_ms(500);
  
  DisplayAll(SHOW_ALL);
  delay_ms(500);
  
  DisplayAll(CLEAR_DISPLAY);
  delay_ms(500);
  
  DisplayAll(SHOW_ALL);
  delay_ms(500);
}

/******************************************************************************/
void DisplayOperateError(void)
{
  DisplayAll(CLEAR_DISPLAY);
  
  display_data[ACC_1] = CodeFlowRate[WORD_E]; 
  display_data[ACC_2] = CodeFlowRate[WORD_R]; 
  display_data[ACC_3] = CodeFlowRate[WORD_R]; 
  display_data[ACC_4] = CodeFlowRate[WORD_O]; 
  display_data[ACC_5] = CodeFlowRate[WORD_R]; 
  
  LedWriteDisplay();
}

/******************************************************************************/
void ErrorDisplay(u16 error) //error= ---xxxxx :e5 e4 e3 e2 e1
{
  //  display_data[ERR_1] &= ~(u8)ERR_1_BIT;
  //  display_data[ERR_2] &= ~(u8)ERR_2_BIT;
  //  display_data[ERR_3] &= ~(u8)ERR_3_BIT;
  //  display_data[ERR_4] &= ~(u8)ERR_4_BIT;
  //  display_data[ERR_5] &= ~(u8)ERR_5_BIT;
  //  
  //  //E1
  //  if ((error & SENSOR_ERROR) == SENSOR_ERROR )       display_data[ERR_1] |= (u8)ERR_1_BIT;
  //  //E2
  //  if ((error & POLLUTION_ALARM) == POLLUTION_ALARM ) display_data[ERR_2] |= (u8)ERR_2_BIT;
  //  //E4
  //  if ((error & FR_ALARM) == FR_ALARM )               display_data[ERR_4] |= (u8)ERR_4_BIT;
  //  //E5
  //  if ((error & BATTERY_ALARM) == BATTERY_ALARM )     display_data[ERR_5] |= (u8)ERR_5_BIT;
}

/******************************************************************************/
void ClearErrorDisplay(u16 error)
{
  display_data[ACC_1] = CodeACC[WORD_NULL];
  display_data[ACC_2] = CodeACC[WORD_NULL];
  display_data[ACC_3] = CodeACC[WORD_NULL];
  display_data[ACC_4] = CodeACC[WORD_NULL];
  display_data[ACC_5] = CodeACC[WORD_NULL];
  display_data[ACC_6] = CodeACC[WORD_NULL]; 
  display_data[ACC_7] = CodeACC[WORD_NULL];             
  display_data[ACC_8] = CodeACC[WORD_NULL];  
  
  if ((error & SENSOR_ERROR) == SENSOR_ERROR )
  {
    display_data[ACC_1] = CodeACC[WORD_E];
    display_data[ACC_2] = CodeACC[WORD_1];     
  }
  else if ((error & POLLUTION_ALARM) == POLLUTION_ALARM )
  {
    display_data[ACC_1] = CodeACC[WORD_E];
    display_data[ACC_2] = CodeACC[WORD_2];     
  }
  else if ((error & HARD_ALARM) == HARD_ALARM )  
  {
    display_data[ACC_1] = CodeACC[WORD_E];
    display_data[ACC_2] = CodeACC[WORD_3];     
  }
  else if ((error & FR_ALARM) == FR_ALARM )  
  {
    display_data[ACC_1] = CodeACC[WORD_E];
    display_data[ACC_2] = CodeACC[WORD_4];     
  }
  else if ((error & BATTERY_ALARM) == BATTERY_ALARM )  
  {
    display_data[ACC_1] = CodeACC[WORD_E];
    display_data[ACC_2] = CodeACC[WORD_5];     
  }
}

/******************************************************************************/
void TotalFlowRateDisplay(u16 FRUnit)
{  
  u32 I, J, K=0;   
  u8 accSCFBit, accNCMBit;
  
  //------------------------------------------------------------------------------
#ifndef ACC_INT_8BIT 
#pragma message("**[undefined]** ACC_INT_8BIT")
#elif(ACC_INT_8BIT)
  J = ACC_INT1;
#endif
  
#ifndef ACC_INT_7BIT 
#pragma message("**[undefined]** ACC_INT_7BIT")
#elif(ACC_INT_7BIT)
  J = ACC_INT2;
#endif
  
#ifndef ACC_INT_6BIT 
#pragma message("**[undefined]** ACC_INT_6BIT")
#elif(ACC_INT_6BIT)
  J = ACC_INT3;
#endif
  //------------------------------------------------------------------------------
  
  for(I=ACC_1, K=J; I <= ACC_8; I++, J++)                            
  {
    if((Dis2[J] == 0) && (K < ACC_INT8)) 
    {
      display_data[I] = CodeACC[WORD_NULL]; 
      K++;
    }    
    else
    {
      K = ACC_INT8;
      display_data[I] = CodeACC[Dis2[J]]; 
    }
  }

  //----------------------------------------------------------------------------
#if(ACC_INT_7BIT)
  display_data[ACC_7] |= DOT_LED_SEG;  
#elif(ACC_INT_6BIT)
  display_data[ACC_6] |= DOT_LED_SEG; 
#endif
  
  //----------------------------------------------------------------------------
  display_data[ACC_FLAG]   |= ACC_FLAG_BIT;
  display_data[PRESS_FLAG] &= ~PRESS_FLAG_BIT;
  //----------------------------------------------------------------------------
  
  if(language == ENGLISH)
  {
    accSCFBit = EN_ACC_SCF_BIT;
    accNCMBit = EN_ACC_NCM_BIT;
  }
  else 
  {
    accSCFBit = ACC_SCF_BIT;
    accNCMBit = ACC_NCM_BIT;
  }
  if(FRUnit == (u8)NM3)      display_data[ACC_NCM] |= (u8)accNCMBit;            // NM3
  else if(FRUnit == (u8)SCF) display_data[ACC_SCF] |= (u8)accSCFBit;            // SCF
}

/******************************************************************************/
void PressDisplay(s32 trmpPress)
{
   u32 I, symbol = 0, SymbolBit = ACC_1;
  
  if(trmpPress < 0)
  {
    trmpPress = ~trmpPress;
    trmpPress++;
    symbol = 1;
  }
  
  display_data[ACC_1] = LedSegmentCode[WORD_P]; 
  ConvertHEXToBCDArray(trmpPress, &display_data[PRESS_1], 7, HIGH_FIRST);
  for(I = PRESS_1; I < PRESS_4; I++)
  {  
    if(display_data[I] != 0) break;
    display_data[I] = LedSegmentCode[WORD_NULL];                                // NO DISPLAY
    SymbolBit = I; 
  }   
  
  if(symbol) display_data[SymbolBit] = LedSegmentCode[WORD_LINE];  
  for( ; I <= PRESS_7; I++) display_data[I] = LedSegmentCode[display_data[I]]; 

  //----------------------------------------------------------------------------
  display_data[ACC_FLAG]   &= ~ACC_FLAG_BIT;
  display_data[PRESS_FLAG] |=  PRESS_FLAG_BIT;
  //----------------------------------------------------------------------------
  
  display_data[PRESS_4]    |= DOT_LED_SEG;
  display_data[PRESS_UNIT] |= PRESS_UNIT_BIT;
}

/******************************************************************************/
void MeterInfoDisplay(void)
{
  display_data[ACC_1] = CodeACC[WORD_A];
  display_data[ACC_2] = CodeACC[WORD_D];
  display_data[ACC_3] = CodeACC[WORD_D];
  display_data[ACC_4] = CodeACC[WORD_R];
  
  ConvertHEXToBCDArray(localAddress, &Dis1[0], 3, LOW_FIRST);
  
  display_data[ACC_6] = CodeACC[Dis1[2]]; 
  display_data[ACC_7] = CodeACC[Dis1[1]];             
  display_data[ACC_8] = CodeACC[Dis1[0]];  
  
  //display version
  //display_data[FLOW_7]  = CodeFlowRate[WORD_V]; 
  //display_data[FLOW_7] |= FLOW_POINT_BIT;
  display_data[FLOW_1] = CodeFlowRate[softVersion>>12]; 
  display_data[FLOW_2] = CodeFlowRate[(softVersion>>8) & 0x000f]; 
  display_data[FLOW_3] = CodeFlowRate[(softVersion>>4) & 0x000f]; 
  display_data[FLOW_4] = CodeFlowRate[softVersion & 0x000f]; 
  LedWriteDisplay();
}

/******************************************************************************/
void ReadKeyInput(void)
{
  keyInput = AIP1629ReadKey();
  if(keyInput == 0) return;
  if(keyInput > ALL_KEY_VALUE) return;
  if(!isKeyPressed)  keyStartTime = hlptim1.Instance->CNT;
  isKeyPressed = 1;
}

/* ENABLE_LED_AIP1629 define endif --------------------------------------------------*/
#endif
