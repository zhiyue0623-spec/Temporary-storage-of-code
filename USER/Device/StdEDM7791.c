#include "../User/Main/HeaderFileList.h"

/* ENABLE_USE_EDM7791 define start--------------------------------------------------*/
#if(ENABLE_USE_EDM7791)
/* --------------------------------------------------------------------------------*/

const u8 DigitalSN[ ] = {
WORD_0, WORD_1, WORD_2, WORD_3, WORD_4, WORD_5, WORD_6, WORD_7, WORD_8, WORD_9,   
  WORD_A, WORD_B, WORD_C, WORD_D, WORD_E, WORD_F};


// for flowRate display
const u8 CodeFlowRate[]={
A_SEG_IC0_0+B_SEG_IC0_0+C_SEG_IC0_0+D_SEG_IC0_0+E_SEG_IC0_0+F_SEG_IC0_0,              //"0"
  B_SEG_IC0_0+C_SEG_IC0_0,                                                  //"1"
A_SEG_IC0_0+B_SEG_IC0_0            +D_SEG_IC0_0+E_SEG_IC0_0            +G_SEG_IC0_0,  //"2"
  A_SEG_IC0_0+B_SEG_IC0_0+C_SEG_IC0_0+D_SEG_IC0_0                        +G_SEG_IC0_0,  //"3"
B_SEG_IC0_0+C_SEG_IC0_0                        +F_SEG_IC0_0+G_SEG_IC0_0,  //"4"
  A_SEG_IC0_0            +C_SEG_IC0_0+D_SEG_IC0_0            +F_SEG_IC0_0+G_SEG_IC0_0,  //"5"
A_SEG_IC0_0            +C_SEG_IC0_0+D_SEG_IC0_0+E_SEG_IC0_0+F_SEG_IC0_0+G_SEG_IC0_0,  //"6"
  A_SEG_IC0_0+B_SEG_IC0_0+C_SEG_IC0_0,                                                  //"7"
A_SEG_IC0_0+B_SEG_IC0_0+C_SEG_IC0_0+D_SEG_IC0_0+E_SEG_IC0_0+F_SEG_IC0_0+G_SEG_IC0_0,  //"8"
  A_SEG_IC0_0+B_SEG_IC0_0+C_SEG_IC0_0+D_SEG_IC0_0            +F_SEG_IC0_0+G_SEG_IC0_0,  //"9"
A_SEG_IC0_0+B_SEG_IC0_0+C_SEG_IC0_0            +E_SEG_IC0_0+F_SEG_IC0_0+G_SEG_IC0_0,  //"A" 10
  C_SEG_IC0_0+D_SEG_IC0_0+E_SEG_IC0_0+F_SEG_IC0_0+G_SEG_IC0_0,  //"B" 11
A_SEG_IC0_0                        +D_SEG_IC0_0+E_SEG_IC0_0+F_SEG_IC0_0            ,  //"C" 12
  B_SEG_IC0_0+C_SEG_IC0_0+D_SEG_IC0_0+E_SEG_IC0_0            +G_SEG_IC0_0,  //"D" 13
A_SEG_IC0_0                        +D_SEG_IC0_0+E_SEG_IC0_0+F_SEG_IC0_0+G_SEG_IC0_0,  //"E" 14
  A_SEG_IC0_0                                    +E_SEG_IC0_0+F_SEG_IC0_0+G_SEG_IC0_0,  //"F" 15
A_SEG_IC0_0            +C_SEG_IC0_0+D_SEG_IC0_0+E_SEG_IC0_0+F_SEG_IC0_0            ,  //"G" 16
  B_SEG_IC0_0+C_SEG_IC0_0            +E_SEG_IC0_0+F_SEG_IC0_0+G_SEG_IC0_0,  //"H" 17
E_SEG_IC0_0+F_SEG_IC0_0,              //"I" 18
  B_SEG_IC0_0+C_SEG_IC0_0+D_SEG_IC0_0,                                      //"J" 19
A_SEG_IC0_0            +C_SEG_IC0_0            +E_SEG_IC0_0+F_SEG_IC0_0+G_SEG_IC0_0,  //"K" 20
  D_SEG_IC0_0+E_SEG_IC0_0+F_SEG_IC0_0,              //"L" 21
A_SEG_IC0_0+B_SEG_IC0_0                                    +F_SEG_IC0_0        ,      //"M" 22
  C_SEG_IC0_0            +E_SEG_IC0_0            +G_SEG_IC0_0,  //"N" 23
C_SEG_IC0_0+D_SEG_IC0_0+E_SEG_IC0_0            +G_SEG_IC0_0,  //"O" 24
  A_SEG_IC0_0+B_SEG_IC0_0                        +E_SEG_IC0_0+F_SEG_IC0_0+G_SEG_IC0_0,  //"P" 25
A_SEG_IC0_0+B_SEG_IC0_0+C_SEG_IC0_0                        +F_SEG_IC0_0+G_SEG_IC0_0,  //"Q" 26
  E_SEG_IC0_0            +G_SEG_IC0_0,  //"R" 27
A_SEG_IC0_0            +C_SEG_IC0_0+D_SEG_IC0_0            +F_SEG_IC0_0+G_SEG_IC0_0,  //"S" 28
  A_SEG_IC0_0+B_SEG_IC0_0+C_SEG_IC0_0,                                                  //"T" 29
B_SEG_IC0_0+C_SEG_IC0_0+D_SEG_IC0_0+E_SEG_IC0_0+F_SEG_IC0_0,              //"U" 30
  B_SEG_IC0_0            +D_SEG_IC0_0            +F_SEG_IC0_0,              //"V" 31
B_SEG_IC0_0                                    +F_SEG_IC0_0+G_SEG_IC0_0,  //"W" 32
  C_SEG_IC0_0                        +F_SEG_IC0_0+G_SEG_IC0_0,  //"X" 33
B_SEG_IC0_0+C_SEG_IC0_0+D_SEG_IC0_0            +F_SEG_IC0_0+G_SEG_IC0_0,  //"Y" 34
  A_SEG_IC0_0+B_SEG_IC0_0            +D_SEG_IC0_0+E_SEG_IC0_0            +G_SEG_IC0_0,  //"Z" 35
G_SEG_IC0_0,  //"-" 36
  0,                                                                                    //" " 37
};
  
