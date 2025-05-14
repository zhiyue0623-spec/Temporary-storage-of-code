#include "../User/Main/HeaderFileList.h"

//##############################################################################
#if(ENABLE_USE_GDT0136)
//##############################################################################

u8 display_data[22];

//for totol flowRate display
const u8 CodeACC[]={
A_SEG1_13+B_SEG1_13+C_SEG1_13+D_SEG1_13+E_SEG1_13+F_SEG1_13,              //"0"
            B_SEG1_13+C_SEG1_13,                                                  //"1"
A_SEG1_13+B_SEG1_13            +D_SEG1_13+E_SEG1_13            +G_SEG1_13,  //"2"
A_SEG1_13+B_SEG1_13+C_SEG1_13+D_SEG1_13                        +G_SEG1_13,  //"3"
            B_SEG1_13+C_SEG1_13                        +F_SEG1_13+G_SEG1_13,  //"4"
A_SEG1_13            +C_SEG1_13+D_SEG1_13            +F_SEG1_13+G_SEG1_13,  //"5"
A_SEG1_13            +C_SEG1_13+D_SEG1_13+E_SEG1_13+F_SEG1_13+G_SEG1_13,  //"6"
A_SEG1_13+B_SEG1_13+C_SEG1_13,                                                  //"7"
A_SEG1_13+B_SEG1_13+C_SEG1_13+D_SEG1_13+E_SEG1_13+F_SEG1_13+G_SEG1_13,  //"8"
A_SEG1_13+B_SEG1_13+C_SEG1_13+D_SEG1_13            +F_SEG1_13+G_SEG1_13,  //"9"
A_SEG1_13+B_SEG1_13+C_SEG1_13            +E_SEG1_13+F_SEG1_13+G_SEG1_13,  //"A" 10
                        C_SEG1_13+D_SEG1_13+E_SEG1_13+F_SEG1_13+G_SEG1_13,  //"B" 11
A_SEG1_13                        +D_SEG1_13+E_SEG1_13+F_SEG1_13            ,  //"C" 12
            B_SEG1_13+C_SEG1_13+D_SEG1_13+E_SEG1_13            +G_SEG1_13,  //"D" 13
A_SEG1_13                        +D_SEG1_13+E_SEG1_13+F_SEG1_13+G_SEG1_13,  //"E" 14
A_SEG1_13                                    +E_SEG1_13+F_SEG1_13+G_SEG1_13,  //"F" 15
A_SEG1_13            +C_SEG1_13+D_SEG1_13+E_SEG1_13+F_SEG1_13            ,  //"G" 16
            B_SEG1_13+C_SEG1_13            +E_SEG1_13+F_SEG1_13+G_SEG1_13,  //"H" 17
                                                E_SEG1_13+F_SEG1_13,              //"I" 18
            B_SEG1_13+C_SEG1_13+D_SEG1_13,                                      //"J" 19
A_SEG1_13            +C_SEG1_13            +E_SEG1_13+F_SEG1_13+G_SEG1_13,  //"K" 20
                                    D_SEG1_13+E_SEG1_13+F_SEG1_13,              //"L" 21
A_SEG1_13+B_SEG1_13                                    +F_SEG1_13        ,      //"M" 22
                        C_SEG1_13            +E_SEG1_13            +G_SEG1_13,  //"N" 23
                        C_SEG1_13+D_SEG1_13+E_SEG1_13            +G_SEG1_13,  //"O" 24
A_SEG1_13+B_SEG1_13                        +E_SEG1_13+F_SEG1_13+G_SEG1_13,  //"P" 25
A_SEG1_13+B_SEG1_13+C_SEG1_13                        +F_SEG1_13+G_SEG1_13,  //"Q" 26
                                                E_SEG1_13            +G_SEG1_13,  //"R" 27
A_SEG1_13            +C_SEG1_13+D_SEG1_13            +F_SEG1_13+G_SEG1_13,  //"S" 28
A_SEG1_13+B_SEG1_13+C_SEG1_13,                                                  //"T" 29
            B_SEG1_13+C_SEG1_13+D_SEG1_13+E_SEG1_13+F_SEG1_13,              //"U" 30
            B_SEG1_13            +D_SEG1_13            +F_SEG1_13,              //"V" 31
            B_SEG1_13                                    +F_SEG1_13+G_SEG1_13,  //"W" 32
                        C_SEG1_13                        +F_SEG1_13+G_SEG1_13,  //"X" 33
            B_SEG1_13+C_SEG1_13+D_SEG1_13            +F_SEG1_13+G_SEG1_13,  //"Y" 34
A_SEG1_13+B_SEG1_13            +D_SEG1_13+E_SEG1_13            +G_SEG1_13,  //"Z" 35
                                                                        G_SEG1_13,  //"-" 36
0,                                                                                    //" " 37
};

