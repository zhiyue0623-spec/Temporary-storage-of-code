#include "../User/Main/HeaderFileList.h"
#include "../User/Device/CH453.h"

/* ENABLE_USE_CH453 define start--------------------------------------------------*/
#if(ENABLE_USE_CH453)
/* -------------------------------------------------------------------------------*/

/*******************************************************************************
数字符号编码
********************************************************************************/                                                                                                                                                                                                                                                                                                                                                                                                                                                                        
u8 CH453_buf[16];
u8 dispUnitType;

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

u16 LedDigCtrlCode[] = 
{
  CH453_DIG0,  CH453_DIG1,  CH453_DIG2,  CH453_DIG3, 
  CH453_DIG4,  CH453_DIG5,  CH453_DIG6,  CH453_DIG7,
  CH453_DIG8,  CH453_DIG9,  CH453_DIG10, CH453_DIG11,
  CH453_DIG12, CH453_DIG13, CH453_DIG14, CH453_DIG15
};

/******************************************************************************/
//u8 CH453ReadKey(void)
//{
//  u8 ucKeyCode;
//  
//  I2C2_Start();                             // 启动总线
//  I2C2_Write((u8)(CH453_GET_KEY>>7) & CH453_I2C2_MASK | 0x01 | CH453_I2C2_ADDR0);
//  ucKeyCode = I2C2_Read();                  // 读取数据
//  I2C2_Stop();                              // 结束总线
//  
//  return ucKeyCode;  
//}

/******************************************************************************/
void CH453WriteCmd(u16 cmd)
{
  I2C2_Start();                                                                  // 启动总线
  I2C2_Write(((u8)(cmd>>7) & CH453_MASK) | CH453_ADDR0);                 // 发送地址（CH452的ADDR=1时(默认)）
  I2C2_Write((u8)cmd);                                                           // 发送数据
  I2C2_Stop();                                                                   // 结束总线
}

/******************************************************************************/
// 向CH453输出数据或者操作命令,自动建立数据映象
// 加载数据的命令,需要备份数据到映象缓冲区
void CH453BufWrite(u16 cmd)  
{
  if(cmd & 0x1000) CH453_buf[ (u8)( cmd >> 8 ) & 0x0F ] = (u8)( cmd & 0xFF );	// 备份数据到相应的映象单元
  CH453WriteCmd( cmd );	// 发出
}

/******************************************************************************/
void LedModeInit(void)
{
  I2C2_Init();
  
  CH453WriteCmd(CH453_SYSON1);
  CH453BufWrite(CH453_DIG0);	// 显示BCD码0
  CH453BufWrite(CH453_DIG1);
  CH453BufWrite(CH453_DIG2);
  CH453BufWrite(CH453_DIG3);
  CH453BufWrite(CH453_DIG4);
  CH453BufWrite(CH453_DIG5);
  CH453BufWrite(CH453_DIG6);
  CH453BufWrite(CH453_DIG7);
  CH453BufWrite(CH453_DIG8);
  CH453BufWrite(CH453_DIG9);
  CH453BufWrite(CH453_DIG10);
  CH453BufWrite(CH453_DIG11);
  CH453BufWrite(CH453_DIG12);
  CH453BufWrite(CH453_DIG13);
  CH453BufWrite(CH453_DIG14);
  CH453BufWrite(CH453_DIG15);  
}

/******************************************************************************/
void LedWriteDisplay(void)
{
  I2C2_Init();
    
  CH453WriteCmd(CH453_SYSON1);
  CH453BufWrite(CH453_DIG0  | display_data[FLOW_4]);	  // 显示BCD码0
  CH453BufWrite(CH453_DIG1  | display_data[FLOW_3]);
  CH453BufWrite(CH453_DIG2  | display_data[FLOW_2]);
  CH453BufWrite(CH453_DIG3  | display_data[FLOW_1]);
  
  CH453BufWrite(CH453_DIG4  | display_data[ACC_8]);
  CH453BufWrite(CH453_DIG5  | display_data[ACC_7]);
  CH453BufWrite(CH453_DIG6  | display_data[ACC_6]);
  CH453BufWrite(CH453_DIG7  | display_data[ACC_5]);
  CH453BufWrite(CH453_DIG8  | display_data[ACC_4]);
  CH453BufWrite(CH453_DIG9  | display_data[ACC_3]);
  CH453BufWrite(CH453_DIG10 | display_data[ACC_2]);
  CH453BufWrite(CH453_DIG11 | display_data[ACC_1]);
  CH453BufWrite(CH453_DIG12 | display_data[12]);    // FLOW_NCMH
  CH453BufWrite(CH453_DIG13 | display_data[13]);    // FLOW_SLPM
  CH453BufWrite(CH453_DIG14 | 0);
  CH453BufWrite(CH453_DIG15 | 0);  
}

