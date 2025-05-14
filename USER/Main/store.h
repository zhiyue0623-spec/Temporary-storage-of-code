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
#define APP_DATA_DEPTH                  APP_DATA_MAXBYTE/APP_DATA_WIDTH   


#define STO_DATA_HEAD 							0XA6

#define STO_DATA_ADDR_BASE      8
#define STO_DATA_NULL  					0x00

//typedef struct
//{
//	u8 sto_head;
//	SYS_STO_HandleTypeDef sto_sys;
//	SENSOR_STO_HandleTypeDef sto_sensor;
//	COMM_I2C_STO_HandleTypeDef sto_comm_i2c;
//	COMM_UART_STO_HandleTypeDef sto_comm_uart;
//	COMM_REG_STO_HandleTypeDef sto_comm_reg;
//	APP_FUNC_STO_HandleTypeDef sto_app_func;
//	FLOW_STO_HandleTypeDef sto_flow;
//	ALARM_STO_HandleTypeDef sto_alarm;
//	ANALOG_STO_HandleTypeDef sto_analog;
//	u16 sto_wave_freq;
//	KEY_STO_HandleTypeDef sto_key;
//	PLUSE_STO_HandleTypeDef sto_pluse;
//} STO_HandleTypeDef;

//#define STO_DATA_HEAD_ADDR      		offsetof(STO_HandleTypeDef, sto_head)
//#define STO_DATA_HEAD_SIZE  				(sizeof(u8))
//#define STO_DATA_SYS_ADDR      			offsetof(STO_HandleTypeDef, sto_sys)
//#define STO_DATA_SYS_SIZE  					(sizeof(SYS_STO_HandleTypeDef))
//#define STO_DATA_SENSOR_ADDR  			offsetof(STO_HandleTypeDef, sto_sensor)
//#define STO_DATA_SENSOR_SIZE  			(sizeof(SENSOR_STO_HandleTypeDef))
//#define STO_DATA_COMM_I2C_ADDR      offsetof(STO_HandleTypeDef, sto_comm_i2c)
//#define STO_DATA_COMM_I2C_SIZE  		(sizeof(COMM_I2C_STO_HandleTypeDef))
//#define STO_DATA_COMM_UART_ADDR     offsetof(STO_HandleTypeDef, sto_comm_uart)
//#define STO_DATA_COMM_UART_SIZE  		(sizeof(COMM_UART_STO_HandleTypeDef))	
//#define STO_DATA_COMM_REG_ADDR      offsetof(STO_HandleTypeDef, sto_comm_reg)
//#define STO_DATA_COMM_REG_SIZE  		(sizeof(COMM_REG_STO_HandleTypeDef))
//#define STO_DATA_WAVE_ADDR      		offsetof(STO_HandleTypeDef, sto_wave_freq)
//#define STO_DATA_WAVE_SIZE  				(sizeof(u16))
//#define STO_DATA_APP_FUNC_ADDR      offsetof(STO_HandleTypeDef, sto_app_func)
//#define STO_DATA_APP_FUNC_SIZE  		(sizeof(APP_FUNC_STO_HandleTypeDef))
//#define STO_DATA_FLOW_ADDR      		offsetof(STO_HandleTypeDef, sto_flow)
//#define STO_DATA_FLOW_SIZE  				(sizeof(FLOW_STO_HandleTypeDef))
//#define STO_DATA_ALARM_ADDR      		offsetof(STO_HandleTypeDef, sto_alarm)
//#define STO_DATA_ALARM_SIZE  				(sizeof(ALARM_STO_HandleTypeDef))
//#define STO_DATA_ANALOG_ADDR      	offsetof(STO_HandleTypeDef, sto_analog)
//#define STO_DATA_ANALOG_SIZE  			(sizeof(ANALOG_STO_HandleTypeDef))
//#define STO_DATA_KEY_ADDR      			offsetof(STO_HandleTypeDef, sto_key)
//#define STO_DATA_KEY_SIZE  					(sizeof(KEY_STO_HandleTypeDef))
//#define STO_DATA_PLUSE_ADDR      		offsetof(STO_HandleTypeDef, sto_pluse)
//#define STO_DATA_PLUSE_SIZE  				(sizeof(PLUSE_STO_HandleTypeDef))
//#define STO_DATA_SIZE 							(sizeof(STO_HandleTypeDef))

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