// for temperature and pressure display
const u8 CodeTemperature[ ]  = {
A_SEG_IC0_1+B_SEG_IC0_1+C_SEG_IC0_1+D_SEG_IC0_1+E_SEG_IC0_1+F_SEG_IC0_1,              //"0"
  B_SEG_IC0_1+C_SEG_IC0_1,                                                  //"1"
A_SEG_IC0_1+B_SEG_IC0_1            +D_SEG_IC0_1+E_SEG_IC0_1            +G_SEG_IC0_1,  //"2"
  A_SEG_IC0_1+B_SEG_IC0_1+C_SEG_IC0_1+D_SEG_IC0_1                        +G_SEG_IC0_1,  //"3"
B_SEG_IC0_1+C_SEG_IC0_1                        +F_SEG_IC0_1+G_SEG_IC0_1,  //"4"
  A_SEG_IC0_1            +C_SEG_IC0_1+D_SEG_IC0_1            +F_SEG_IC0_1+G_SEG_IC0_1,  //"5"
A_SEG_IC0_1            +C_SEG_IC0_1+D_SEG_IC0_1+E_SEG_IC0_1+F_SEG_IC0_1+G_SEG_IC0_1,  //"6"
  A_SEG_IC0_1+B_SEG_IC0_1+C_SEG_IC0_1,                                                  //"7"
A_SEG_IC0_1+B_SEG_IC0_1+C_SEG_IC0_1+D_SEG_IC0_1+E_SEG_IC0_1+F_SEG_IC0_1+G_SEG_IC0_1,  //"8"
  A_SEG_IC0_1+B_SEG_IC0_1+C_SEG_IC0_1+D_SEG_IC0_1            +F_SEG_IC0_1+G_SEG_IC0_1,  //"9"
A_SEG_IC0_1+B_SEG_IC0_1+C_SEG_IC0_1            +E_SEG_IC0_1+F_SEG_IC0_1+G_SEG_IC0_1,  //"A" 10
  C_SEG_IC0_1+D_SEG_IC0_1+E_SEG_IC0_1+F_SEG_IC0_1+G_SEG_IC0_1,  //"B" 11
A_SEG_IC0_1                        +D_SEG_IC0_1+E_SEG_IC0_1+F_SEG_IC0_1            ,  //"C" 12
  B_SEG_IC0_1+C_SEG_IC0_1+D_SEG_IC0_1+E_SEG_IC0_1            +G_SEG_IC0_1,  //"D" 13
A_SEG_IC0_1                        +D_SEG_IC0_1+E_SEG_IC0_1+F_SEG_IC0_1+G_SEG_IC0_1,  //"E" 14
  A_SEG_IC0_1                                    +E_SEG_IC0_1+F_SEG_IC0_1+G_SEG_IC0_1,  //"F" 15
A_SEG_IC0_1            +C_SEG_IC0_1+D_SEG_IC0_1+E_SEG_IC0_1+F_SEG_IC0_1            ,  //"G" 16
  B_SEG_IC0_1+C_SEG_IC0_1            +E_SEG_IC0_1+F_SEG_IC0_1+G_SEG_IC0_1,  //"H" 17
E_SEG_IC0_1+F_SEG_IC0_1,              //"I" 18
  B_SEG_IC0_1+C_SEG_IC0_1+D_SEG_IC0_1,                                      //"J" 19
A_SEG_IC0_1            +C_SEG_IC0_1            +E_SEG_IC0_1+F_SEG_IC0_1+G_SEG_IC0_1,  //"K" 20
  D_SEG_IC0_1+E_SEG_IC0_1+F_SEG_IC0_1,              //"L" 21
A_SEG_IC0_1+B_SEG_IC0_1                                    +F_SEG_IC0_1        ,      //"M" 22
  C_SEG_IC0_1            +E_SEG_IC0_1            +G_SEG_IC0_1,  //"N" 23
C_SEG_IC0_1+D_SEG_IC0_1+E_SEG_IC0_1            +G_SEG_IC0_1,  //"O" 24
  A_SEG_IC0_1+B_SEG_IC0_1                        +E_SEG_IC0_1+F_SEG_IC0_1+G_SEG_IC0_1,  //"P" 25
A_SEG_IC0_1+B_SEG_IC0_1+C_SEG_IC0_1                        +F_SEG_IC0_1+G_SEG_IC0_1,  //"Q" 26
  E_SEG_IC0_1            +G_SEG_IC0_1,  //"R" 27
A_SEG_IC0_1            +C_SEG_IC0_1+D_SEG_IC0_1            +F_SEG_IC0_1+G_SEG_IC0_1,  //"S" 28
  A_SEG_IC0_1+B_SEG_IC0_1+C_SEG_IC0_1,                                                  //"T" 29
B_SEG_IC0_1+C_SEG_IC0_1+D_SEG_IC0_1+E_SEG_IC0_1+F_SEG_IC0_1,              //"U" 30
  B_SEG_IC0_1            +D_SEG_IC0_1            +F_SEG_IC0_1,              //"V" 31
B_SEG_IC0_1                                    +F_SEG_IC0_1+G_SEG_IC0_1,  //"W" 32
  C_SEG_IC0_1                        +F_SEG_IC0_1+G_SEG_IC0_1,  //"X" 33
B_SEG_IC0_1+C_SEG_IC0_1+D_SEG_IC0_1            +F_SEG_IC0_1+G_SEG_IC0_1,  //"Y" 34
  A_SEG_IC0_1+B_SEG_IC0_1            +D_SEG_IC0_1+E_SEG_IC0_1            +G_SEG_IC0_1,  //"Z" 35
G_SEG_IC0_1,  //"-" 36
  0,                                                                                    //" " 37
};    
  
