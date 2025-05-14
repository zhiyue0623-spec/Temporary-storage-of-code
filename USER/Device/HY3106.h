/****************************************************************************
** hy3106.h
**
** Copyright (c) Siargo Ltd. 2020
** All Rights Reserved.
**
** BY HYY
**
** hy3106.c的宏定义和声明
**
**
** 文件历史
** 2020-04-27 韩堉元创建
*****************************************************************************/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __HY3106_H__
#define __HY3106_H__

#ifdef __cplusplus
 extern "C" {
#endif

/* ENABLE_USE_HY3106 define start -------------------------------------------------*/
#ifndef ENABLE_USE_HY3106
#define ENABLE_USE_HY3106      0
#endif
#if(ENABLE_USE_HY3106)
/* ---------------------------------------------------------------------------------*/
   
/* Includes ------------------------------------------------------------------*/


/* 宏定义 ----------------------------------------------------------------*/ 

#define HY3106_WRITE                   0x00                // Write command
#define HY3106_READ                    0x80                // Read command
#define HY3106_NCR                     0x08                // No Command for Read

#define REG_ADDR_SYS                   0x00                // 8位，系统配置寄存器
#define REG_ADDR_ADC                   0x10                // 16位，ADC控制寄存器
#define REG_ADDR_ADO0                  0x20                // 24位，ADC通道1测量数据
#define REG_ADDR_ADO1                  0X40                // 24位，ADC通道2测量数据
#define REG_ADDR_TSO                   0x60                // 16位，温度传感器测量数据

// System configuration control register (8 bit)
#define SYS_INOSC                      0x80                // Select internal oscillator
#define SYS_LDO_33V                    0x00                // LDO output voltage: 3.3V
#define SYS_LDO_30V                    0x20                // LDO output voltage: 3.0V
#define SYS_LDO_27V                    0x40                // LDO output voltage: 2.7V
#define SYS_LDO_24V                    0x60                // LDO output voltage: 2.4V
#define SYS_ENLDO                      0x10                // Enable LDO control
#define SYS_REFOS                      0x08                // Enable reference voltage
#define SYS_SDOH                       0x04                // Enable SDO Pull High
#define SYS_CH_VIN1                    0x00                // ADC channel input: Vinp1 - Vinn1
#define SYS_CH_VIN2                    0x02                // ADC channel input: Vinp2 - Vinn2
#define SYS_TS                         0x01                // Enable measure temperature sensor
   
//******************************************************************************
// ADC configuration control register (16 bit)
// DC offset input voltage selection (VREF = REFP - REFN)
#define ADC_DCSET_P_0_8_VREF          0x0000                // 0 VREF
#define ADC_DCSET_P_1_8_VREF          0x1000                // +1/8 VREF
#define ADC_DCSET_P_2_8_VREF          0x2000                // +2/8 VREF
#define ADC_DCSET_P_3_8_VREF          0x3000                // +3/8 VREF
#define ADC_DCSET_P_4_8_VREF          0x4000                // +4/8 VREF
#define ADC_DCSET_P_5_8_VREF          0x5000                // +5/8 VREF
#define ADC_DCSET_P_6_8_VREF          0x6000                // +6/8 VREF
#define ADC_DCSET_P_7_8_VREF          0x7000                // +7/8 VREF
#define ADC_DCSET_N_0_8_VREF          0x8000                // 0 VREF
#define ADC_DCSET_N_1_8_VREF          0x9000                // -1/8 VREF
#define ADC_DCSET_N_2_8_VREF          0xA000                // -2/8 VREF
#define ADC_DCSET_N_3_8_VREF          0xB000                // -3/8 VREF
#define ADC_DCSET_N_4_8_VREF          0xC000                // -4/8 VREF
#define ADC_DCSET_N_5_8_VREF          0xD000                // -5/8 VREF
#define ADC_DCSET_N_6_8_VREF          0xE000                // -6/8 VREF
#define ADC_DCSET_N_7_8_VREF          0xF000                // -7/8 VREF
// Input voltage multiplexer
#define ADC_INX_NORMAL                0x0000                // Input no change
#define ADC_INX_VINN                  0x0400                // Both of ADC input connect to VINN
#define ADC_INX_VINP                  0x0800                // Both of ADC input connect to VINP
#define ADC_INX_CROSS                 0x0C00                // Input switch connection
// Input signal gain for modulator
#define ADC_ADGN_1                    0x0000
#define ADC_ADGN_2                    0x0100
#define ADC_ADGN_3                    0x0200
#define ADC_ADGN_4                    0x0300

// Input signal gain for modulator
#define ADC_PGA_1                     0x0000                // PGA Disable
#define ADC_PGA_8                     0x0020                // PGA Gain = 8
#define ADC_PGA_RES1                  0x0040                // Reserved
#define ADC_PGA_16                    0x0060                // PGA Gain = 16
#define ADC_PGA_RES2                  0x0080                // Reserved
#define ADC_PGA_24                    0x00A0                // PGA Gain = 24
#define ADC_PGA_RES3                  0x00C0                // Reserved
#define ADC_PGA_32                    0x00E0                // PGA Gain = 32
// Full reference range select
#define ADC_FRB_HALF_SCALE            0x0010                // 1/2 reference range input
// ADC output rate select
#define ADC_OSR_10                    0x0000
#define ADC_OSR_80                    0x0004
#define ADC_OSR_640                   0x0008
#define ADC_OSR_2560                  0x000C
// Enable reference buffer
#define ADC_ENRB                      0x0002
// ADC control
#define ADC_ADCEN                     0x0001


#define ADC_NCR_DISABLE 	      0
#define ADC_NCR_ENABLE 		      1
   
#define READ_CTYPE                    REG_ADDR_ADO0
#define CTYPE_CHN                     SYS_CH_VIN1  
/* 变量声明 ----------------------------------------------------------------*/ 

#define EnableExtADC()     HAL_GPIO_WritePin(ADC_CS_GPIO_Port, ADC_CS_Pin, GPIO_PIN_RESET)
#define DisableExtADC()    HAL_GPIO_WritePin(ADC_CS_GPIO_Port, ADC_CS_Pin, GPIO_PIN_SET)

   
/* 函数声明 ----------------------------------------------------------------*/ 
//void EnableExtADC(void);
//void DisableExtADC(void);
void ConfigExtADCChannel(u8 AdcCHN);
void ExtADCInit(void);
void DisableContinuousReadMode(void);
u8 EndableContinuousReadMode(u8 channel);
u16 ReadExtADCData(u8 channel);
void ExtADCLowPower(void);

 /* --------------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_HY3106 define endif------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* __HY3106_H__ */
