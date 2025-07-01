/****************************************************************************
** comm_reg.c
**
** Copyright (c) Siargo Ltd. 2020
** All Rights Reserved.
**
** BY HYY
**
** 寄存器处理
**
**
** 文件历史
** 2021-12-14 韩堉元创建
*****************************************************************************/

/* Includes ----------------------------------------------------------------*/
#include "comm_reg.h"
#include "comm_i2c.h"
#include "bootloader.h"
/* 定义变量 ----------------------------------------------------------------*/
static COMM_REG_STO_HandleTypeDef comm_reg_sto = {0};
static COMM_REG_CUL_HandleTypeDef comm_reg_cul = {0};
/* 函数定义 ----------------------------------------------------------------*/


/* --------------------------- 用户代码 ------------------------------------*/
u8 COMM_REG_addr_check(u16 addr)
{
	u8 result = 0;
	if(comm_reg_cul.inside_key.Long == COMM_REG_INSID_PASSWARD)
		return result;
	else{
		if(INSIDE_LOCK_PARAMS(addr))
			result = 1;
	}
	if((comm_reg_cul.write_enable_key.Word != COMM_REG_WIRTE_KEY)&&(comm_reg_cul.inside_key.Long != COMM_REG_INSID_WIRTE_KEY)){
		if(PASSWARD_LOCK_PARAMS(addr))
			result = 1;
	}
	return result;
}

u8 COMM_REG_data_get(u16 addr, u16 *pdata, u8 size)
{
	u8 i;
	u16 tmp_addr;
	if (addr < COMM_REGC_CALIB_DATA_BASE)
	{
	  for(i = 0; i < size; i++)
	  {
		  if(addr < COMM_REG_SERIES_1)
			  tmp_addr = comm_reg_sto.reg_map[addr];
		  else
			  tmp_addr = addr;

		  switch(tmp_addr)
		  {
				case COMM_REGA_STATUS     				: APP_status_get(pdata); break;
				case COMM_REGA_DATA_LEN   				: APP_depth_get(pdata); break;
				case COMM_REGA_DATA_CRC   				: APP_crc_get(pdata); break;
				case COMM_REGA_DATA_WIDTH 				: APP_width_get(pdata); break;
				default:                           *pdata = COMM_REG_DATA_NULL; break;
		  }
		  pdata++;
		  addr++;
		}
	}
//	else
//			CALIB_data_get(addr - COMM_REGC_CALIB_DATA_BASE, pdata, size);
	return 0;
}

u8 COMM_REG_data_set(u16 addr, u16 *pdata, u8 size)
{
	u8 i;
  u16 tmp_addr;
	t32 tmp_data32 = {0};
	u16 tmp_buf16[32];
	u8 error_num = 0;

	if(addr < COMM_REGC_CALIB_DATA_BASE){
		for(i = 0; i < size; i++){
			if(COMM_REG_addr_check(addr))
				return 1;
			switch(addr){
				case COMM_REGA_DATA_LEN          : error_num += APP_depth_set(pdata); break;
				case COMM_REGA_DATA_CRC          : error_num += APP_crc_set(pdata);break;
				case COMM_REGA_DATA_CHECK        : error_num += APP_check_set(pdata);break;		
				default:
					;
			}
			pdata++;
			addr++;
		}
	}
	else{
		if(COMM_REG_addr_check(addr))
			return 1;
		error_num += APP_data_set(addr - COMM_REGA_DATA_WRITE, pdata, size);
	}
	if(error_num > 0)
		return 1;
	return 0;
}
void COMM_REG_write_key_reset(void)
{	
	if(comm_reg_cul.write_enable_key.Word == 0xaa55){
		if(!comm_reg_cul.write_key_time--){
			comm_reg_cul.write_enable_key.Word = 0;
			comm_reg_cul.write_key_time = COMM_REG_WIRTE_KEY_TIME;
		}		
	}
}
u8 COMM_REG_init(void)
{
	comm_reg_cul.inside_key.Long = 0;
	comm_reg_cul.write_enable_key.Word = 0;
	comm_reg_cul.write_key_time = COMM_REG_WIRTE_KEY_TIME;
	return 0;
}
/************************ Copyright (c) Siargo Ltd. 2020 *****END OF FILE****/
