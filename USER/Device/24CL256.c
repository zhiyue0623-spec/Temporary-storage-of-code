

/* Includes ----------------------------------------------------------------*/
#include "../User/Main/HeaderFileList.h"
#include "../User/Device/24CL256.h"


/* 定义变量 ----------------------------------------------------------------*/ 

u8 EEPROM_CLEAN_VAL[]={0};
/* --------------------------- 用户代码 ------------------------------------*/
/*EEPROM页写入
DevAddress：驱动地址
pData：			数组指针
MemAddress：储存地址
BufferSize: 数组长度(不大于 EEPROM_PAGE_BYTE_SIZE)
*/
u8 EEPROM_write_page(u8 DevAddress, u16 MemAddress, u8 *pData, u32 BufferSize)
{
  u16 addr_index = MemAddress;
  u8 BufferSize_index = BufferSize; 
  u8 tmp_buf_size;
  if((MemAddress + BufferSize) > EEPROM_BYTE_SIZE)
    return 1;
  EEPROM_WRITE_ENABLE();
  if((MemAddress % EEPROM_PAGE_BYTE_SIZE + BufferSize) > EEPROM_PAGE_BYTE_SIZE){ 
    tmp_buf_size = EEPROM_PAGE_BYTE_SIZE-(MemAddress%EEPROM_PAGE_BYTE_SIZE);    
    if(EEPROM_DATA_WRITE(DevAddress, addr_index, pData,tmp_buf_size) != HAL_OK){  
      EEPROM_WRITE_DISABLE();
      return 1;
    }
    pData += tmp_buf_size;
    BufferSize_index -= tmp_buf_size;
    addr_index += tmp_buf_size;
    for(int i=0; i<BufferSize_index/EEPROM_PAGE_BYTE_SIZE; i++){  
      delay_ms(10);
      if(EEPROM_DATA_WRITE(DevAddress, addr_index, pData,EEPROM_PAGE_BYTE_SIZE) != HAL_OK){ 
        EEPROM_WRITE_DISABLE();
        return 1;
      }  
      pData += EEPROM_PAGE_BYTE_SIZE;
      BufferSize_index -= EEPROM_PAGE_BYTE_SIZE;
      addr_index += EEPROM_PAGE_BYTE_SIZE;
    } 
    delay_ms(10);
    if(EEPROM_DATA_WRITE(DevAddress, addr_index, pData,BufferSize_index) != HAL_OK){  
      EEPROM_WRITE_DISABLE();
      return 1;
    }  
  }
  else
    if(EEPROM_DATA_WRITE(DevAddress, MemAddress, pData, BufferSize) != HAL_OK){ 
      EEPROM_WRITE_DISABLE();
      return 1;
    }
  EEPROM_WRITE_DISABLE();
		delay_ms(10);
  return 0;
}
/*
EEPROM连续读
DevAddress：驱动地址
MemAddress：储存地址
pData：	    数组指针
BufferSize: 数组长度
*/
u8 EEPROM_read_data(u16 DevAddress, u16 MemAddress, uint8_t *pData, uint32_t BufferSize)
{
  if(EEPROM_DATA_READ(DevAddress, MemAddress, pData, BufferSize) != HAL_OK) return 1;
	return 0;
}

u8 EEPROM_ReadByte(u16 MemAddress)
{
  u8 read_data;
  EEPROM_read_data(EEPROM_DEVADDR1, MemAddress, &read_data, 1);
  return read_data;
}

u8 EEPROM_MultiReadByte(u16 MemAddress, u8 *pData, u32 BufferSize)
{
  EEPROM_read_data(EEPROM_DEVADDR1, MemAddress, pData, BufferSize);
  return 0;
}

void EEPROM_WriteByte(u16 MemAddress, u8 data)
{
  EEPROM_write_page(EEPROM_DEVADDR1, MemAddress, &data, 1);
}

u8 EEPROM_MultiWriteByte(u16 MemAddress, u8 *pData, u32 BufferSize)
{
  EEPROM_write_page(EEPROM_DEVADDR1, MemAddress, pData, BufferSize);
  return 0;
}

u8 EEPROM_WriteHalfWord(u16 MemAddress, u16 *pData)
{
	u8 temp_H,temp_L=0;
	
	temp_H = *pData >> 8;
	temp_L = *pData;
	
	EEPROM_WriteByte(MemAddress,temp_H);
	EEPROM_WriteByte(MemAddress+1,temp_L);
	return 0;
}

u16 EEPROM_ReadHalfWord(u16 MemAddress)
{
	u16 read_data;
	u8 read_data_arr[2];
  EEPROM_read_data(EEPROM_DEVADDR1, MemAddress, &read_data_arr[0], 1);
	EEPROM_read_data(EEPROM_DEVADDR1, MemAddress+1, &read_data_arr[1], 1);
	
	read_data = (read_data_arr[0] << 8) + read_data_arr[1];
  return read_data;
}

u8 EEPROM_Clean(u16 MemAddress,u32 BufferSize)
{
	memset(EEPROM_CLEAN_VAL,0xFF,BufferSize);
	EEPROM_write_page(EEPROM_DEVADDR1,MemAddress,EEPROM_CLEAN_VAL,BufferSize);
	return 0;
}

void _24CL256_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
  GPIO_InitStruct.Pin = EEPROM_WP_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(EEPROM_WP_GPIO_Port, &GPIO_InitStruct);
  EEPROM_WRITE_DISABLE();
  
	MX_SIM_I2C1_Init();
}




