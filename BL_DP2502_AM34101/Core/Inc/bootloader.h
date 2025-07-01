#ifndef __BOOTLOADER_H__
#define __BOOTLOADER_H__

#include "GlobeTypeDef.h"


#define STO_DATA_PAGE 				1
#define STO_DATA_BUFF_SIZE 		(STO_DATA_PAGE*FLASH_PAGE_SIZE)
#define STO_DATA_END 					0x08020000
#define STO_DATA_PAGE_ADDR 		(STO_DATA_END - STO_DATA_BUFF_SIZE)

#define BL_DATA_PAGE 				8
#define BL_DATA_SIZE 				(BL_DATA_PAGE*FLASH_PAGE_SIZE)
#define BL_DATA_END 				(BL_DATA_PAGE_ADDR + BL_DATA_SIZE)
#define BL_DATA_PAGE_ADDR 	FLASH_BASE

#define APP_DATA_PAGE 			(FLASH_PAGE_MAX - BL_DATA_PAGE - STO_DATA_PAGE)
#define APP_DATA_SIZE 			(APP_DATA_PAGE*FLASH_PAGE_SIZE)
#define APP_DATA_END 				(APP_DATA_PAGE_ADDR + BL_DATA_SIZE)
#define APP_DATA_PAGE_ADDR 	BL_DATA_END

#define STORE_DATA_PAGE_ADDR (STO_DATA_PAGE_ADDR)

#define APP_DATA_MAXBYTE                APP_DATA_SIZE     
#define APP_DATA_WIDTH                  128                                             //固定宽度64字节
#define APP_DATA_DEPTH                  APP_DATA_MAXBYTE/APP_DATA_WIDTH                //APP数据帧数

#define APP_JUMP_FLAG                  0X53494152                //跳转APP标志
#define APP_JUMP_FLAG_NULL             0XFFFFFFFF                //跳转APP标志
typedef void (*APP_FUNC)(void);

#define APP_CRC16(pDATA, SIZE)           (u16)HAL_CRC_Calculate(&hcrc, (u32*)pDATA, SIZE)
/* 变量声明 ----------------------------------------------------------------*/ 
typedef struct
{
  u16  modbus_addr;
  u32  modbus_bps;
  u32 status;  
} APP_FLASH_HandleTypeDef;

extern APP_FLASH_HandleTypeDef app;

/* 函数声明 ----------------------------------------------------------------*/ 
void jump_to_app(u32 app_addr);
void APP_depth_get(u16 *pdata);
u8 APP_depth_set(u16 *pdata);
void APP_width_get(u16 *pdata);
void APP_data_get(u16 addr, u16 *pdata, u8 size);
u8 APP_data_set(u16 addr, u16 *pdata, u8 size);
void APP_crc_get(u16 *pdata);
u8 APP_crc_set(u16 *pdata);
u8 APP_check_set(u16 *pdata);
void APP_check_get(u16 *pdata);
void APP_status_get(u16 *pdata);
void APP_data_crc_get(u16 *pdata);
u8 APP_jump_flag_get(void);
void jump_to_app(uint32_t app_addr);









#endif