const u8 CodeFlowRate[]={
A_SEG14_17+B_SEG14_17+C_SEG14_17+D_SEG14_17+E_SEG14_17+F_SEG14_17,              //"0"
            B_SEG14_17+C_SEG14_17,                                                  //"1"
A_SEG14_17+B_SEG14_17            +D_SEG14_17+E_SEG14_17            +G_SEG14_17,  //"2"
A_SEG14_17+B_SEG14_17+C_SEG14_17+D_SEG14_17                        +G_SEG14_17,  //"3"
            B_SEG14_17+C_SEG14_17                        +F_SEG14_17+G_SEG14_17,  //"4"
A_SEG14_17            +C_SEG14_17+D_SEG14_17            +F_SEG14_17+G_SEG14_17,  //"5"
A_SEG14_17            +C_SEG14_17+D_SEG14_17+E_SEG14_17+F_SEG14_17+G_SEG14_17,  //"6"
A_SEG14_17+B_SEG14_17+C_SEG14_17,                                                  //"7"
A_SEG14_17+B_SEG14_17+C_SEG14_17+D_SEG14_17+E_SEG14_17+F_SEG14_17+G_SEG14_17,  //"8"
A_SEG14_17+B_SEG14_17+C_SEG14_17+D_SEG14_17            +F_SEG14_17+G_SEG14_17,  //"9"
A_SEG14_17+B_SEG14_17+C_SEG14_17            +E_SEG14_17+F_SEG14_17+G_SEG14_17,  //"A" 10
                        C_SEG14_17+D_SEG14_17+E_SEG14_17+F_SEG14_17+G_SEG14_17,  //"B" 11
A_SEG14_17                        +D_SEG14_17+E_SEG14_17+F_SEG14_17            ,  //"C" 12
            B_SEG14_17+C_SEG14_17+D_SEG14_17+E_SEG14_17            +G_SEG14_17,  //"D" 13
A_SEG14_17                        +D_SEG14_17+E_SEG14_17+F_SEG14_17+G_SEG14_17,  //"E" 14
A_SEG14_17                                    +E_SEG14_17+F_SEG14_17+G_SEG14_17,  //"F" 15
A_SEG14_17            +C_SEG14_17+D_SEG14_17+E_SEG14_17+F_SEG14_17            ,  //"G" 16
            B_SEG14_17+C_SEG14_17            +E_SEG14_17+F_SEG14_17+G_SEG14_17,  //"H" 17
                                                E_SEG14_17+F_SEG14_17,              //"I" 18
            B_SEG14_17+C_SEG14_17+D_SEG14_17,                                      //"J" 19
A_SEG14_17            +C_SEG14_17            +E_SEG14_17+F_SEG14_17+G_SEG14_17,  //"K" 20
                                    D_SEG14_17+E_SEG14_17+F_SEG14_17,              //"L" 21
A_SEG14_17+B_SEG14_17                                    +F_SEG14_17        ,      //"M" 22
                        C_SEG14_17            +E_SEG14_17            +G_SEG14_17,  //"N" 23
                        C_SEG14_17+D_SEG14_17+E_SEG14_17            +G_SEG14_17,  //"O" 24
A_SEG14_17+B_SEG14_17                        +E_SEG14_17+F_SEG14_17+G_SEG14_17,  //"P" 25
A_SEG14_17+B_SEG14_17+C_SEG14_17                        +F_SEG14_17+G_SEG14_17,  //"Q" 26
                                                E_SEG14_17            +G_SEG14_17,  //"R" 27
A_SEG14_17            +C_SEG14_17+D_SEG14_17            +F_SEG14_17+G_SEG14_17,  //"S" 28
A_SEG14_17+B_SEG14_17+C_SEG14_17,                                                  //"T" 29
            B_SEG14_17+C_SEG14_17+D_SEG14_17+E_SEG14_17+F_SEG14_17,              //"U" 30
            B_SEG14_17            +D_SEG14_17            +F_SEG14_17,              //"V" 31
            B_SEG14_17                                    +F_SEG14_17+G_SEG14_17,  //"W" 32
                        C_SEG14_17                        +F_SEG14_17+G_SEG14_17,  //"X" 33
            B_SEG14_17+C_SEG14_17+D_SEG14_17            +F_SEG14_17+G_SEG14_17,  //"Y" 34
A_SEG14_17+B_SEG14_17            +D_SEG14_17+E_SEG14_17            +G_SEG14_17,  //"Z" 35
                                                                        G_SEG14_17,  //"-" 36
0,                                                                                    //" " 37
};

