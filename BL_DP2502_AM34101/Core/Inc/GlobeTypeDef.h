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

#include "main.h"

/* 定义类型 ------------------------------------------------------------------*/
typedef uint8_t            u8;     // 无符号8位整型变量 
typedef int8_t             s8;     // 有符号8位整型变量 
typedef uint16_t          u16;     // 无符号16位整型变量 
typedef int16_t           s16;     // 有符号16位整型变量
typedef uint32_t          u32;     // 无符号32位整型变量 
typedef int32_t           s32;     // 有符号32位整型变量 
typedef uint64_t          u64;     // 无符号64位整型变量
typedef int64_t           s64;     // 有符号64位整型变量
typedef float             f32;     // 单精度浮点数（32位长度）
typedef double            f64;     // 双精度浮点数（64位长度）
//以下为静态变量volatile
typedef __IO uint8_t      vu8;     // 无符号8位整型变量  
typedef __IO int8_t       vs8;     // 有符号8位整型变量
typedef __IO uint16_t    vu16;     // 无符号16位整型变量  
typedef __IO int16_t     vs16;     // 有符号16位整型变量
typedef __IO uint32_t    vu32;     // 无符号32位整型变量 
typedef __IO int32_t     vs32;     // 有符号32位整型变量
typedef __IO uint64_t    vu64;     // 无符号64位整型变量  
typedef __IO int64_t     vs64;     // 有符号64位整型变量
typedef __IO float       vf32;     // 单精度浮点数（32位长度）
typedef __IO double      vf64;     // 双精度浮点数（64位长度）

typedef union tagWordType
{
  uint16_t     Word;
  uint8_t      Byte[2];
} TWordType;

typedef union tagLongType
{
  uint32_t    Long;
  int32_t     SLong;
  float       Float;
  uint16_t    Word[2];
  uint8_t     Byte[4];
} TLongType;

typedef union tagVWordType
{
  __IO uint16_t     Word;
  __IO uint8_t      Byte[2];
} VTWordType;

typedef union tagVLongType
{
  __IO uint32_t    Long;
  __IO int32_t     SLong;
  __IO float       Float;
  __IO uint16_t    Word[2];
  __IO uint8_t     Byte[4];
} VTLongType;

typedef union tagVDLongType
{
  __IO uint64_t    DLong;
} VDLongType;

typedef TWordType       t16;
typedef TLongType       t32;
typedef VTWordType      vt16;
typedef VTLongType      vt32;
typedef VDLongType      vt64;

/* 宏定义 --------------------------------------------------------------------*/
#define  BIT0   0x01
#define  BIT1   0x02
#define  BIT2   0x04
#define  BIT3   0x08
#define  BIT4   0x10
#define  BIT5   0x20
#define  BIT6   0x40
#define  BIT7   0x80
//版本号
#define MAJ_VERSION                        0x00
#define SUB_VERSION                        0x01
#define REV_VERSION                        0x00
#define BUD_VERSION                        0x00

#define TRUE                                1
#define FALSE                               0

//字节高低
#define B2H                                 1
#define B2L                                 0
#define B4H                                 3
#define B4M                                 2
#define B4D                                 1
#define B4L                                 0
#define W2H                                 1
#define W2L                                 0
#define ALL                                 0XFF

#define SPLIT_W2L   0
#define SPLIT_W2H   1
#define SPLIT_B4L   0
#define SPLIT_B4D   1
#define SPLIT_B4M   2
#define SPLIT_B4H   3
#define SPLIT_B2L   0
#define SPLIT_B2H   1	

#define SPLIT_32_TO_16(pData, pose) ((u16*)pData)[pose]
#define SPLIT_32_TO_8(pData, pose)  ((u8*)pData)[pose]
#define SPLIT_16_TO_8(pData, pose)  ((u8*)pData)[pose]


#define BigtoLittle16(A)   (( ((u16)(A) & 0xff00) >> 8)    | \
                           (( (u16)(A) & 0x00ff) << 8))
																			 
#define BigtoLittle32(A)   ((( (u32)(A) & 0xff000000) >> 24) | \
                           (( (u32)(A) & 0x00ff0000) >> 8)   | \
                           (( (u32)(A) & 0x0000ff00) << 8)   | \
                           (( (u32)(A) & 0x000000ff) << 24))




#endif

