/****************************************************************************
** comm_i2c.h
**
** Copyright (c) Siargo Ltd. 2021
** All Rights Reserved.
**
** BY HYY
**
** comm_i2c.c的宏定义和声明
**
**
** 文件历史
** 2021-12-14 韩堉元创建
*****************************************************************************/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __comm_i2c_H
#define __comm_i2c_H
#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "GlobeTypeDef.h"
/* 宏定义 ----------------------------------------------------------------*/
 #define COMM_I2C 							hi2c1
 #define COMM_I2C_BUF_SIZE					256

 #define COMM_I2C_MIN_SIZE					2

 #define COMM_I2C_CRC8(pDATA, SIZE)           (u8)HAL_CRC_Calculate(&hcrc, (u32*)pDATA, SIZE)

#define COMM_I2C_DIR_WRITE          0
#define COMM_I2C_DIR_READ           1
/* 变量声明 ----------------------------------------------------------------*/
 typedef struct
 {
	 u8 direction:1;
	 u8 read_flag:1;
	 u8 write_flag:1;
	 u8 save:1;
	 u8 read_addr_err:1;
	 u8 :3;
 } __COMM_I2C_FLAG_BIT_TypeDef;
 typedef union
 {
   u8 all;
   __COMM_I2C_FLAG_BIT_TypeDef bit;
 } __COMM_I2C_FLAG_TypeDef;
 typedef struct
 {
 	u8 rx_buf[COMM_I2C_BUF_SIZE];
 	u8 rx_data_len;
 	u8 tx_buf[3];
 	u16 reg_read_addr;
 	u16 reg_read_addr_index;
 	__COMM_I2C_FLAG_TypeDef flag;
 } COMM_I2C_CUL_HandleTypeDef;
 typedef struct
 {
 	u8 addr;
	u8 reserved1;
	u16  reserved2;
 } COMM_I2C_STO_HandleTypeDef;
/* 函数声明 ----------------------------------------------------------------*/
 u8 COMM_I2C_reveive_enable(void);
 u8 COMM_I2C_transmit_enable(u8 *tx_buf, u16 tx_size);
 void COMM_I2C_read_init(void);
 void COMM_I2C_read_done(void);
 void COMM_I2C_write_init(void);
 void COMM_I2C_write_done(void);
 void COMM_I2C_frame_end(void);
 u8 COMM_I2C_init(void);
 void COMM_I2C_reg_save(void);
 u8 COMM_I2C_addr_set(u16 *pdata);
void COMM_I2C_addr_get(u16 *pdata);




#ifdef __cplusplus
}
#endif
#endif /*__ comm_i2c_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ Copyright (c) Siargo Ltd. 2021 *****END OF FILE****/
