/****************************************************************************
** LHA7928.h
**
** Copyright (c) Siargo Ltd. 2020
** All Rights Reserved.
**
*****************************************************************************/

#ifndef __LHA7928_H__   
#define __LHA7928_H__

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE_USE_LHA7928 define start -------------------------------------------------*/

#if(ENABLE_USE_LHA7928)
/* ---------------------------------------------------------------------------------*/

/* Includes ------------------------------------------------------------------*/

/* 定义类型 ------------------------------------------------------------------*/

/* 定义宏 --------------------------------------------------------------------*/

typedef enum{
   OS_NONE = 0u,
   OS_ONCE,
}LHA_OS_t;

typedef enum{
   AIN0_AIN1 = 0u,
   AIN0_AIN3,		
   AIN1_AIN3,		
   AIN2_AIN3,		    
   AIN0_GND,		
   AIN1_GND,		  
   AIN2_GND,		  
   AIN3_GND,		 
}LHA_MUX_t;

typedef enum{
    FSR_6144 = 0u,	// 000 = FSR 为 ±6.144V
    FSR_4096,	        // 001 = FSR 为 ±4.096V
    FSR_2048,           // 010 = FSR 为 ±2.048V（默认）
    FSR_1024,           // 011 = FSR 为 ±1.024V
    FSR_0512,           // 100 = FSR 为 ±0.512V
    FSR_0256,           // 101 = FSR 为 ±0.256V
    FSR_064 ,	        // 110 = FSR 为 ±0.064V
}LHA_PGA_t;

typedef enum{
    FULL_POWER = 0u,	
    LOW_POWER,	 
}LHA_MODE_t;

typedef enum{
    DR_6SPS = 0u,	
    DR_12SPS,
    DR_25SPS,
    DR_50SPS,
    DR_100SPS,
    DR_250SPS,
    DR_500SPS,
    DR_1000SPS,
}LHA_DR_t;

typedef enum{
    NO_UPDATE = 0u,
    UPDATE_CONFIG,
    INVALID_DATA,
}LHA_NOP_t;


//typedef struct
//{
//  u16 :               1;	
//  LHA_NOP_t   NOP:    2;	
//  u16 PULLUP:         1;	
//  u16 :               1;	
//  LHA_DR_t   DR:      3;	
//  LHA_MODE_t MODE:    1;	
//  LHA_PGA_t   PGA:    3;	
//  LHA_MUX_t   MUX:    3;	
//  LHA_OS_t    OS:     1;
//} __LH7928_STATUS_BIT_TypeDef;

typedef struct
{
  u16 :        1;	
  u16 NOP:     2;	
  u16 PULLUP:  1;	
  u16 :        1;	
  u16 DR:      3;	
  u16 MODE:    1;	
  u16 PGA:     3;	
  u16 MUX:     3;	
  u16 OS:      1;
} __LH7928_STATUS_BIT_TypeDef;

//typedef struct
//{
//  u16 OS:      1;  
//  u16 MUX:     3;	  
//  u16 PGA:     3;  
//  u16 MODE:    1;  
//  u16 DR:      3;  
//  u16 :        1;  
//  u16 PULLUP:  1;  
//  u16 NOP:     2;  
//  u16 :        1;
//} __LH7928_STATUS_BIT_TypeDef;

typedef union
{
  u16 word;
  u8  byte[2];
  __LH7928_STATUS_BIT_TypeDef  Bit;
} __LH7928_CONFIG_TypeDef;

typedef enum{
  CSB,
  CS,
	CSB_AIN0,
	CSB_AIN1,
}adcTYPE;

typedef struct
{
  u8 rxdata[6];
  u8 txdata[6];
  __LH7928_CONFIG_TypeDef config;
  TypeLong result;
	u8 Gain;
	u8 Gain1;
	u16 ConvertFlag;
	u8 channel;
} __LH7928_DATA_HandleTypeDef;

// for 内部使用
// REG
#define REG_INT_ID1    0x12
#define REG_INT_ID2    0x10  
#define REG_INT_ID3    0x11
#define REG_VREF_SEL   0x14
#define REG_DRSEL_SEL  0x09
#define REG_FULL_DR    0x05

#define ID1_UNLOCK_VALUE  0xACCA
#define ID2_UNLOCK_VALUE  0x9A9B  
#define ID3_UNLOCK_VALUE  0x3536

#define SEL_EXT_VREF       0x40
#define SEL_INT_VREF       0x00

#define SEL_FULL_DR        0x40
#define UP_4K_SPS          0x40