// for total flowRate display
const u8 CodeACC[ ] = {
A_SEG_IC2_0+B_SEG_IC2_0+C_SEG_IC2_0+D_SEG_IC2_0+E_SEG_IC2_0+F_SEG_IC2_0,              //"0"
  B_SEG_IC2_0+C_SEG_IC2_0,                                                  //"1"
A_SEG_IC2_0+B_SEG_IC2_0            +D_SEG_IC2_0+E_SEG_IC2_0            +G_SEG_IC2_0,  //"2"
  A_SEG_IC2_0+B_SEG_IC2_0+C_SEG_IC2_0+D_SEG_IC2_0                        +G_SEG_IC2_0,  //"3"
B_SEG_IC2_0+C_SEG_IC2_0                        +F_SEG_IC2_0+G_SEG_IC2_0,  //"4"
  A_SEG_IC2_0            +C_SEG_IC2_0+D_SEG_IC2_0            +F_SEG_IC2_0+G_SEG_IC2_0,  //"5"
A_SEG_IC2_0            +C_SEG_IC2_0+D_SEG_IC2_0+E_SEG_IC2_0+F_SEG_IC2_0+G_SEG_IC2_0,  //"6"
  A_SEG_IC2_0+B_SEG_IC2_0+C_SEG_IC2_0,                                                  //"7"
A_SEG_IC2_0+B_SEG_IC2_0+C_SEG_IC2_0+D_SEG_IC2_0+E_SEG_IC2_0+F_SEG_IC2_0+G_SEG_IC2_0,  //"8"
  A_SEG_IC2_0+B_SEG_IC2_0+C_SEG_IC2_0+D_SEG_IC2_0            +F_SEG_IC2_0+G_SEG_IC2_0,  //"9"
A_SEG_IC2_0+B_SEG_IC2_0+C_SEG_IC2_0            +E_SEG_IC2_0+F_SEG_IC2_0+G_SEG_IC2_0,  //"A" 10
  C_SEG_IC2_0+D_SEG_IC2_0+E_SEG_IC2_0+F_SEG_IC2_0+G_SEG_IC2_0,  //"B" 11
A_SEG_IC2_0                        +D_SEG_IC2_0+E_SEG_IC2_0+F_SEG_IC2_0            ,  //"C" 12
  B_SEG_IC2_0+C_SEG_IC2_0+D_SEG_IC2_0+E_SEG_IC2_0            +G_SEG_IC2_0,  //"D" 13
A_SEG_IC2_0                        +D_SEG_IC2_0+E_SEG_IC2_0+F_SEG_IC2_0+G_SEG_IC2_0,  //"E" 14
  A_SEG_IC2_0                                    +E_SEG_IC2_0+F_SEG_IC2_0+G_SEG_IC2_0,  //"F" 15
A_SEG_IC2_0            +C_SEG_IC2_0+D_SEG_IC2_0+E_SEG_IC2_0+F_SEG_IC2_0            ,  //"G" 16
  B_SEG_IC2_0+C_SEG_IC2_0            +E_SEG_IC2_0+F_SEG_IC2_0+G_SEG_IC2_0,  //"H" 17
E_SEG_IC2_0+F_SEG_IC2_0,              //"I" 18
  B_SEG_IC2_0+C_SEG_IC2_0+D_SEG_IC2_0,                                      //"J" 19
A_SEG_IC2_0            +C_SEG_IC2_0            +E_SEG_IC2_0+F_SEG_IC2_0+G_SEG_IC2_0,  //"K" 20
  D_SEG_IC2_0+E_SEG_IC2_0+F_SEG_IC2_0,              //"L" 21
A_SEG_IC2_0+B_SEG_IC2_0                                    +F_SEG_IC2_0        ,      //"M" 22
  C_SEG_IC2_0            +E_SEG_IC2_0            +G_SEG_IC2_0,  //"N" 23
C_SEG_IC2_0+D_SEG_IC2_0+E_SEG_IC2_0            +G_SEG_IC2_0,  //"O" 24
  A_SEG_IC2_0+B_SEG_IC2_0                        +E_SEG_IC2_0+F_SEG_IC2_0+G_SEG_IC2_0,  //"P" 25
A_SEG_IC2_0+B_SEG_IC2_0+C_SEG_IC2_0                        +F_SEG_IC2_0+G_SEG_IC2_0,  //"Q" 26
  E_SEG_IC2_0            +G_SEG_IC2_0,  //"R" 27
A_SEG_IC2_0            +C_SEG_IC2_0+D_SEG_IC2_0            +F_SEG_IC2_0+G_SEG_IC2_0,  //"S" 28
  A_SEG_IC2_0+B_SEG_IC2_0+C_SEG_IC2_0,                                                  //"T" 29
B_SEG_IC2_0+C_SEG_IC2_0+D_SEG_IC2_0+E_SEG_IC2_0+F_SEG_IC2_0,              //"U" 30
  B_SEG_IC2_0            +D_SEG_IC2_0            +F_SEG_IC2_0,              //"V" 31
B_SEG_IC2_0                                    +F_SEG_IC2_0+G_SEG_IC2_0,  //"W" 32
  C_SEG_IC2_0                        +F_SEG_IC2_0+G_SEG_IC2_0,  //"X" 33
B_SEG_IC2_0+C_SEG_IC2_0+D_SEG_IC2_0            +F_SEG_IC2_0+G_SEG_IC2_0,  //"Y" 34
  A_SEG_IC2_0+B_SEG_IC2_0            +D_SEG_IC2_0+E_SEG_IC2_0            +G_SEG_IC2_0,  //"Z" 35
G_SEG_IC2_0,  //"-" 36
  0,                                                                                    //" " 37
};   
  