const u8 Code18_19_SEG[]={
A_SEG18_19+B_SEG18_19+C_SEG18_19+D_SEG18_19+E_SEG18_19+F_SEG18_19,              //"0"
            B_SEG18_19+C_SEG18_19,                                                  //"1"
A_SEG18_19+B_SEG18_19            +D_SEG18_19+E_SEG18_19            +G_SEG18_19,  //"2"
A_SEG18_19+B_SEG18_19+C_SEG18_19+D_SEG18_19                        +G_SEG18_19,  //"3"
            B_SEG18_19+C_SEG18_19                        +F_SEG18_19+G_SEG18_19,  //"4"
A_SEG18_19            +C_SEG18_19+D_SEG18_19            +F_SEG18_19+G_SEG18_19,  //"5"
A_SEG18_19            +C_SEG18_19+D_SEG18_19+E_SEG18_19+F_SEG18_19+G_SEG18_19,  //"6"
A_SEG18_19+B_SEG18_19+C_SEG18_19,                                                  //"7"
A_SEG18_19+B_SEG18_19+C_SEG18_19+D_SEG18_19+E_SEG18_19+F_SEG18_19+G_SEG18_19,  //"8"
A_SEG18_19+B_SEG18_19+C_SEG18_19+D_SEG18_19            +F_SEG18_19+G_SEG18_19,  //"9"
A_SEG18_19+B_SEG18_19+C_SEG18_19            +E_SEG18_19+F_SEG18_19+G_SEG18_19,  //"A" 10
                        C_SEG18_19+D_SEG18_19+E_SEG18_19+F_SEG18_19+G_SEG18_19,  //"B" 11
A_SEG18_19                        +D_SEG18_19+E_SEG18_19+F_SEG18_19            ,  //"C" 12
            B_SEG18_19+C_SEG18_19+D_SEG18_19+E_SEG18_19            +G_SEG18_19,  //"D" 13
A_SEG18_19                        +D_SEG18_19+E_SEG18_19+F_SEG18_19+G_SEG18_19,  //"E" 14
A_SEG18_19                                    +E_SEG18_19+F_SEG18_19+G_SEG18_19,  //"F" 15
A_SEG18_19            +C_SEG18_19+D_SEG18_19+E_SEG18_19+F_SEG18_19            ,  //"G" 16
            B_SEG18_19+C_SEG18_19            +E_SEG18_19+F_SEG18_19+G_SEG18_19,  //"H" 17
                                                E_SEG18_19+F_SEG18_19,              //"I" 18
            B_SEG18_19+C_SEG18_19+D_SEG18_19,                                      //"J" 19
A_SEG18_19            +C_SEG18_19            +E_SEG18_19+F_SEG18_19+G_SEG18_19,  //"K" 20
                                    D_SEG18_19+E_SEG18_19+F_SEG18_19,              //"L" 21
A_SEG18_19+B_SEG18_19                                    +F_SEG18_19        ,      //"M" 22
                        C_SEG18_19            +E_SEG18_19            +G_SEG18_19,  //"N" 23
                        C_SEG18_19+D_SEG18_19+E_SEG18_19            +G_SEG18_19,  //"O" 24
A_SEG18_19+B_SEG18_19                        +E_SEG18_19+F_SEG18_19+G_SEG18_19,  //"P" 25
A_SEG18_19+B_SEG18_19+C_SEG18_19                        +F_SEG18_19+G_SEG18_19,  //"Q" 26
                                                E_SEG18_19            +G_SEG18_19,  //"R" 27
A_SEG18_19            +C_SEG18_19+D_SEG18_19            +F_SEG18_19+G_SEG18_19,  //"S" 28
A_SEG18_19+B_SEG18_19+C_SEG18_19,                                                  //"T" 29
            B_SEG18_19+C_SEG18_19+D_SEG18_19+E_SEG18_19+F_SEG18_19,              //"U" 30
            B_SEG18_19            +D_SEG18_19            +F_SEG18_19,              //"V" 31
            B_SEG18_19                                    +F_SEG18_19+G_SEG18_19,  //"W" 32
                        C_SEG18_19                        +F_SEG18_19+G_SEG18_19,  //"X" 33
            B_SEG18_19+C_SEG18_19+D_SEG18_19            +F_SEG18_19+G_SEG18_19,  //"Y" 34
A_SEG18_19+B_SEG18_19            +D_SEG18_19+E_SEG18_19            +G_SEG18_19,  //"Z" 35
                                                                        G_SEG18_19,  //"-" 36
0,                                                                                    //" " 37                                                                                       //null50
};

