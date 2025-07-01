/****************************************************************************
** sys.c
**
** Copyright (c) Siargo Ltd. 2020
** All Rights Reserved.
**
** BY HYY
**
** 实现系统相关操作
**
**
** 文件历史
** 2020-012-14 韩堉元创建
*****************************************************************************/

/* Includes ----------------------------------------------------------------*/
#include "sys.h"
#include "comm_reg.h"
#include "comm_i2c.h"
#include "bootloader.h"
#include "flash.h"
/* 定义变量 ----------------------------------------------------------------*/ 
SYS_CUL_HandleTypeDef sys_cul;
/* 函数定义 ----------------------------------------------------------------*/


/*系统初始化*/
u8 SYS_init(void)
{
	sys_cul.flag.all = 0;
	return 0;
}

/*系统轮询*/
void SYS_polling(void)
{
	u16 flag_check, app_crc_drive, app_crc_pc;
	APP_check_get(&flag_check);
	COMM_I2C_reg_save();
	if(flag_check == COMM_REG_WIRTE_KEY){
		flag_check = 0;
		APP_check_set(&flag_check);
		APP_data_crc_get(&app_crc_drive);
		APP_crc_get(&app_crc_pc);
		if(app_crc_drive == app_crc_pc)
			jump_to_app(APP_DATA_PAGE_ADDR);
	}
}


/************************ Copyright (c) Siargo Ltd. 2020 *****END OF FILE****/
