/****************************************************************************
** hy3106.c
**
** Copyright (c) Siargo Ltd. 2020
** All Rights Reserved.
**
** BY HYY
**
** 实现HY3106的初始化和ADC内码采集的操作
**
**
** 文件历史
** 2020-04-27 韩堉元创建
** 2020-04-19 改为标准库
*****************************************************************************/

/* Includes ----------------------------------------------------------------*/
#include "../User/Main/HeaderFileList.h"
#include "../User/Device/HY3106.h"

/* ENABLE_USE_HY3106 define start--------------------------------------------------*/
#if(ENABLE_USE_HY3106)
/* --------------------------------------------------------------------------------*/

/* 定义变量 ----------------------------------------------------------------*/ 
u8 hy3106_read_mod = ADC_NCR_DISABLE;

/* 函数定义 ----------------------------------------------------------------*/

/* --------------------------- 用户代码 ------------------------------------*/
//void EnableExtADC(void)
//{
//  HAL_GPIO_WritePin(ADC_CS_GPIO_Port, ADC_CS_Pin, GPIO_PIN_RESET);
//}
//
////******************************************************************************
//void DisableExtADC(void)
//{
//  HAL_GPIO_WritePin(ADC_CS_GPIO_Port, ADC_CS_Pin, GPIO_PIN_SET);
//}

//******************************************************************************
void ConfigExtADCChannel(u8 AdcCHN)
{
  // 写系统配置寄存器
  // 使用外部振荡源，使能内部2.4V的LDO电压调整器
  // 选择AINP1、AINN1差分通道
  // 使能SDO上拉电阻
  
  SPIBuf.Byte[0] = HY3106_WRITE + REG_ADDR_SYS;
  SPIBuf.Byte[1] = SYS_LDO_24V + SYS_ENLDO + SYS_REFOS + SYS_INOSC + AdcCHN; //SYS_SDOH
  SPIWriteMultiData(&SPIBuf.Byte[0], 2);
  //SPIWriteData(SPIBuf.Byte[0]);   
  //SPIWriteData(SPIBuf.Byte[1]);  
}

//******************************************************************************
void ExtADCInit(void)
{  
  GPIO_InitStruct.Pin   = ADC_CS_Pin;
  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull  = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(ADC_CS_GPIO_Port, &GPIO_InitStruct);
  
  DisableExtADC();
  __NOP();
  EnableExtADC();
  ConfigExtADCChannel(CTYPE_CHN);

  // 写ADC控制寄存器
  // 使用4×32=256倍增益，数据输出率为2560Hz，使能参考缓冲区
  SPIBuf.Byte[0] = HY3106_WRITE + REG_ADDR_ADC;
    
  if(workState.EnableD9V2) SPIBuf.Word[1] = ADC_ADGN_1 + ADC_PGA_16 + ADC_OSR_2560 + ADC_ADCEN;  
  else                     SPIBuf.Word[1] = ADC_ADGN_4 + ADC_PGA_32 + ADC_OSR_2560 + ADC_ADCEN; 
  
#ifndef ENABLE_ADC_HALF_VREF 
#pragma message("**[undefined]** ENABLE_ADC_HALF_VREF")
#elif(ENABLE_ADC_HALF_VREF)
  SPIBuf.Word[1] |= ADC_FRB_HALF_SCALE;
#endif
  
#ifndef ENABLE_ADC_INX_CROSS 
#pragma message("**[undefined]** ENABLE_ADC_INX_CROSS")
#elif(ENABLE_ADC_INX_CROSS)
  SPIBuf.Word[1] |= ADC_INX_CROSS;
#endif

  SPIBuf.Byte[1] = SPIBuf.Byte[3];
  //SPIWriteData(SPIBuf.Byte[0]);
  //SPIWriteData(SPIBuf.Byte[1]);
  //SPIWriteData(SPIBuf.Byte[2]);  
  SPIWriteMultiData(&SPIBuf.Byte[0], 3);
  
  DisableExtADC();
}

//******************************************************************************
void DisableContinuousReadMode(void)
{
//  HY3106_SPI_NSS_DISABLE();
//  HY3106_SPI_NSS_ENABLE();
//  hy3106_read_mod = ADC_NCR_DISABLE;
}

//******************************************************************************
u8 EndableContinuousReadMode(u8 channel)
{
//  HY3106_continuous_read_disable();
//  
//  u8 tmp_write_buf[] = {
//    HY3106_READ + channel + HY3106_NCR
//  };
//  u8 tmp_read_buf[10];
//  
//  if(HY3106_DATA_WRITE_READ(tmp_write_buf, tmp_read_buf, sizeof(tmp_write_buf)) != HAL_OK)
//    return ERR_TIMEOUT;
//  hy3106_read_mod = ADC_NCR_ENABLE;
//  return ERR_OK;
  return 0;
}

//******************************************************************************
/* 获取ADC的数据16bit */
u16 ReadExtADCData(u8 channel)
{
  EnableExtADC();
  
  SPIBuf.Byte[0] = HY3106_READ + channel;
  SPIReadMultiData(&SPIBuf.Byte[0], &SPIBuf.Byte[0], 4);
  SPIBuf.Byte[0]  = SPIBuf.Byte[2];  
  DisableExtADC();
  
#if(ENABLE_ADC_RESULT_SWAP)
  SPIBuf.Word[0] = 0x8000 - SPIBuf.Word[0];
#else
  SPIBuf.Word[0] += 0x8000;
#endif
  
  return SPIBuf.Word[0]; 
}

//******************************************************************************
void ExtADCLowPower(void)
{
  EnableExtADC();
	
  SPIBuf.Byte[0] = HY3106_WRITE + REG_ADDR_SYS;
  SPIBuf.Byte[1] = 0;
  SPIBuf.Byte[2] = 0;
  SPIWriteMultiData(&SPIBuf.Byte[0], 2);
    
  SPIBuf.Byte[0] = HY3106_WRITE + REG_ADDR_ADC; 
  SPIWriteMultiData(&SPIBuf.Byte[0], 3);

  DisableExtADC();
}

/* ENABLE_USE_HY3106 define endif--------------------------------------------------*/
#endif