/*******************************************************************************
液晶控制
*******************************************************************************/
void LcdModeInit(void)                                                               //deviceAddr=0or1
{
  unsigned short I;

  I2C_Init();
  I2C_Start();
  I2C_Write( PCF8576 | PCF8576_WRITE );                                         //选择器件型号并标志为写操作
  I2C_Write( COM_CONTINUE | PCF8576_ADDR );                                     //选择器件地址
  I2C_Write( COM_CONTINUE | MODESET | MUX_1_4 | BIAS_1_3 | LCD_ENABLED | NORMAL_MODE);  //设置器件
  I2C_Write( LAST_COMMAND | BLINK | BLINK_OFF | NORMAL_BLINK);    
  I2C_Stop();                                                                   //iic停止

  for(I=0; I<21; I++) display_data[I] = 0;
}

//******************************************************************************
void LcdLowpowerMode(void)
{
  I2C_Init();
  I2C_Start();
  I2C_Write( PCF8576 | PCF8576_WRITE );                                         //选择器件型号并标志为写操作
  I2C_Write( COM_CONTINUE | PCF8576_ADDR );                                     //选择器件地址
  I2C_Write( LAST_COMMAND | MODESET | MUX_1_4 | BIAS_1_3 | LCD_ENABLED | LOW_POWER_MODE);  //设置器件
  I2C_Stop();          
}

//******************************************************************************
void LcdWriteDisplay(void)
{
  u8 I,temp0,temp1;

  I2C_Start();
  I2C_Write( PCF8576 | PCF8576_WRITE );                                         //选择pcf8676并标记为写操作
  I2C_Write( COM_CONTINUE | PCF8576_ADDR );   
  
  //if((display_data[ALARM] & ALARM_BIT) == ALARM_BIT) I2C_Write( COM_CONTINUE | BLINK | BLINK_1HZ | NORMAL_BLINK);    
  //else                                                I2C_Write( COM_CONTINUE | BLINK | BLINK_OFF | NORMAL_BLINK);
    
  I2C_Write( LAST_COMMAND | LOAD_DATA_POIT );                                                              //ram0开始，这是最后一个命令，所以第一位C=0
  for(I=0; I<20; I++)
  {
    temp0   = display_data[I]<<4;
    temp1   = display_data[I + 1];
    temp1 >>= 4;
    temp0  |= temp1;
    I2C_Write(temp0);
  }
  I2C_Stop();
}

//******************************************************************************
void LcdWriteDisplayFirst(void)
{
   LcdWriteDisplay();
}

//******************************************************************************
void SetDisplayArray(u8 setData)
{
   u8 I;
   
   for( I=0; I<20 ; I++) display_data[I] = setData;
}

//******************************************************************************
void ClearDisplay(void)
{
//  u8 I;
//
//  I2C_Start();
//  I2C_Write( PCF8576 | PCF8576_WRITE );                                         //选择pcf8676并标记为写操作
//  I2C_Write( COM_CONTINUE | PCF8576_ADDR );  
//  I2C_Write( LAST_COMMAND | LOAD_DATA_POIT );                                                              //ram0开始，这是最后一个命令，所以第一位C=0
//  for(I=0; I<22; I++) I2C_Write(0);
//  I2C_Stop();
  
   SetDisplayArray(0); 
   LcdWriteDisplay();
}   

//******************************************************************************
void DisplayAll(void)
{
   SetDisplayArray(0xff);   
   LcdWriteDisplay();
}