/*****************************************************************************************************************
液晶控制 
*****************************************************************************************************************/                                 
void LcdModeInit(void)//deviceAddr = 0 or 1
{  
  I2C2_Init();
  I2C2_Start();
  I2C2_Write( PCF8576 | PCF8576_WRITE );      //选择pcf8676 
//  I2C2_Write(224);                            //选择子器件,device select
//  I2C2_Write(200);                            //writ mode set
//  I2C2_Write(0xf0);                           //no blink
  I2C2_Write(CMD | DEVICE );                  //选择子器件,device select
  I2C2_Write(CMD | MODE_SET | BLANK_ON | MUX_4_BP | BIAS_1_3);                 //writ mode set
  I2C2_Write(CMD | BLINK | BLINK_OFF);                //no blink
  I2C2_Stop(); 
  
  I2C2_Start();  
  I2C2_Write( PCF8576 | PCF8576_WRITE );        //选择pcf8676 
//  I2C2_Write(225);                            //选择子器件,device select
//  I2C2_Write(200);                            //writ mode set
//  I2C2_Write(0xf0);                           //no blink
    I2C2_Write(CMD | DEVICE | 0X01 );           //选择子器件,device select
  I2C2_Write(CMD | MODE_SET | BLANK_ON  | MUX_4_BP | BIAS_1_3);    //writ mode set
  I2C2_Write(CMD | BLINK | BLINK_OFF);                //no blink
  I2C2_Stop();                                //iic停止
  
  //u16 I;
  //for(I=0; I<20; I++) { display_data[I] = 0; display_data[I] = 0; }
  
  //  temp[0] = 224;
  //  temp[1] = 200;
  //  temp[2] = 0xf0;
  //  I2C2_Master_Transmit(PCF8576, &temp[0], 3);
  //  
  //  temp[0] = 225;
  //  temp[1] = 200;
  //  temp[2] = 0xf0;
  //  I2C2_Master_Transmit(PCF8576, &temp[0], 3);
}

/******************************************************************************/
void FullScreenFlashing(void)
{
  I2C2_Start();
  I2C2_Write( PCF8576 | PCF8576_WRITE );      //选择pcf8676 
  I2C2_Write(CMD | DEVICE );                  //选择子器件,device select
  I2C2_Write(CMD | BLINK | BLINK_2HZ);                //no blink
  I2C2_Stop(); 
  
  I2C2_Start();  
  I2C2_Write( PCF8576 | PCF8576_WRITE );      //选择pcf8676 
  I2C2_Write(CMD | DEVICE | 0x01);            //选择子器件,device select
  I2C2_Write(CMD | BLINK | BLINK_2HZ);                //no blink
  I2C2_Stop();                                //iic停止
}

/******************************************************************************/
void LcdWriteDisplayFirst(void)
{
  u32 I;
  
  I2C2_Start();
  I2C2_Write( PCF8576 | PCF8576_WRITE );                                         //选择pcf8676 
  I2C2_Write(CMD | DEVICE | 0X01);                                               //选择子器件,device select                                                          //选择子器件,device select
  I2C2_Write(0);                                                                 //ram 0开始,这是最后一个命令，所以第一位C = 0
  for (I = 20; I < 34; I++) I2C2_Write(display_data[I]);
  I2C2_Stop();
  
  //  temp[0] = 225;
  //  temp[1] = 0;
  //  for (I = 2, K = 20; K < 34; I++, K++) temp[I] = display_data[K];
  //  
  //  I2C2_Master_Transmit(PCF8576, &temp[0], 16);
}

/******************************************************************************/
void LcdWriteDisplaySecond(void)
{
  u32 I;
  
  I2C2_Start();
  I2C2_Write( PCF8576 | PCF8576_WRITE );                                         //选择pcf8676 
  I2C2_Write(CMD | DEVICE );                                                                        //选择子器件,device select
  I2C2_Write(0);                                                                 //ram 0开始，这是最后一个命令，所以第一位C = 0
  for (I = 0; I < 20; I++) I2C2_Write(display_data[I]);
  I2C2_Stop();
  
  //  temp[0] = 224;
  //  temp[1] = 0;
  //  for (I = 2, K = 0; K < 20; I++, K++) temp[I] = display_data[K];
  //  I2C2_Master_Transmit(PCF8576, &temp[0], 22);
  
}

/******************************************************************************/
void LcdWriteDisplay(void)
{
  LcdModeInit();
  LcdWriteDisplayFirst();
  LcdWriteDisplaySecond();
}

/******************************************************************************/
void SetDisplayArray(u8 setData)
{
  u32 I;
  for( I=0; I<34 ; I++) display_data[I] = setData;
}

/******************************************************************************/
void ClearDisplay(void)
{
  SetDisplayArray(0);
  LcdWriteDisplay();
}

/******************************************************************************/
void DisplayAll(u8 disData)
{
  LcdModeInit();
  SetDisplayArray(disData);   
  LcdWriteDisplay();
}

/******************************************************************************/
//void MeterInfoDisplay(void)
//{
//  display_data[ACC_1] = CodeACC[WORD_A];
//  display_data[ACC_2] = CodeACC[WORD_D];
//  display_data[ACC_3] = CodeACC[WORD_D];
//  display_data[ACC_4] = CodeACC[WORD_R];
//  
//  ConvertHEXToBCDArray(localAddress, &Dis1[0], 3, LOW_FIRST);
//  
//  display_data[ACC_6] = CodeACC[Dis1[2]]; 
//  display_data[ACC_7] = CodeACC[Dis1[1]];             
//  display_data[ACC_8] = CodeACC[Dis1[0]];  
//  
//  //display version
//  display_data[FLOW_7]  = CodeFlowRate[WORD_V]; 
//  display_data[FLOW_7] |= FLOW_POINT_BIT;
//  display_data[FLOW_8]  = CodeFlowRate[softVersion>>12]; 
//  display_data[FLOW_9]  = CodeFlowRate[(softVersion>>8)&0x000f]; 
//  display_data[FLOW_10] = CodeFlowRate[(softVersion>>4)&0x000f]; 
//  display_data[FLOW_11] = CodeFlowRate[softVersion&0x000f]; 
//  LcdWriteDisplay();
//}

