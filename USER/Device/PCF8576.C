#include "../User/Main/HeaderFileList.h"
#include "../User/Device/PCF8576.h"

/* ENABLE_USE_PCF8576 define start--------------------------------------------------*/
#if(ENABLE_USE_PCF8576)
/* --------------------------------------------------------------------------------*/

//******************************************************************************
void LcdModeInit(void)                                                          //deviceAddr=0or1
{
  u16 I;

  I2C_Init();
  
  I2C_Start();
  I2C_Write( PCF8576 | PCF8576_WRITE );                                         //选择器件型号并标志为写操作
  I2C_Write( COM_CONTINUE | PCF8576_ADDR );                                     //选择器件地址
  I2C_Write( COM_CONTINUE | MODESET | MUX_1_4 | BIAS_1_3 | LCD_ENABLED | NORMAL_MODE);  //设置器件
  I2C_Write( LAST_COMMAND | BLINK | BLINK_OFF | NORMAL_BLINK);    
  I2C_Stop();                                                                   //iic停止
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
  u8 I, temp0, temp1;

  I2C_Start();
  I2C_Write( PCF8576 | PCF8576_WRITE );                                         //选择pcf8676并标记为写操作
  I2C_Write( COM_CONTINUE | PCF8576_ADDR );                                     //选择器件地址
//---------------                         
  I2C_Write( COM_CONTINUE | MODESET | MUX_1_4 | BIAS_1_3 | LCD_ENABLED | NORMAL_MODE);  //设置器件
  I2C_Write( COM_CONTINUE | BLINK | BLINK_OFF | NORMAL_BLINK);    
//--------------- 
  I2C_Write( LAST_COMMAND | LOAD_DATA_POIT );                                   //ram0开始，这是最后一个命令，所以第一位C=0
  
  for(I=0; I<20; I++)
  {
     temp0   = display0_data[I]<<4;
     temp1   = display0_data[I + 1];
     temp1 >>= 4;
     temp0  |= temp1;
     I2C_Write(temp0);
  }
  I2C_Stop();
}

//******************************************************************************
void ClearDisplay(void)
{
  u8 I;

  I2C_Start();
  I2C_Write( PCF8576 | PCF8576_WRITE );                                         //选择pcf8676并标记为写操作
  I2C_Write( COM_CONTINUE | PCF8576_ADDR );  
  I2C_Write( LAST_COMMAND | LOAD_DATA_POIT );                                   //ram0开始，这是最后一个命令，所以第一位C=0
  for(I=0; I<22; I++) I2C_Write(0);
  I2C_Stop();
}   

//******************************************************************************
void AllDisplay(void)
{
  u8 I;

  I2C_Start();
  I2C_Write( PCF8576 | PCF8576_WRITE );  
  I2C_Write( COM_CONTINUE | PCF8576_ADDR );   
  I2C_Write( LAST_COMMAND | LOAD_DATA_POIT );   
  for(I=0; I<22; I++) I2C_Write(0xff);
  I2C_Stop();
}   
   
	 
/* ENABLE_USE_PCF8576 define endif--------------------------------------------------*/
#endif