//******************************************************************************
//LCD电池显示
//power:电池容量4-最高0-空
void BatteryGridDisplay(u8 gird)   
{
  if(isExtPowerInput)
  {
    display_data[EXT_PWR]   |=  EXT_PWR_BIT;
    display_data[BAT_T1]    &= ~BAT_T1_BIT;
    display_data[BAT_T2]    &= ~BAT_T2_BIT;
    display_data[BAT_T3]    &= ~BAT_T3_BIT;
    display_data[BAT_T4]    &= ~BAT_T4_BIT;
    display_data[BAT_BLOCK] &= ~BAT_BLOCK_BIT;
    return;
  }

  display_data[EXT_PWR]   &= ~EXT_PWR_BIT;
  display_data[BAT_BLOCK] |=  BAT_BLOCK_BIT;
  switch(gird)
  {
    case 0: 
      display_data[BAT_T1] &= ~BAT_T1_BIT;
      display_data[BAT_T2] &= ~BAT_T2_BIT;
      display_data[BAT_T3] &= ~BAT_T3_BIT;
      display_data[BAT_T4] &= ~BAT_T4_BIT;
      break;
      
    case 1:
      display_data[BAT_T1] &= ~BAT_T1_BIT;
      display_data[BAT_T2] &= ~BAT_T2_BIT;
      display_data[BAT_T3] &= ~BAT_T3_BIT;
      display_data[BAT_T4] |=  BAT_T4_BIT;
      break;

    case 2:
      display_data[BAT_T1] &= ~BAT_T1_BIT;
      display_data[BAT_T2] &= ~BAT_T2_BIT;
      display_data[BAT_T3] |=  BAT_T3_BIT;
      display_data[BAT_T4] |=  BAT_T4_BIT;
      break;

    case 3:
      display_data[BAT_T1] &= ~BAT_T1_BIT;
      display_data[BAT_T2] |=  BAT_T2_BIT;
      display_data[BAT_T3] |=  BAT_T3_BIT;
      display_data[BAT_T4] |=  BAT_T4_BIT;
      break;

    case 4:
      display_data[BAT_T1] |=  BAT_T1_BIT;
      display_data[BAT_T2] |=  BAT_T2_BIT;
      display_data[BAT_T3] |=  BAT_T3_BIT;
      display_data[BAT_T4] |=  BAT_T4_BIT;
      break;
  }
}   

//******************************************************************************
//LCD总量显示
//mark:总量标志
//pointer:小数点
//data:显示字符
//data_unit:单位
void TotalFlowRateDisplay(unsigned short FRUnit)
{
  display_data[ACC_SL]  &= ~ACC_SL_BIT;
  display_data[ACC_NCM] &= ~ACC_NCM_BIT;
  if(FRUnit == SL) 
  {
     display_data[ACC_1] = CodeACC[Dis2[3]];
     display_data[ACC_2] = CodeACC[Dis2[4]];
     display_data[ACC_3] = CodeACC[Dis2[5]];
     display_data[ACC_4] = CodeACC[Dis2[6]];
     display_data[ACC_5] = CodeACC[Dis2[7]];
     display_data[ACC_6] = CodeACC[Dis2[8]];
     display_data[ACC_7] = CodeACC[Dis2[9]];
     display_data[ACC_8] = CodeACC[Dis2[10]];
     display_data[ACC_SL]  |= ACC_SL_BIT;
  }
  else if(FRUnit == NM3) 
  {
     display_data[ACC_1] = CodeACC[Dis2[0]];
     display_data[ACC_2] = CodeACC[Dis2[1]];
     display_data[ACC_3] = CodeACC[Dis2[2]];
     display_data[ACC_4] = CodeACC[Dis2[3]];
     display_data[ACC_5] = CodeACC[Dis2[4]];
     display_data[ACC_6] = CodeACC[Dis2[5]];
     display_data[ACC_7] = CodeACC[Dis2[6]];
     display_data[ACC_8] = CodeACC[Dis2[7]];
     display_data[ACC_NCM] |= ACC_NCM_BIT;
  }

  display_data[ACC_POINT] |= ACC_POINT_BIT;
  display_data[TOTAL]     |= TOTAL_BIT;
}
   
