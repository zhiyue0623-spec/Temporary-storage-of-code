/****************************************************************************
** StdKeyEdit.h
**
** Copyright (c) Siargo Ltd. 2020
** All Rights Reserved.
**
*****************************************************************************/

#ifndef __24CL256_H   
#define __24CL256_H

/* Includes ------------------------------------------------------------------*/


/* 定义类型 ------------------------------------------------------------------*/

/* 定义宏 --------------------------------------------------------------------*/
//端口设置

//EEPROM配置参数
#define EEPROM_DEVADDR1 0XA2
#define EEPROM_ADD_SIZE I2C_MEMADD_SIZE_16BIT

extern u8 EEPROM_CLEAN_VAL[];

#define EEPROM_BASE  														0X00     												 		   //EEPROM基地址
#define EEPROM_BIT_SIZE  												256*1024     												   //EEPROM大小，单位bit
#define EEPROM_BYTE_SIZE 												EEPROM_BIT_SIZE/8   								   //EEPROM大小，单位字节
#define EEPROM_PAGE_BYTE_SIZE 									64																		 //EEPROM页写入字节大小
#define EEPROM_PAGE_SIZE												EEPROM_BYTE_SIZE/EEPROM_PAGE_BYTE_SIZE //EEPROOM页数	512页

#define EEPROM_TIME_OUT         								1000

#define EEPROM_WRITE_ENABLE()		HAL_GPIO_WritePin(EEPROM_WP_GPIO_Port, EEPROM_WP_Pin, GPIO_PIN_RESET)
#define EEPROM_WRITE_DISABLE()  HAL_GPIO_WritePin(EEPROM_WP_GPIO_Port, EEPROM_WP_Pin, GPIO_PIN_SET)

#define EEPROM_DATA_WRITE(DevAddress, MemAddress, pData, BufferSize)		SIM_I2C_mem_write(&sim_i2c1, DevAddress, MemAddress, EEPROM_ADD_SIZE, pData, BufferSize, EEPROM_TIME_OUT)
#define EEPROM_DATA_READ(DevAddress, MemAddress, pData, BufferSize)			SIM_I2C_mem_read(&sim_i2c1, DevAddress, MemAddress, EEPROM_ADD_SIZE, pData, BufferSize, EEPROM_TIME_OUT)

//#define EEPROM_DATA_WRITE(DevAddress, MemAddress, pData, BufferSize)	I2CWriteByteAddrData(MemAddress, pData, BufferSize, DevAddress)
//#define EEPROM_DATA_READ(DevAddress, MemAddress, pData, BufferSize)		I2CReadTwoByteAddrData(MemAddress, pData, BufferSize, DevAddress)


/* 外部变量 ------------------------------------------------------------------*/

/* 引用函数定义   ------------------------------------------------------------*/
u8 EEPROM_write_page(u8 DevAddress, u16 MemAddress, u8 *pData, u32 BufferSize);
u8 EEPROM_read_data(u16 DevAddress, u16 MemAddress, uint8_t *pData, uint32_t BufferSize);
u8 EEPROM_ReadByte(u16 MemAddress);
void EEPROM_WriteByte(u16 MemAddress, u8 data);
u8 EEPROM_MultiReadByte(u16 MemAddress, u8 *pData, u32 BufferSize);
u8 EEPROM_MultiWriteByte(u16 MemAddress, u8 *pData, u32 BufferSize);
u8 EEPROM_WriteHalfWord(u16 MemAddress, u16 *pData);
u16 EEPROM_ReadHalfWord(u16 MemAddress);
u8 EEPROM_Clean(u16 MemAddress,u32 BufferSize);
void _24CL256_Init(void);


#endif