/******************************************************************************/
void DisplayAll(u8 setData)
{
  u32 i;
  
  LedModeInit();
  
  for( i=0; i<16 ;i++) display_data[i] = setData;
  LedWriteDisplay();  
}

/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
void SetDisplayArray(u8 setData)
{
  u32 I;
  for( I=0; I<16 ; I++) display_data[I] = setData;
}

/******************************************************************************/
void ClearDisplay(void)
{
  u32 i;
  for( i=0; i<16 ;i++) display_data[i] = 0;
  LedWriteDisplay();  
}

/******************************************************************************/
void ClearACCDisplay(void)
{
  // display acc flowrate
  //ACC 最高位
  u32 I;
  for(I=ACC_1; I<=ACC_8; I++) display_data[I] &= (u8)BIT0;
  
  //  display_data[ACC_POINT] &= ~ (u8)ACC_POINT_BIT;   
  //  display_data[ACC_SL]  &= ~(u8)ACC_SL_BIT;
  //  display_data[ACC_SCF] &= ~(u8)ACC_SCF_BIT;
  //  display_data[ACC_M3]  &= ~(u8)ACC_M3_BIT;
}

/******************************************************************************/
void FlowrateDisplay(u16 FRUnit)
{
  u32 I, J, minIntBit=4;  

  if(FRUnit == SLPM) minIntBit = SLPM_BIT;  // 1 bit
  else               minIntBit = CMH_BIT;   // 2 bit

//  u16 I, J, K=0, dotBit, minIntBit=4;  
//  if(Dis1[0] == 0)
//  {
//    for(I=FLOW_1, K=FLOW_1, J=1; I<=FLOW_4; I++, J++)
//    {
//      if((Dis1[J] == 0) && (K < dotBit))
//      {
//        display_data[I] = LedSegmentCode[WORD_NULL]; 
//        K++;
//      }
//      else
//      {
//        display_data[I] = LedSegmentCode[Dis1[J]]; 
//        K = FLOW_4;
//      }
//    }
//    display_data[dotBit] |= DOT_LED_SEG;    
//  }
//  else
//  {
//    for(I=FLOW_1, J=0; I<=FLOW_4; I++, J++) display_data[I] = LedSegmentCode[Dis1[J]]; 
//  }
  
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
  
  display_data[FLOW_NCMH] = 0;
  display_data[FLOW_SLPM] = 0;
       if(FRUnit == NCMH) display_data[FLOW_NCMH] |= (u8)FLOW_NCMH_BIT;    //  NM3
  else if(FRUnit == SLPM) display_data[FLOW_SLPM] |= (u8)FLOW_SLPM_BIT;    //  SL
  else                    display_data[FLOW_SLPM] |= (u8)FLOW_SLPM_BIT;  
}