//
///**单次转换启动 BIT15 **/
//#define SS_NONE  			    0x00		// 无效
//#define SS_ONCE  		            BIT15		// 启动单次转换
//
///**输入多路复用器配置 BIT14-BIT12 **/
//#define MUX_AIN0_AIN1		    	   0x00		        // 000 = AINP 为 AIN0 且 AINN 为 AIN1（默认）
//#define MUX_AIN0_AIN3		    	    BIT12		// 001 = AINP 为 AIN0 且 AINN 为 AIN3
//#define MUX_AIN1_AIN3			    BIT13		// 010 = AINP 为 AIN1 且 AINN 为 AIN3
//#define MUX_AIN2_AIN3		     (BIT13+BIT12)		// 011 = AINP 为 AIN2 且 AINN 为 AIN3
//#define MUX_AIN0_GND			    BIT14		// 100 = AINP 为 AIN0 且 AINN 为 GND
//#define MUX_AIN1_GND		     (BIT14+BIT12)		// 101 = AINP 为 AIN1 且 AINN 为 GND
//#define MUX_AIN2_GND		     (BIT14+BIT13)	        // 110 = AINP 为 AIN2 且 AINN 为 GND
//#define MUX_AIN3_GND		     (BIT14+BIT13+BIT12)	// 111 = AINP 为 AIN3 且 AINN 为 GND
//
///**可编程增益放大器配置 BIT11-BIT9 **/
//#define PGA_FSR_6144  		  	0x00		// 000 = FSR 为 ±6.144V
//#define PGA_FSR_4096  		  	BIT9		// 001 = FSR 为 ±4.096V
//#define PGA_FSR_2048  		  	BIT10		// 010 = FSR 为 ±2.048V（默认）
//#define PGA_FSR_1024  		   (BIT10+BIT9)		// 011 = FSR 为 ±1.024V
//#define PGA_FSR_0512  		  	BIT11		// 100 = FSR 为 ±0.512V
//#define PGA_FSR_0256  	  	 (BIT11+BIT9)		// 101 = FSR 为 ±0.256V
//#define PGA_FSR_064   		   (BIT11+BIT10)			// 101 = FSR 为 ±0.064V
//
///**器件工作模式配置 BIT8 **/
//#define MODE_FULL_POWER       0x00		  // 连续转换模式
//#define MODE_LOW_POWER        BIT8 		// 断电并采用单次转换模式（默认）
//
///**数据传输速率 BIT7-BIT5 **/
//#define DR_6SPS      		      0x00		// 000 = 6.25 SPS
//#define DR_12SPS     		      BIT5		// 001 = 12.5 SPS
//#define DR_25SPS     		      BIT6		// 010 = 25 SPS
//#define DR_50SPS             (BIT6+BIT5)		// 011 = 50 SPS
//#define DR_100SPS    		      BIT7		// 100 = 100 SPS（默认）
//#define DR_250SPS    		     (BIT7+BIT5)		// 101 = 250 SPS
//#define DR_500SPS    		     (BIT7+BIT6)		// 110 = 500 SPS
//#define DR_1000SPS    	     (BIT7+BIT6+BIT5)		// 111 = 1000 SPS
//
//// BIT4
//#define REGISTER_FIX0        0x00    // BIT4
//
///**上拉使能 BIT3**/
//#define DRDY_NO_PULL_UP  	   0x00		// 禁用 DOUT/DRDY 引脚的上拉电阻
//#define DRDY_PULL_UP	           BIT3		// 使能 DOUT/DRDY 引脚的上拉电阻（默认）
//
///**控制数据是否写入配置寄存器 BIT2-BIT1 **/
//#define INVALID_CONFIG_DATA	   0x00		// 00 = 无效数据， 不更新配置寄存器内容
//#define VALID_CONFIG_DATA	   BIT1		// 01 = 有效数据， 更新配置寄存器（默认）
//
///**保留BIT0 **/
//#define REGISTER_FIX1        BIT0		// 始终写入 1h

//#define SPI_Transmit(WData, size)  HAL_SPI_Transmit(&hspi1, WData, size, SPI_TIMEOUT);

/* 外部变量 ------------------------------------------------------------------*/
extern __LH7928_DATA_HandleTypeDef LHA7928_cul;	 
extern __LH7928_CONFIG_TypeDef readConfig;

/* 可引用函数定义 ------------------------------------------------------------*/
uint32_t LHA7928_Read_Reg(u16 addr);
void LHA7928_Write_Reg(u16 addr, u16 data);
void LHA7928_Reset(void);
void LHA7928_Process(void);
void LHA7928_Vref(u16 selVref);
void LHA7928_High_Rate(void);
void LHA7928_Setup(void);
void LHA7928_Init(void);
u16 LHA7928_Get_Data(void);
void LHA7928_Low_Power(void);

 /* --------------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_LHA7928 define endif------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* __LHA7928_H__ */

