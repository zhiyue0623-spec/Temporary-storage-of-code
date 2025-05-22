/********************************************************************************************************
**                                        全局常数与子程序定义头文件
**
**                                      Copyright (c) Siargo, Ltd. 2010
**                                            All Rights Reserved.
**
**-------------------------------------------------------------------------------------------------------
********************************************************************************************************/
#ifndef __GlobeTypeDef_H__
#define __GlobeTypeDef_H__

//产品型号定义，若指定某产品则将其余均注释

//#define DP2317_MF6600
#define DP2502_AM34101


#define ENABLE_USE_UART         1
#define ENABLE_IWDG							0

#if (ENABLE_IWDG)
#define DOG_FEED()							HAL_IWDG_Refresh(&hiwdg);
#define DOG_INIT()							MX_IWDG_Init();
#else
#define DOG_FEED()							;
#define DOG_INIT()							;
#endif

//MODBUS_EN和I2CS_EN不能同时开

#ifdef DP2317_MF6600
#define SPI1_EN									1
#define EEPROM_EN								1
#define RS485_EN								1
#define I2CS_EN									0
#define UART1_EN        				1
#define MODBUS_EN								1

#define ENABLE_USE_LHA7928      1
#endif

#ifdef DP2502_AM34101
#define SPI1_EN									0
#define EEPROM_EN								0
#define RS485_EN								0
#define I2CS_EN									1
#define UART3_EN        				1
#define ENABLE_WIRELESS					1
#define ENABLE_LORAWAN					1

#define ENABLE_USE_LHA7928      0
#endif



//typedef u8      u8;    
typedef uint8_t          u8;      // 无符号8位整型变量 
typedef int8_t           s8;      // 有符号8位整型变量 
typedef uint16_t         u16;     // 无符号16位整型变量 
typedef int16_t          s16;     // 有符号16位整型变量 
typedef uint32_t         u32;     // 无符号32位整型变量 
typedef int32_t          s32;     // 有符号32位整型变量 
typedef uint64_t         u64;     // 无符号64位整型变量 
typedef int64_t          s64;     // 有符号64位整型变量 
typedef float            f32;     // 单精度浮点数（32位长度） 
typedef double           f64;     // 双精度浮点数（64位长度）

//typedef __IO uint8_t      vu8;     // 无符号8位整型变量 
//typedef __IO int8_t       vs8;     // 有符号8位整型变量 
//typedef __IO uint16_t    vu16;     // 无符号16位整型变量 
//typedef __IO int16_t     vs16;     // 有符号16位整型变量 
//typedef __IO uint32_t    vu32;     // 无符号32位整型变量 
//typedef __IO int32_t     vs32;     // 有符号32位整型变量 
//typedef __IO uint64_t    vu64;     // 无符号64位整型变量 
//typedef __IO int64_t     vs64;     // 有符号64位整型变量 
//typedef __IO float       vf32;     // 单精度浮点数（32位长度） 
//typedef __IO double      vf64;     // 双精度浮点数（64位长度）

//typedef               bool  INT1;
//typedef unsigned      char  INT8;
//typedef unsigned      char  BYTE;
//typedef u16 int  INT16;
//typedef unsigned long  int  INT32;
//typedef unsigned long  int  INTADC;

/* 串口位定义 ----------------------------------------------------------------*/
#define BIT0   0x0001
#define BIT1   0x0002
#define BIT2   0x0004
#define BIT3   0x0008
#define BIT4   0x0010
#define BIT5   0x0020
#define BIT6   0x0040
#define BIT7   0x0080
#define BIT8   0x0100
#define BIT9   0x0200
#define BIT10  0x0400
#define BIT11  0x0800
#define BIT12  0x1000
#define BIT13  0x2000
#define BIT14  0x4000
#define BIT15  0x8000
#define BIT16  0x10000

#define BITA   BIT10
#define BITB   BIT11
#define BITC   BIT12
#define BITD   BIT13
#define BITE   BIT14
#define BITF   BIT15


//字节高低
#define B2H                                 1
#define B2L                                 0
#define W2H                                 1
#define W2L                                 0
#define SPLIT_B2L   												0
#define SPLIT_B2H   												1	

#define SPLIT_32_TO_16(pData, pose) 				((u16*)(pData))[pose]
#define SPLIT_32_TO_8(pData, pose)  				((u8*)(pData))[pose]
#define SPLIT_16_TO_8(pData, pose)  				((u8*)(pData))[pose]

//大小端转换
#define BigtoLittle16(A)   (( ((u16)(A) & 0xff00) >> 8)    | \
                           (( (u16)(A) & 0x00ff) << 8))
													 
#define BigtoLittle32(A)   ((( (u32)(A) & 0xff000000) >> 24) | \
													 (( (u32)(A) & 0x00ff0000) >> 8)   | \
													 (( (u32)(A) & 0x0000ff00) << 8)   | \
													 (( (u32)(A) & 0x000000ff) << 24))

/* Public typedef ------------------------------------------------------------*/
/* 字/字节联合类型定义 */
typedef union tagWordType
{
   u16 Word;
   u8 Byte[2];
} TypeWord;

/* 双字/字/字节联合类型定义 */
typedef union tagLongType
{
   u32 DWord;
   float Float;
   u16 Word[2];
   u8  Byte[4];
} TypeLong;

/* 双字/字/字节联合类型定义 */
typedef union tagLongLongType
{
   u64 DDWord;
   u32 DWord[2];
   u16 Word[4];
   u8  Byte[8];
} TypeLongLong;

/* 串口位定义 ----------------------------------------------------------------*/
#define RXD_MAX_DATA 256
typedef struct
{
  u16 ReceivedData:      1;
  u16 SendingData:       1;
  u16 SendedData:        1;
  u16 AutoSend:          1;
  u16 AutoReview:        1;
  u16 Reset:             1;
  u16 CommError:         1;
  u16 Command:           1;
} __COM_HandleBitTypeDef;

typedef struct
{
	__COM_HandleBitTypeDef state;	
  u8  RxdData[RXD_MAX_DATA];
  u8  TxdData[RXD_MAX_DATA];
  u16 RxIndex;	
  u16 TxIndex;	
  u16 TxLenth;

} COM_HandleTypeDef;

/* 系统模块工作处理模块定义 ----------------------------------------------------------------*/
// 用于低功耗时判断模块是否正在工作，是否处理完成。
typedef struct
{
  u16 KeyHandle:        1;
  u16 DisplayHandle:    1;
  u16 SaveHandle:       1;
  u16 SampleHandle:     1;
	u16	SampledOver:			1;
	u16	ExtPowerInput:		1;
} __SYS_HandleBitTypeDef;

typedef union
{
	__SYS_HandleBitTypeDef State;	
  u8 Byte[2];
  u16 Word;	
} SYS_HandleTypeDef;


/* 系统定时器状态定义 ----------------------------------------------------------------*/
// 预留8通道状态，以备不同模块使用
typedef struct
{
  u16 TimedEnd:    1;
  u16 Stop:        1;
  u16 Reset:       1;
	u16	Flag:				 1;
} __TIMER_HandleBitTypeDef;

typedef struct
{
	u32 number;
}Timercount_HandleTypeDef;

typedef union
{
	__SYS_HandleBitTypeDef State;	
  u8 Byte[2];
  u16 Word;	
}TIMER_HandleTypeDef;

//
typedef enum{
	OK				=	0,
	FALSE			=	1,
}STAFeedback;


#endif