/******************************************************************************/
void FullScreenFlashing(void)
{
  ClearDisplay();
  delay_ms(500);
  
  DisplayAll(SHOW_ALL);
  delay_ms(500);
  
  ClearDisplay();
  delay_ms(500);
  
  DisplayAll(SHOW_ALL);
  delay_ms(500);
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
//  if ((error & SENSOR_ERROR) == SENSOR_ERROR ) 
//  {
//    display_data[ACC_1] = CodeACC[WORD_E];
//    display_data[ACC_2] = CodeACC[WORD_R];
//    display_data[ACC_3] = CodeACC[WORD_R];
//    display_data[ACC_4] = CodeACC[WORD_LINE];
//    display_data[ACC_5] = CodeACC[WORD_S];
//    display_data[ACC_6] = CodeACC[WORD_NULL]; 
//    display_data[ACC_7] = CodeACC[WORD_NULL];             
//    display_data[ACC_8] = CodeACC[WORD_NULL];  
//  }
//
//  if(((error & FR_ALARM) == FR_ALARM ) || ((error & POLLUTION_ALARM) == POLLUTION_ALARM))
//  {
//     display_data[FLOW_1] = CodeFlowRate[WORD_NULL]; 
//     display_data[FLOW_2] = CodeFlowRate[WORD_NULL]; 
//     display_data[FLOW_3] = CodeFlowRate[WORD_NULL]; 
//     display_data[FLOW_4] = CodeFlowRate[WORD_NULL]; 
//  }
   //E1 传感器故障
   //E2 ADC故障
   //E3 时钟故障
   //E4 EEPOM故障
   //E5 晶振故障
  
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

//------------------------------------------------------------------------------
#if(ACC_INT_7BIT)
   display_data[ACC_7] |= DOT_LED_SEG;  
#elif(ACC_INT_6BIT)
   display_data[ACC_6] |= DOT_LED_SEG; 
#endif
//------------------------------------------------------------------------------
      
//  u16 I, J, K=0;   
//  
//  if(FRUnit == (u16)SL)  
//  {
//    for(I = ACC_1, K=ACC_1, J=0; I < ACC_8; I++, J++)
//    {
//      display_data[I] &= (u8)BIT0;
//      if((Dis2[J] == 0) && (K < ACC_5))
//      {
//        display_data[I] |= CodeACC[WORD_NULL]; 
//        K++;
//      }    
//      else
//      {
//        display_data[I] |= CodeACC[Dis2[J]]; 
//        K = ACC_8;
//      }
//      display_data[ACC_6] |= DOT_LED_SEG; 
//      //display_data[FLOW_NCMH] |=  FLOW_NCMH_BIT; 
//      //display_data[FLOW_NCMH] &= ~FLOW_SLPM_BIT; 
//    }
//  }
//  else
//  {
////------------------------------------------------------------------------------
//#if(FR_STD_UNIT == SLPM)
////------------------------------------------------------------------------------
//    for(I=ACC_1, K=ACC_1, J=0; I <= ACC_8; I++, J++)                            // ACC_6
//    {
//      if((Dis2[J] == 0) && (K < ACC_6)) 
//      {
//        display_data[I] = CodeACC[WORD_NULL]; 
//        K++;
//      }    
//      else
//      {
//        K = ACC_8;
//        display_data[I] = CodeACC[Dis2[J]]; 
//      }
//    }
//    
//    display_data[ACC_6] |= DOT_LED_SEG; 
//    //display_data[FLOW_NCMH] =  FLOW_NCMH_BIT; 
//    //display_data[FLOW_NCMH] &= ~FLOW_SLPM_BIT; 
////------------------------------------------------------------------------------
//#else
////------------------------------------------------------------------------------
//    for(I=ACC_1, K=ACC_1, J=0; I <= ACC_8; I++, J++)                            // ACC_6
//    {
//      if((Dis2[J] == 0) && (K < ACC_7)) 
//      {
//        display_data[I] = CodeACC[WORD_NULL]; 
//        K++;
//      }    
//      else
//      {
//        K = ACC_8;
//        display_data[I] = CodeACC[Dis2[J]]; 
//      }
//    }
//    
//    display_data[ACC_7] |= DOT_LED_SEG; 
////------------------------------------------------------------------------------
//#endif
////------------------------------------------------------------------------------
//}
}

/******************************************************************************/
void PressDisplay(s32 trmpPress)
{
//  u32 I, K;
//  
//  ConvertHEXToBCDArray(trmpPress, &display_data[PRESS_1], 7, HIGH_FIRST);
//  for(I = PRESS_1, K = PRESS_1; I <= PRESS_7; I++)
//  {  
//    if((display_data[I] == 0) && (K < PRESS_4))
//    {
//      display_data[I] = CodeTemperature[WORD_NULL];   // NO DISPLAY
//      K++;
//    }
//    else  
//    {
//      display_data[I] = CodeTemperature[display_data[I]]; 
//      K = PRESS_6;
//    }
//    
//  }   
//  
//  display_data[ACC_1] = CodeTemperature[WORD_P]; 
//  display_data[PRESS_4] |= DOT_LED_SEG;
  
  u32 I, symbol = 0, SymbolBit = ACC_1;
  
  if(trmpPress < 0)
  {
    trmpPress = ~trmpPress;
    trmpPress++;
    symbol = 1;
  }
  
  display_data[ACC_1] = CodeACC[WORD_P]; 
  ConvertHEXToBCDArray(trmpPress, &display_data[PRESS_1], 7, HIGH_FIRST);
  for(I = PRESS_1; I < PRESS_4; I++)
  {  
    if(display_data[I] != 0) break;
    display_data[I] = CodeACC[WORD_NULL];                                // NO DISPLAY
    SymbolBit = I; 
  }   
  
  if(symbol) display_data[SymbolBit] = CodeACC[WORD_LINE];  
  for( ; I <= PRESS_7; I++) display_data[I] = CodeACC[display_data[I]]; 
 
  display_data[PRESS_4] |= DOT_LED_SEG;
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
  display_data[FLOW_2] = CodeFlowRate[(softVersion>>8)&0x000f]; 
  display_data[FLOW_3] = CodeFlowRate[(softVersion>>4)&0x000f]; 
  display_data[FLOW_4] = CodeFlowRate[softVersion&0x000f]; 
  LedWriteDisplay();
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

 /* ----------------------------------------------------------------------------- */
#endif /* __CH453__ */
