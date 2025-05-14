/****************************************************************************
** LHA7928.c
**
** Copyright (c) Siargo Ltd. 2020
** All Rights Reserved.
*****************************************************************************/

/* Includes ----------------------------------------------------------------*/
#include "../User/Main/HeaderFileList.h"
#include "../User/Device/LHA7928.h"

/* ENABLE_USE_LHA7928 define start------------------------------------------*/
#if(ENABLE_USE_LHA7928)
/* -------------------------------------------------------------------------*/


/* 定义变量 ----------------------------------------------------------------*/ 
__LH7928_DATA_HandleTypeDef LHA7928_cul;	 
__LH7928_CONFIG_TypeDef readConfig;

/* 函数定义 ----------------------------------------------------------------*/
/* --------------------------- 用户代码 ------------------------------------*/	

/******************************************************************************/
uint32_t LHA7928_Read_Reg(u16 addr)
{
  LHA7928_cul.txdata[0] = 0x00;
  LHA7928_cul.txdata[1] = 0x81;
  LHA7928_cul.txdata[2] = 0x06;
  SPI_Transmit(LHA7928_cul.txdata, 3);  

  LHA7928_cul.txdata[0] = 0x00;
  LHA7928_cul.txdata[1] = addr>>8;
  LHA7928_cul.txdata[2] = addr & 0xFF;
  SPI_Transmit(LHA7928_cul.txdata, 3);  
	
  SPI_Receive(LHA7928_cul.rxdata, 3);

  return LHA7928_cul.rxdata[1]<<8 | LHA7928_cul.rxdata[2];
}

/******************************************************************************/
void LHA7928_Write_Reg(u16 addr, u16 data)
{
  LHA7928_cul.txdata[0] = 0x00;
  LHA7928_cul.txdata[1] = 0x81;
  LHA7928_cul.txdata[2] = 0x00;
  SPI_Transmit(LHA7928_cul.txdata, 3);   
  
  LHA7928_cul.txdata[0] = 0x00;
  LHA7928_cul.txdata[1] = addr>>8;
  LHA7928_cul.txdata[2] = addr & 0xFF;
  SPI_Transmit(LHA7928_cul.txdata, 3);   

  LHA7928_cul.txdata[0] = 0x00;
  LHA7928_cul.txdata[1] = data>>8;
  LHA7928_cul.txdata[2] = data & 0xFF;
  SPI_Transmit(LHA7928_cul.txdata, 3);  
}

/******************************************************************************/
// 复位IC
void LHA7928_Reset(void)
{
  LHA7928_Write_Reg(0x12, 0xACCA);
  LHA7928_Write_Reg(0x14, 0x02);
}

/******************************************************************************/
void LHA7928_Process(void)
{
  LHA7928_Write_Reg(0x12, 0xACCA);
}

/******************************************************************************/
// 选用外部参考/或内部参考
// EXT_VREF= 0x40
void LHA7928_Vref(u16 selVref)
{
  u16 rdval;
  
  // LHA7928_Process();
  rdval = LHA7928_Read_Reg(0x14);
  
  selVref &=  SEL_EXT_VREF;
  rdval   &= ~SEL_EXT_VREF;
  rdval   |=  selVref;
  LHA7928_Write_Reg(0x14, rdval);
}

/******************************************************************************/
void LHA7928_High_Rate(void)
{
   u16 rdval;

   //enable clk for trim block   
   rdval = LHA7928_Read_Reg(0x13);
   LHA7928_Write_Reg(0x13, rdval | 0x0020);
   
   //读 0x09 寄存器, 第 9 位写 1
   rdval = LHA7928_Read_Reg(0x09);	     				
   LHA7928_Write_Reg(0x09, rdval | 0x0200);  	
			
   //full_DR = 1
   rdval = LHA7928_Read_Reg(0x05);
   LHA7928_Write_Reg(0x05, rdval | 0x40);     
}

/******************************************************************************/
/* 初始化LHA7928*/
void LHA7928_Setup(void)
{
  LHA7928_cul.txdata[0] = 0;
  LHA7928_cul.txdata[1] = LHA7928_cul.config.byte[1];
  LHA7928_cul.txdata[2] = LHA7928_cul.config.byte[0]; 
  
  LHA7928_cul.txdata[3] = 0;
  LHA7928_cul.txdata[4] = LHA7928_cul.config.byte[1];
  LHA7928_cul.txdata[5] = LHA7928_cul.config.byte[0];  
	
  SPI_TransmitReceive(&LHA7928_cul.txdata[0], &LHA7928_cul.rxdata[0], 6); 
}

/******************************************************************************/
/* 初始化LHA7928*/
void LHA7928_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
  GPIO_InitStruct.Pin = ADC_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(ADC_CS_GPIO_Port, &GPIO_InitStruct);
  HAL_GPIO_WritePin(ADC_CS_GPIO_Port,ADC_CS_Pin,GPIO_PIN_SET); 
    
  GPIO_InitStruct.Pin = ADC_CSB_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(ADC_CSB_GPIO_Port, &GPIO_InitStruct);
  HAL_GPIO_WritePin(ADC_CSB_GPIO_Port,ADC_CSB_Pin,GPIO_PIN_SET); 
  
	/*LYY:2025/4/1	注释掉*/
  // ADC 1 Init
  // Unlock 
//  LHA7928_Write_Reg(0x12, 0xACCA);  
//  // Select external Vref
//  LHA7928_Vref(SEL_EXT_VREF);
  
  // 选择更高的数据输出率
  LHA7928_cul.config.word = 0;
  LHA7928_cul.config.Bit.OS   = OS_NONE;  
  LHA7928_cul.config.Bit.MUX  = AIN3_GND;  
  LHA7928_cul.config.Bit.PGA  = FSR_2048; 
  LHA7928_cul.config.Bit.MODE = FULL_POWER;//连续转换
  LHA7928_cul.config.Bit.DR   = DR_1000SPS;
  LHA7928_cul.config.Bit.PULLUP = 1;
  LHA7928_cul.config.Bit.NOP = UPDATE_CONFIG;
	
  LHA7928_Setup();	//进行配置
  LHA7928_cul.config.Bit.NOP = 0;		//只配置一次，后续只读adc值
}

/******************************************************************************/
u16 LHA7928_Get_Data(void)
{
  LHA7928_cul.txdata[0] = 0;
  LHA7928_cul.txdata[1] = LHA7928_cul.config.byte[1];
  LHA7928_cul.txdata[2] = LHA7928_cul.config.byte[0];
 	
  SPI_TransmitReceive(&LHA7928_cul.txdata[0], &LHA7928_cul.rxdata[0], 6); 
  LHA7928_cul.result.Byte[3]  = LHA7928_cul.rxdata[0];
  LHA7928_cul.result.Byte[2]  = LHA7928_cul.rxdata[1];
  LHA7928_cul.result.Byte[1]  = LHA7928_cul.rxdata[2];
  LHA7928_cul.result.Byte[0]  = 0;  
	//printf("%02X,%02X,%02X,%02X,%02X,%02X\n",LHA7928_cul.rxdata[0],LHA7928_cul.rxdata[1],LHA7928_cul.rxdata[2],LHA7928_cul.rxdata[3],LHA7928_cul.rxdata[4],LHA7928_cul.rxdata[5]);
  //LHA7928_cul.result.Word[1] += 0x8000;
	
  return LHA7928_cul.result.Word[1];
}

/******************************************************************************/
void LHA7928_Low_Power(void)
{
  
}



/* ENABLE_USE_LHA7928 define endif------------------------------------------*/
#endif