/******************************************************************************/
//void TemperatureDisplay(u8 minus, u8 *dataPoint)  
void TemperatureDisplay(u16 tmpD)  
{
  //u8 temp[3];
  
  display_data[TEMP_H] = 0;
  display_data[TEMP_M] = 0;
  display_data[TEMP_L] = 0;
  
  if(tmpD >= TEMPRETURE_OFFSET) 
  {
    tmpD = tmpD - TEMPRETURE_OFFSET;
    //if(tmpD > 999) tmpD = 999;
  }
  else
  {
    tmpD = TEMPRETURE_OFFSET - tmpD;
    display_data[TEMP_MINUS] |= BIT4;  //温度负
  }
  
  ConvertHEXToBCDArray(tmpD, &Dis1[0], 5, HIGH_FIRST);
  if(Dis1[1] == 0) display_data[TEMP_H] |= CodeTemperature[WORD_NULL];
  else             display_data[TEMP_H] |= CodeTemperature[Dis1[1]];
  display_data[TEMP_M] |= CodeTemperature[Dis1[2]];
  display_data[TEMP_L] |= CodeTemperature[Dis1[3]];
  
  //更新温度标志显示
  display_data[TEMP_FLAG]  |= TEMP_FLAG_BIT;  //温度计标志和单位
  display_data[TEMP_POINT] |= TEMP_DOT_BIT;   //温度小数点
  
  //更新负号显示
  //if(minus == 0) display_data[TEMP_MINUS] &= ~BIT4;  //温度正
  //else           display_data[TEMP_MINUS] |=  BIT4;  //温度负
}

/******************************************************************************/
void PressDisplay(u32 tmpD)
{
  u8 temp[7], I, J, K;

  ConvertHEXToBCDArray(tmpD, &temp[0], 7, HIGH_FIRST);

  for(I=PRESS_1, K=PRESS_1, J=0; I >= PRESS_6; I--, J++)
    {
      display_data[I] &= (u8)BIT4;
      if((K > PRESS_4) && (temp[J] == 0))
      {
        display_data[I] |= CodeTemperature[WORD_NULL]; 
        K++;
      }
      else
      {
        K = PRESS_4;
        display_data[I] |= CodeTemperature[temp[J]]; 
      }
    }

  
//  for(I = 5; I > 2; I--)
//  {  
//    if(temp[I] != 0) break;
//    display_data[PRESS_1 - I] &= BIT4;
//  }   
  
  //压力标志
  display_data[PRESS_FLAG]  |= BIT4;    
  display_data[PRESS_POINT] |= BIT4;  //Point
}

/******************************************************************************/
void BatteryGridDisplay(u8 gird) //power为1二进制----****，其中*代表是否显示该位
{ 
#ifndef ENABLE_EXTPOWER_DETECT 
#pragma message("**[undefined]** ENABLE_EXTPOWER_DETECT")
#elif(ENABLE_EXTPOWER_DETECT)
  if(state.ExtPowerInput) 
  {
    display_data[BATTERY_H] &= ~(BAT_T3 + BAT_BLOCK);
    display_data[BATTERY_L] &= ~(BAT_T1 + BAT_T2 + BAT_T4);
    return;
  }
#endif
  
  //电池外壳标志
  //满电量位
  display_data[BATTERY_H] |= (BAT_T3 + BAT_BLOCK);
  display_data[BATTERY_L] |= (BAT_T1 + BAT_T2 + BAT_T4);
  
  if(gird > 3) return;
  display_data[BATTERY_L] &= ~BAT_T4; 
  
  if(gird > 2) return;
  display_data[BATTERY_H] &= ~BAT_T3; 
  
  if(gird > 1) return;
  display_data[BATTERY_L] &= ~BAT_T2; 
  
  if(gird > 0)  return;
  display_data[BATTERY_L] &= ~BAT_T1; 
}

/******************************************************************************/
void TotalFlowRateDisplay(u16 FRUnit)
{  
  // display acc flowrate
  //ACC 最高位
  u16 I, K=0, J=0;   
  
  if(FRUnit == (u16)SL)  
  {
    if((Dis2[0] != 0) || (Dis2[1] != 0) || (Dis2[2] != 0))
    {
      for(I = ACC_1, J=ACC_INT4; I < ACC_12; I++, J++)
      {
         display_data[I] &= (u8)BIT0;
         display_data[I] |= CodeACC[Dis2[J]]; 
      }
    }
    else
    {
      for(I = ACC_1, K=ACC_1, J=ACC_INT4; I < ACC_12; I++, J++)
      {
        display_data[I] &= (u8)BIT0;
        if((K < ACC_8) && (Dis2[J] == 0))
        {
          display_data[I] |= CodeACC[WORD_NULL]; 
          K++;
        }
        else
        {
          K = ACC_12;
          display_data[I] |= CodeACC[Dis2[J]]; 
        }
      }
    }   
  }
  else
  {
    for(I = ACC_1, K=ACC_1, J=ACC_INT1; I < ACC_12; I++, J++)
    {
      display_data[I] &= (u8)BIT0;
      if((K < ACC_8) && (Dis2[J] == 0))
      {
        display_data[I] |= CodeACC[WORD_NULL]; 
        K++;
      }
      else
      {
        K = ACC_12;
        display_data[I] |= CodeACC[Dis2[J]]; 
      }
    }
  }
  
  display_data[ACC_12] &= (u8)BIT0;
  display_data[ACC_12] |= CodeACC[WORD_NULL];
  
  //point
  display_data[ACC_POINT] |= (u8)ACC_POINT_BIT; 
  //language
  display_data[ACC_ENG]   |=  (u8)ACC_ENG_BIT;
  display_data[ACC_CHN]   |=  (u8)ACC_CHN_BIT;
  if(language == ENGLISH)      display_data[ACC_CHN] &= ~(u8)ACC_CHN_BIT;
  else if(language == CHINESE) display_data[ACC_ENG] &= ~(u8)ACC_ENG_BIT;
  
  //==============================================================================
  // EDM7791-03D
#if(ENABLE_EMD779103D)   
  if(SysLcd == EDM779103D)
  {
    display_data[E3D_ACC_SL]  &= ~(u8)E3D_ACC_SL_BIT;
    display_data[E3D_ACC_SCF] &= ~(u8)E3D_ACC_SCF_BIT;
    display_data[E3D_ACC_M3]  &= ~(u8)E3D_ACC_M3_BIT;
    
    if(FRUnit == (u8)NM3)      display_data[E3D_ACC_M3]  |= (u8)E3D_ACC_M3_BIT;  // NM3
    else if(FRUnit == (u8)SL)  display_data[E3D_ACC_SL]  |= (u8)E3D_ACC_SL_BIT;   // SL
    else if(FRUnit == (u8)SCF) display_data[E3D_ACC_SCF] |= (u8)E3D_ACC_SCF_BIT;  // SCF
    return;
  }
#endif
  
  //==============================================================================
  // EDM7791-06D
#if(ENABLE_EMD779106D)  
  display_data[ACC_SL]  &= ~(u8)ACC_SL_BIT;
  display_data[ACC_SCF] &= ~(u8)ACC_SCF_BIT;
  display_data[ACC_N]   &= ~(u8)ACC_N_BIT;
  display_data[ACC_M3]  &= ~(u8)ACC_M3_BIT;
  
  if(FRUnit == (u8)NM3)
  {
     display_data[ACC_M3]  |= (u8)ACC_M3_BIT;   // NM3
     if(language == ENGLISH) display_data[ACC_N] |=  (u8)ACC_N_BIT;
     else                    display_data[ACC_N] &= ~(u8)ACC_N_BIT;
  }
  else if(FRUnit == (u8)SL)  display_data[ACC_SL]  |= (u8)ACC_SL_BIT;   // SL
  else if(FRUnit == (u8)SCF) display_data[ACC_SCF] |= (u8)ACC_SCF_BIT;  // SCF
  
#endif
}