//******************************************************************************
//LCD流量显示
//mark:流量标志
//pointer:小数点
//sign:单位
//data:显示字符
void FlowrateDisplay(unsigned short FRUnit)
{
//==============================================================================
#if(ENABLE_DISPLAY_FR_LARGE_SEGMENT)
  
  if((Dis1[4] == 0) && (Dis1[5] == 0))
  {
     if(Dis1[6] == 0) display_data[FLOW_1] = 0;
     else             display_data[FLOW_1] = CodeFlowRate[Dis1[6]];
     display_data[FLOW_2] = CodeFlowRate[Dis1[7]];
     display_data[FLOW_3] = CodeFlowRate[Dis1[8]];
     display_data[FLOW_4] = CodeFlowRate[Dis1[9]];
     display_data[FLOW_5] = 0;
     display_data[FLOW_6] = 0;

     display_data[FLOW_DEC_PONIT] |= FLOW_DEC_PONIT_BIT;       
  }
  else  
  {
     display_data[FLOW_1] = CodeFlowRate[Dis1[4]];
     display_data[FLOW_2] = CodeFlowRate[Dis1[5]];
     display_data[FLOW_3] = CodeFlowRate[Dis1[6]];
     display_data[FLOW_4] = CodeFlowRate[Dis1[7]];
     display_data[FLOW_5] = Code18_19_SEG[Dis1[8]];
     display_data[FLOW_6] = Code18_19_SEG[Dis1[9]];
  
     if(Dis1[4] == 0) display_data[FLOW_1] = 0;
     display_data[FLOW_POINT] |= FLOW_POINT_BIT;   
  }
#else
  display_data[FLOW_1] = CodeFlowRate[Dis1[4]];
  display_data[FLOW_2] = CodeFlowRate[Dis1[5]];
  display_data[FLOW_3] = CodeFlowRate[Dis1[6]];
  display_data[FLOW_4] = CodeFlowRate[Dis1[7]];
  display_data[FLOW_5] = Code18_19_SEG[Dis1[8]];
  display_data[FLOW_6] = Code18_19_SEG[Dis1[9]];
  
  if(Dis1[4]==0)
  {
     display_data[FLOW_1] = 0;
     if(Dis1[5] == 0)
     {
        display_data[FLOW_2] = 0;
        if(Dis1[6] == 0)
        {
           if(isReverseFlow) display_data[FLOW_3] = CodeFlowRate[WORD_LINE];
           else              display_data[FLOW_3] = 0;
        }
        else if(isReverseFlow) display_data[FLOW_2] = CodeFlowRate[WORD_LINE];
     }
     else if(isReverseFlow) display_data[FLOW_1] = CodeFlowRate[WORD_LINE];
  }
  display_data[FLOW_POINT] |= FLOW_POINT_BIT;  
#endif
//==============================================================================
  
#if(ENABLE_DISPLAY_FR_FLAG)  
  display_data[FLOW]     |= FLOW_BIT;
#else
  display_data[FLOW]     &= ~FLOW_BIT;
#endif   

  display_data[FLOW_SL]  &= ~FLOW_SL_BIT;
  display_data[FLOW_NCM] &= ~FLOW_NCM_BIT;
       if(FRUnit == SL)  display_data[FLOW_SL]  |= FLOW_SL_BIT;
  else if(FRUnit == NM3) display_data[FLOW_NCM] |= FLOW_NCM_BIT;
}   

//******************************************************************************
void TemperatureDisplay(unsigned short tmpD)
{
   display_data[TEMP_H] = 0;
   display_data[TEMP_M] = 0;
   //display_data[TEMP_L] = 0;
  
  if(tmpD >= TEMPRETURE_OFFSET) 
  {
     tmpD = tmpD - TEMPRETURE_OFFSET;
     //if(tmpD > 999) tmpD = 999;
      
     ConvertHEXToBCDArray(tmpD, &Dis1[0], 3, HIGH_FIRST);      
     if(Dis1[1] == 0) display_data[TEMP_H] |= CodeACC[WORD_NULL];
     else             display_data[TEMP_H] |= CodeACC[Dis1[1]];
     display_data[TEMP_M] |= CodeACC[Dis1[2]];
  }
  else
  {
     tmpD = TEMPRETURE_OFFSET - tmpD;
     
     ConvertHEXToBCDArray(tmpD, &Dis1[0], 3, HIGH_FIRST); 
     display_data[TEMP_H] |= CodeACC[WORD_LINE];
     if(Dis1[1] > 0) display_data[TEMP_M] = CodeACC[9];
     else            display_data[TEMP_M] = CodeACC[Dis1[2]];
  }
  
   //更新温度标志显示
   display_data[TEMP_FLAG]  |= TEMP_FLAG_BIT;  //温度计标志和单位
   display_data[TEMP_UNIT] |= TEMP_UNIT_BIT; 
}   

