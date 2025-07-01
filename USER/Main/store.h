/****************************************************************************
** store.h
**
** Copyright (c) Siargo Ltd. 2020
** All Rights Reserved.
**
** BY HYY
**
** store.c的宏定义和声明
**
**
** 文件历史
** 2020-06-09 韩堉元创建
*****************************************************************************/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __store_H
#define __store_H
#ifdef __cplusplus
 extern "C" {
#endif

/* 宏定义 ----------------------------------------------------------------*/
//#define STO_DATA_PAGE 				1
//#define STO_DATA_BUFF_SIZE 		(STO_DATA_PAGE*FLASH_PAGE_SIZE)
//#define STO_DATA_END 					0x08020000
//#define STO_DATA_PAGE_ADDR 		(STO_DATA_END - STO_DATA_BUFF_SIZE)

//#define BL_DATA_PAGE 				8
//#define BL_DATA_SIZE 				(BL_DATA_PAGE*FLASH_PAGE_SIZE)
//#define BL_DATA_END 				(BL_DATA_PAGE_ADDR + BL_DATA_SIZE)
//#define BL_DATA_PAGE_ADDR 	FLASH_BASE

//#define APP_DATA_PAGE 			(FLASH_PAGE_MAX - BL_DATA_PAGE - STO_DATA_PAGE)
//#define APP_DATA_SIZE 			(APP_DATA_PAGE*FLASH_PAGE_SIZE)
//#define APP_DATA_END 				(APP_DATA_PAGE_ADDR + BL_DATA_SIZE)
//#define APP_DATA_PAGE_ADDR 	BL_DATA_END

//#define STORE_DATA_PAGE_ADDR (STO_DATA_PAGE_ADDR)

//#define APP_DATA_MAXBYTE                APP_DATA_SIZE     
//#define APP_DATA_WIDTH                  128                                             //固定宽度64字节
//#define APP_DATA_DEPTH                  APP_DATA_MAXBYTE/APP_DATA_WIDTH   


#define STO_DATA_NULL  					0x00
#define STO_DATA_START_ADDR     10
#define STO_DATA_END_ADDR				64*40

#define STO_DATA_SYS_SN_ADDR  					STO_DATA_START_ADDR				//序列号
#define STO_DATA_SYS_SN_SIZE  					SYS_SERIRS_SIZE
#define STO_DATA_I2C_ADDR								(STO_DATA_SYS_SN_ADDR+STO_DATA_SYS_SN_SIZE)	
#define STO_DATA_I2C_SIZE								2
#define STO_DATA_AUTOSEND_TIME_ADDR			(STO_DATA_I2C_ADDR+STO_DATA_I2C_SIZE)
#define STO_DATA_AUTOSEND_TIME_SIZE			2


#define STO_ERROR_OK     			  0
#define STO_ERROR_ERASE    			1
#define STO_ERROR_WRITE					2
#define STO_ERROR_TIME_OUT		  3
#define STO_ERROR_ADDR	  		  4

/* 变量声明 ----------------------------------------------------------------*/ 
typedef struct
{
  u8 default_enable:1;                            
	u8 first_init:1;                            		
	u8  :6;                         								
} STO_STATUS_TypeDef;


/* 函数声明 ----------------------------------------------------------------*/ 

u8 STO_data_save(u32 start_address, u8 *pBuffer, u16 size);
u8 STO_default_save(u32 start_address, u8 *pBuffer, u16 size);
u8 STO_default_reset(void);
void STO_default_sys(void);
void STO_data_get(u32 start_address, u8 *pBuffer, u16 size);
u8 STO_data_init(u32 start_address, u8 *pBuffer, u16 size);
u8 STO_init(void);
void STO_first_init_stop(void);
u8 STO_default_enable_get(void);
void STO_default_enable_set(u8 mod);


#ifdef __cplusplus
}
#endif
#endif /*__ store_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ Copyright (c) Siargo Ltd. 2020 *****END OF FILE****/