/******************************************************************************/
void FlowrateDisplay(u16 FRUnit)
{
  // display flowrate
  // flowrate 最高位
  
  u32 I, K=0, J=0;  
  
  ConvertHEXToBCDArray(displayUpdate, &Dis1[0], 7, HIGH_FIRST);
  Dis1[11] = 0;
  
  display_data[FLOW_1] &= (u8)BIT3;
  for(I = FLOW_4, J=0, K = FLOW_4; I < FLOW_10; I++, J++)
  {
    display_data[I] &= (u8)BIT3;
    if((Dis1[J] == 0) && (K < FLOW_7))
    {
      display_data[I] |= CodeFlowRate[WORD_NULL]; 
      K++;
    }
    else
    {
      K = FLOW_11;
      display_data[I] |= CodeFlowRate[Dis1[J]]; 
    }
  }
  
  display_data[FLOW_1] &= (u8)BIT3;
  display_data[I] |= CodeFlowRate[WORD_NULL]; 
  display_data[FLOW_2] &= (u8)BIT3;
  display_data[I] |= CodeFlowRate[WORD_NULL]; 
  display_data[FLOW_3] &= (u8)BIT3;
  display_data[I] |= CodeFlowRate[WORD_NULL]; 
  
  display_data[FLOW_10] &= (u8)BIT3;
  display_data[I] |= CodeFlowRate[WORD_NULL]; 
  display_data[FLOW_11] &= (u8)BIT3;
  display_data[I] |= CodeFlowRate[WORD_NULL]; 
  
  //point
  display_data[FLOW_POINT] |= (u8)FLOW_POINT_BIT; 
  //language
  display_data[FLOW_ENG] |=  (u8)FLOW_ENG_BIT;
  display_data[FLOW_CHN] |=  (u8)FLOW_CHN_BIT;
  if(language == ENGLISH) display_data[FLOW_CHN] &= ~(u8)FLOW_CHN_BIT;
  else if(language == CHINESE) display_data[FLOW_ENG] &= ~(u8)FLOW_ENG_BIT;
  
  // flow unit
  //==============================================================================
  // EDM7791-03D
#if(ENABLE_EMD779103D)   
  if(SysLcd == EDM779103D)
  {
    display_data[E3D_FLOW_SLPM] &= ~(u8)E3D_FLOW_SLPM_BIT;
    display_data[E3D_FLOW_SCFM] &= ~(u8)E3D_FLOW_SCFM_BIT;
    display_data[E3D_FLOW_NM3]  &= ~(u8)E3D_FLOW_NM3_BIT;
    
    if(FRUnit == NCMH)      display_data[E3D_FLOW_NM3]  |= (u8)E3D_FLOW_NM3_BIT;    //  NM3
    else if(FRUnit == SLPM) display_data[E3D_FLOW_SLPM] |= (u8)E3D_FLOW_SLPM_BIT;   //  SL
    else if(FRUnit == SCFM) display_data[E3D_FLOW_SCFM] |= (u8)E3D_FLOW_SCFM_BIT;   //  SCF
    return;
  }
#endif
  
  // flow unit
  //==============================================================================
  // EDM7791-06D
#if(ENABLE_EMD779106D)   
  display_data[FLOW_SLPM] &= ~(u8)FLOW_SLPM_BIT;
  display_data[FLOW_SCFM] &= ~(u8)FLOW_SCFM_BIT;
  display_data[FLOW_N]    &= ~(u8)FLOW_N_BIT;
  display_data[FLOW_M3]   &= ~(u8)FLOW_M3_BIT;
  
  if(FRUnit == NCMH)      
  {
     display_data[FLOW_M3]   |= (u8)FLOW_M3_BIT;    //  NM3
     if(language == ENGLISH) display_data[FLOW_N] |=  (u8)FLOW_N_BIT;
     else                    display_data[FLOW_N] &= ~(u8)FLOW_N_BIT;
  }
  else if(FRUnit == SLPM) display_data[FLOW_SLPM] |= (u8)FLOW_SLPM_BIT;   //  SL
  else if(FRUnit == SCFM) display_data[FLOW_SCFM] |= (u8)FLOW_SCFM_BIT;   //  SCF
  
#endif  
}

/******************************************************************************/
void ErrorDisplay(u16 error) //error= ---xxxxx :e5 e4 e3 e2 e1
{
  display_data[ERR_1] &= ~(u8)ERR_1_BIT;
  display_data[ERR_2] &= ~(u8)ERR_2_BIT;
  display_data[ERR_3] &= ~(u8)ERR_3_BIT;
  display_data[ERR_4] &= ~(u8)ERR_4_BIT;
  display_data[ERR_5] &= ~(u8)ERR_5_BIT;
  
  //E1
  if ((error & SENSOR_ERROR) == SENSOR_ERROR )       display_data[ERR_1] |= (u8)ERR_1_BIT;
  //E2
  if ((error & POLLUTION_ALARM) == POLLUTION_ALARM ) display_data[ERR_2] |= (u8)ERR_2_BIT;
  //E4
  if ((error & FR_ALARM) == FR_ALARM )               display_data[ERR_4] |= (u8)ERR_4_BIT;
  //E5
  if ((error & BATTERY_ALARM) == BATTERY_ALARM )     display_data[ERR_5] |= (u8)ERR_5_BIT;
}