//******************************************************************************
void CommAddrDisplay(unsigned short tmpD)
{   
  ConvertHEXToBCDArray((unsigned long int)tmpD, &Dis1[0], 3, LOW_FIRST);
  display_data[PRESS_H] = CodeACC[Dis1[2]];
  display_data[PRESS_M] = CodeACC[Dis1[1]];
  display_data[PRESS_L] = CodeACC[Dis1[0]];
}

//******************************************************************************
void GasChangeDisplay(void)
{   
  display_data[PRESS_H] = CodeACC[WORD_G];
  display_data[PRESS_M] = CodeACC[WORD_A];
  display_data[PRESS_L] = CodeACC[WORD_S];
}

//******************************************************************************
void AirDisplay(void)
{   
  display_data[PRESS_H] = CodeACC[WORD_NULL];
  display_data[PRESS_M] = CodeACC[WORD_NULL];
  display_data[PRESS_L] = CodeACC[WORD_NULL];
}

//******************************************************************************
void DebugDisplay(void)  
{
   display_data[PRESS_H] = CodeACC[WORD_D];
   display_data[PRESS_M] = CodeACC[WORD_B];
   display_data[PRESS_L] = CodeACC[WORD_G];
}

//******************************************************************************
void CalibrationDisplay(void)  
{
   display_data[PRESS_H] = CodeACC[WORD_C];
   display_data[PRESS_M] = CodeACC[WORD_A];
   display_data[PRESS_L] = CodeACC[WORD_L];
}

//******************************************************************************
void ErrorDisplay(unsigned short error)                                           //error=---xxxxx:e5e4e3e2e1
{
  display_data[ALARM] &= ~ALARM_BIT;
  if((error & SENSOR_ERROR)    == SENSOR_ERROR)    display_data[ALARM] |= ALARM_BIT;
  if((error & POLLUTION_ALARM) == POLLUTION_ALARM) display_data[ALARM] |= ALARM_BIT;
  if((error & HARD_ALARM)      == HARD_ALARM)      display_data[ALARM] |= ALARM_BIT;
  if((error & FR_ALARM)        == FR_ALARM)        display_data[ALARM] |= ALARM_BIT;
  if((error & BATTERY_ALARM)   == BATTERY_ALARM)   display_data[ALARM] |= ALARM_BIT;
}

//******************************************************************************
void HardWareAlarmInfo(unsigned short error)
{   
  if ((error & HARD_ALARM) != HARD_ALARM) return;
//  display_data[ERR_3] |= (u8)ERR_3_BIT;
     
  display_data[PRESS_H] = CodeACC[WORD_E]; 
  error >>= 8;     
  display_data[PRESS_M] = CodeACC[error&0x0f]; 
  error >>= 4; 
  display_data[PRESS_L] = CodeACC[error]; 
}

//******************************************************************************
void ClearACCDisplay(void)
{
   // display acc flowrate
   //ACC 最高位

   unsigned short I;
     
   for(I=ACC_1; I>= ACC_8; I--) display_data[I] &= (u8)P_SEG1_13;
}

//******************************************************************************
void ZeroFlowrateDisplay(void)
{
  display_data[FLOW_1] = 0;
  display_data[FLOW_2] = 0;
  display_data[FLOW_3] = 0;
  display_data[FLOW_4] = CodeFlowRate[0];
  display_data[FLOW_5] = 0;
  display_data[FLOW_6] = 0;
  
#if(ENABLE_DISPLAY_FR_FLAG)
  display_data[FLOW]     |=  FLOW_BIT;
#else
  display_data[FLOW]     &= ~FLOW_BIT;
#endif   
  
  display_data[FLOW_SL]  &= ~ACC_SL_BIT;
  display_data[FLOW_NCM] &= ~ACC_NCM_BIT;

       if(flowUnit == SL)  display_data[FLOW_SL]  |= FLOW_SL_BIT;
  else if(flowUnit == NM3) display_data[FLOW_NCM] |= FLOW_NCM_BIT;
  
#if(ENABLE_DISPLAY_ACC)
  TotalFlowRateDisplay(NM3);
#endif
  ErrorDisplay(alarmState);
  BatteryGridDisplay(batteryGrid);
  LcdWriteDisplay();
}

//##############################################################################
#endif
//##############################################################################