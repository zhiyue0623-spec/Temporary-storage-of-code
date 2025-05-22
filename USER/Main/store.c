/****************************************************************************
** store.c
**
** Copyright (c) Siargo Ltd. 2020
** All Rights Reserved.
**
** BY HYY
**
** 实现系统参数的储存操作
**
**
** 文件历史
** 2020-06-09 韩堉元创建
** 2020-08-20 修改为标准库
** 2020-12-16 测试无bug
*****************************************************************************/

/* Includes ----------------------------------------------------------------*/
#include "../User/Main/HeaderFileList.h"
#include "../User/Main/store.h"
/* 定义变量 ----------------------------------------------------------------*/ 
static STO_STATUS_TypeDef sto_status = {0};
/* 函数定义 ----------------------------------------------------------------*/

/* --------------------------- 驱动代码 ------------------------------------*/
u8 STO_data_write(u16 start_address, u8 *pBuffer, u16 size)
{
	if(EEPROM_MultiWriteByte(start_address, pBuffer, size))
		return STO_ERROR_WRITE;
	return STO_ERROR_OK;
}
void STO_data_read(u16 start_address, u8 *pBuffer, u16 size)
{
	EEPROM_MultiReadByte(start_address, pBuffer, size);
}
/* --------------------------- 用户代码 ------------------------------------*/

u8 STO_data_save(u32 start_address, u8 *pBuffer, u16 size)
{
	u32 tmp_buf_index = start_address;
	u32 end_address = start_address + size; 
	u8 rsp = STO_ERROR_OK;
	
	if(end_address > STO_DATA_SIZE)
		return STO_ERROR_ADDR;
	   
	rsp = STO_data_write(STO_DATA_ADDR_BASE + start_address, pBuffer, size);
	if(rsp != STO_ERROR_OK){
		return rsp;
	}
	return rsp;
}
void STO_default_sys(void)
{
	u8 head = 0x00;
	if(STO_data_write(STO_DATA_ADDR_BASE + STO_DATA_HEAD_ADDR, &head, 1))
    return;
  NVIC_SystemReset();
}

void STO_data_get(u32 start_address, u8 *pBuffer, u16 size)
{	
	STO_data_read(start_address, pBuffer, size);	
}

u8 STO_data_init(u32 start_address, u8 *pBuffer, u16 size)
{
	u8 rsp = STO_ERROR_OK;
	if(sto_status.first_init){
		rsp = STO_data_save(start_address, pBuffer, size);
		if(rsp != STO_ERROR_OK){
			return rsp;
		}
	}
	else 
		STO_data_get(STO_DATA_ADDR_BASE + start_address, pBuffer, size);
	return rsp;	
}

u8 STO_init(void)
{
	u16 i;
	STO_HandleTypeDef sto = {0};
	u8 rst = STO_ERROR_OK;  
	memset((u8*)&sto, STO_DATA_NULL, STO_DATA_SIZE);
// 	FLASH_page_erase(STO_DATA_PAGE_ADDR, 2);
	STO_data_get(STO_DATA_ADDR_BASE + STO_DATA_HEAD_ADDR, (u8 *)&sto.sto_head, STO_DATA_HEAD_SIZE);
	if(sto.sto_head != STO_DATA_HEAD){
		delay_ms(50);
		STO_data_get(STO_DATA_ADDR_BASE + STO_DATA_HEAD_ADDR, (u8 *)&sto.sto_head, STO_DATA_HEAD_SIZE);
		if(sto.sto_head != STO_DATA_HEAD){
			sto_status.first_init = 1;
			sto.sto_head = STO_DATA_HEAD;
			rst = STO_data_write(STO_DATA_ADDR_BASE + STO_DATA_HEAD_ADDR, (u64*)&sto.sto_head, 1);
			if(rst != STO_ERROR_OK)
				return rst;
		}
	}
  return rst;
}

void STO_first_init_stop(void)
{
	
	sto_status.first_init = 0;
}
u8 STO_default_enable_get(void)
{
	return sto_status.default_enable;
}
void STO_default_enable_set(u8 mod)
{
	sto_status.default_enable = mod;
}
/************************ Copyright (c) Siargo Ltd. 2020 *****END OF FILE****/