/******************************************************************************/
void HardWareAlarmInfo(u16 error)
{    
  if ((error & HARD_ALARM) != HARD_ALARM) return;
  display_data[ERR_3] |= (u8)ERR_3_BIT;
  
  display_data[PRESS_2] = CodeTemperature[WORD_E]; 
  display_data[PRESS_3] = CodeTemperature[3]; 
  error >>= 8;     
  display_data[PRESS_5] = CodeTemperature[error&0x0f]; 
  error >>= 4; 
  display_data[PRESS_4] = CodeTemperature[error]; 
  display_data[PRESS_POINT] |= PRESS_POINT_BIT;
}

/******************************************************************************/
void ClearACCDisplay(void)
{
  // display acc flowrate
  //ACC 最高位
  u16 I;
  for(I=ACC_1; I<=ACC_12; I++) display_data[I] &= (u8)BIT0;
  
  display_data[ACC_POINT] &= ~ (u8)ACC_POINT_BIT;   
  
  display_data[ACC_SL]  &= ~(u8)ACC_SL_BIT;
  display_data[ACC_SCF] &= ~(u8)ACC_SCF_BIT;
  display_data[ACC_M3]  &= ~(u8)ACC_M3_BIT;
}

/******************************************************************************/
void SetFlowDisplayToZero(void)
{
  u32 I;
  
  for(I=FLOW_1; I<=FLOW_11; I++) display_data[I] &= (u8)BIT3;
  display_data[FLOW_11] |= CodeFlowRate[0]; 
  display_data[6]  = 0;
  
  //language
  display_data[FLOW_ENG] |=  (u8)FLOW_ENG_BIT;
  display_data[FLOW_CHN] |=  (u8)FLOW_CHN_BIT;
  if(language == ENGLISH)      display_data[FLOW_CHN] &= ~(u8)FLOW_CHN_BIT;
  else if(language == CHINESE) display_data[FLOW_ENG] &= ~(u8)FLOW_ENG_BIT;
  
  // flow unit
  //==============================================================================
  // EDM7791-03D
#if(ENABLE_EMD779103D)   
  display_data[E3D_FLOW_SLPM] &= ~(u8)E3D_FLOW_SLPM_BIT;
  display_data[E3D_FLOW_SCFM] &= ~(u8)E3D_FLOW_SCFM_BIT;
  display_data[E3D_FLOW_NM3]  &= ~(u8)E3D_FLOW_NM3_BIT;
  
  if(flowDisUnit == NM3) display_data[E3D_FLOW_NM3]  |= (u8)E3D_FLOW_NM3_BIT;    //  NM3
  else if(flowDisUnit == SL)  display_data[E3D_FLOW_SLPM] |= (u8)E3D_FLOW_SLPM_BIT;   //  SL
  else if(flowDisUnit == SCF) display_data[E3D_FLOW_SCFM] |= (u8)E3D_FLOW_SCFM_BIT;   //  SCF
  //else                     display_data[E3D_FLOW_NM3]  |= (u8)E3D_FLOW_NM3_BIT;
#endif
  
  // flow unit
  //==============================================================================
  // EDM7791-06D
#if(ENABLE_EMD779106D)   
  display_data[FLOW_SLPM] &= ~(u8)FLOW_SLPM_BIT;
  display_data[FLOW_SCFM] &= ~(u8)FLOW_SCFM_BIT;
  display_data[FLOW_N]    &= ~(u8)FLOW_N_BIT;
  display_data[FLOW_M3]   &= ~(u8)FLOW_M3_BIT;
  
  if(flowDisUnit == NM3)      
  {
     display_data[FLOW_M3]   |= (u8)FLOW_M3_BIT;    //  NM3
     if(language == ENGLISH) display_data[FLOW_N] |=  (u8)FLOW_N_BIT;
     else                    display_data[FLOW_N] &= ~(u8)FLOW_N_BIT;
  }
  else if(flowDisUnit == SL)  display_data[FLOW_SLPM] |= (u8)FLOW_SLPM_BIT;   //  SL
  else if(flowDisUnit == SCF) display_data[FLOW_SCFM] |= (u8)FLOW_SCFM_BIT;   //  SCF

#endif
}

//******************************************************************************
void ClearFlowRateDisplay(void)
{
   // display acc flowrate
   //ACC 最高位
   u32 I;
   
   for(I=FLOW_1; I<=FLOW_11; I++) display_data[I] &= (u8)BIT0;
   
   display_data[ACC_POINT] &= ~ (u8)ACC_POINT_BIT;   

   display_data[ACC_SL]  &= ~(u8)ACC_SL_BIT;
   display_data[ACC_SCF] &= ~(u8)ACC_SCF_BIT;
   display_data[ACC_M3]  &= ~(u8)ACC_M3_BIT;
}

//******************************************************************************
void ClearErrorDisplay(u16 error)  
{
//   display_data[ERR_1] &= ~(u8)ERR_1_BIT;
//   display_data[ERR_2] &= ~(u8)ERR_2_BIT;
//   display_data[ERR_3] &= ~(u8)ERR_3_BIT;
//   display_data[ERR_4] &= ~(u8)ERR_4_BIT;
//   display_data[ERR_5] &= ~(u8)ERR_5_BIT;
//
//   if((error & FR_ERROR_ALARM) != 0)            ClearFlowRateDisplay();
//   if((error & SENSOR_ERROR) == SENSOR_ERROR)   ClearACCDisplay();
//   
////  if ((error & SENSOR_ERROR) == SENSOR_ERROR ) 
////  {
////    display_data[ACC_1] = CodeACC[WORD_E];
////    display_data[ACC_2] = CodeACC[WORD_R];
////    display_data[ACC_3] = CodeACC[WORD_R];
////    display_data[ACC_4] = CodeACC[WORD_LINE];
////    display_data[ACC_5] = CodeACC[WORD_S];
////    display_data[ACC_6] = CodeACC[WORD_NULL]; 
////    display_data[ACC_7] = CodeACC[WORD_NULL];             
////    display_data[ACC_8] = CodeACC[WORD_NULL];  
////  }
////
////  if(((error & FR_ALARM) == FR_ALARM ) || ((error & POLLUTION_ALARM) == POLLUTION_ALARM))
////  {
////     display_data[FLOW_1] = CodeFlowRate[WORD_NULL]; 
////     display_data[FLOW_2] = CodeFlowRate[WORD_NULL]; 
////     display_data[FLOW_3] = CodeFlowRate[WORD_NULL]; 
////     display_data[FLOW_4] = CodeFlowRate[WORD_NULL]; 
////  }
//  
   display_data[ERR_1] &= ~(u8)ERR_1_BIT;
   display_data[ERR_2] &= ~(u8)ERR_2_BIT;
   display_data[ERR_3] &= ~(u8)ERR_3_BIT;
   display_data[ERR_4] &= ~(u8)ERR_4_BIT;
   display_data[ERR_5] &= ~(u8)ERR_5_BIT;

// if((error & FR_ERROR_ALARM) != 0)            ClearFlowRateDisplay();
// if((error & SENSOR_ERROR) == SENSOR_ERROR)   ClearACCDisplay();
   ClearACCDisplay();
   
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
void DisplayOperateError(void)
{
  DisplayAll(CLEAR_DISPLAY);
  
  display_data[ACC_1] = CodeFlowRate[WORD_E]; 
  display_data[ACC_2] = CodeFlowRate[WORD_R]; 
  display_data[ACC_3] = CodeFlowRate[WORD_R]; 
  display_data[ACC_4] = CodeFlowRate[WORD_O]; 
  display_data[ACC_5] = CodeFlowRate[WORD_R]; 
  
  LcdWriteDisplay();
}

/******************************************************************************/
void DebugDisplay(void)  
{
  display_data[PRESS_1] = 0;
  display_data[PRESS_2] = 0;
  display_data[PRESS_3] = CodeTemperature[WORD_D];
  display_data[PRESS_4] = CodeTemperature[WORD_B];
  display_data[PRESS_5] = CodeTemperature[WORD_G];
}

/******************************************************************************/
void CalibrationDisplay(void)  
{
  display_data[PRESS_1] = 0;
  display_data[PRESS_2] = 0;
  display_data[PRESS_3] = CodeTemperature[WORD_C];
  display_data[PRESS_4] = CodeTemperature[WORD_A];
  display_data[PRESS_5] = CodeTemperature[WORD_L];
}

/******************************************************************************/
void GasChangeDisplay(void)  
{
  display_data[PRESS_1] = 0;
  display_data[PRESS_2] = 0;
  display_data[PRESS_3] = CodeTemperature[WORD_G];
  display_data[PRESS_4] = CodeTemperature[WORD_A];
  display_data[PRESS_5] = CodeTemperature[WORD_S];
}

/******************************************************************************/
void CommAddrDisplay(u16 tmpD)
{   
  ConvertHEXToBCDArray(tmpD, &Dis1[0], 3, LOW_FIRST);
  
  display_data[PRESS_1] = CodeTemperature[Dis1[2]];
  display_data[PRESS_2] = CodeTemperature[Dis1[1]];
  display_data[PRESS_3] = CodeTemperature[Dis1[0]]; 
  display_data[PRESS_4] = 0;             
  display_data[PRESS_5] = 0;   
  
  display_data[PRESS_6] = 0;
  display_data[PRESS_POINT] &= ~PRESS_POINT_BIT;
  display_data[PRESS_FLAG]  &= ~PRESS_FLAG_BIT;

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
  display_data[FLOW_7]  = CodeFlowRate[WORD_V]; 
  display_data[FLOW_7] |= FLOW_POINT_BIT;
  display_data[FLOW_8]  = CodeFlowRate[softVersion>>12]; 
  display_data[FLOW_9]  = CodeFlowRate[(softVersion>>8)&0x000f]; 
  display_data[FLOW_10] = CodeFlowRate[(softVersion>>4)&0x000f]; 
  display_data[FLOW_11] = CodeFlowRate[softVersion&0x000f]; 
  LcdWriteDisplay();
}

/******************************************************************************/
void DisplyaLcdOldVersion(void)
{
  SetDisplayArray(0);
  
  display_data[ACC_1] = CodeACC[WORD_L];
  display_data[ACC_2] = CodeACC[WORD_C];
  display_data[ACC_3] = CodeACC[WORD_D];
  
  display_data[ACC_6] = CodeACC[WORD_V]; 
  display_data[ACC_7] = CodeACC[WORD_E];             
  display_data[ACC_8] = CodeACC[WORD_R];  
  
  display_data[ACC_9]  = CodeACC[WORD_0]; 
  display_data[ACC_10] = CodeACC[WORD_0];          
  
  display_data[ACC_POINT] |= (u8)ACC_POINT_BIT; 
  LcdWriteDisplay();
}

/******************************************************************************/
void DisplyaLcdNewVersion(void)
{
  SetDisplayArray(0);
  
  display_data[ACC_1] = CodeACC[WORD_L];
  display_data[ACC_2] = CodeACC[WORD_C];
  display_data[ACC_3] = CodeACC[WORD_D];
  
  display_data[ACC_6] = CodeACC[WORD_V]; 
  display_data[ACC_7] = CodeACC[WORD_E];             
  display_data[ACC_8] = CodeACC[WORD_R];  
  
  display_data[ACC_9]  = CodeACC[WORD_0]; 
  display_data[ACC_10] = CodeACC[WORD_1];          
  
  display_data[ACC_POINT] |= (u8)ACC_POINT_BIT; 
  
  LcdWriteDisplay();
}

/* ENABLE_USE_EDM7791 define endif--------------------------------------------------*/
#endif
