/****************************************************************************
** mcuI2C.c
**
** Copyright (c) Siargo Ltd. 2025
** All Rights Reserved.
**
** BY LYY
**
** i2c从机通讯
**
**
** 文件历史
** 2025-05-13 LYY创建
*****************************************************************************/
#include "../User/Main/HeaderFileList.h"
#include "../User/Drivers/SlaverI2C.h"
#include "../User/Main/reg.h"

#if I2CS_EN

//x^8+x^2+x^1+1  0x07 0x00 False Flase		
const __IO u8 CRC8Table[]={
0x00, 0x07, 0x0e, 0x09, 0x1c, 0x1b, 0x12, 0x15, 0x38, 0x3f, 0x36, 0x31, 0x24, 0x23, 0x2a, 0x2d,
0x70, 0x77, 0x7e, 0x79, 0x6c, 0x6b, 0x62, 0x65, 0x48, 0x4f, 0x46, 0x41, 0x54, 0x53, 0x5a, 0x5d,
0xe0, 0xe7, 0xee, 0xe9, 0xfc, 0xfb, 0xf2, 0xf5, 0xd8, 0xdf, 0xd6, 0xd1, 0xc4, 0xc3, 0xca, 0xcd,
0x90, 0x97, 0x9e, 0x99, 0x8c, 0x8b, 0x82, 0x85, 0xa8, 0xaf, 0xa6, 0xa1, 0xb4, 0xb3, 0xba, 0xbd,
0xc7, 0xc0, 0xc9, 0xce, 0xdb, 0xdc, 0xd5, 0xd2, 0xff, 0xf8, 0xf1, 0xf6, 0xe3, 0xe4, 0xed, 0xea,
0xb7, 0xb0, 0xb9, 0xbe, 0xab, 0xac, 0xa5, 0xa2, 0x8f, 0x88, 0x81, 0x86, 0x93, 0x94, 0x9d, 0x9a,
0x27, 0x20, 0x29, 0x2e, 0x3b, 0x3c, 0x35, 0x32, 0x1f, 0x18, 0x11, 0x16, 0x03, 0x04, 0x0d, 0x0a,
0x57, 0x50, 0x59, 0x5e, 0x4b, 0x4c, 0x45, 0x42, 0x6f, 0x68, 0x61, 0x66, 0x73, 0x74, 0x7d, 0x7a,
0x89, 0x8e, 0x87, 0x80, 0x95, 0x92, 0x9b, 0x9c, 0xb1, 0xb6, 0xbf, 0xb8, 0xad, 0xaa, 0xa3, 0xa4,
0xf9, 0xfe, 0xf7, 0xf0, 0xe5, 0xe2, 0xeb, 0xec, 0xc1, 0xc6, 0xcf, 0xc8, 0xdd, 0xda, 0xd3, 0xd4,
0x69, 0x6e, 0x67, 0x60, 0x75, 0x72, 0x7b, 0x7c, 0x51, 0x56, 0x5f, 0x58, 0x4d, 0x4a, 0x43, 0x44,
0x19, 0x1e, 0x17, 0x10, 0x05, 0x02, 0x0b, 0x0c, 0x21, 0x26, 0x2f, 0x28, 0x3d, 0x3a, 0x33, 0x34,
0x4e, 0x49, 0x40, 0x47, 0x52, 0x55, 0x5c, 0x5b, 0x76, 0x71, 0x78, 0x7f, 0x6a, 0x6d, 0x64, 0x63,
0x3e, 0x39, 0x30, 0x37, 0x22, 0x25, 0x2c, 0x2b, 0x06, 0x01, 0x08, 0x0f, 0x1a, 0x1d, 0x14, 0x13,
0xae, 0xa9, 0xa0, 0xa7, 0xb2, 0xb5, 0xbc, 0xbb, 0x96, 0x91, 0x98, 0x9f, 0x8a, 0x8d, 0x84, 0x83,
0xde, 0xd9, 0xd0, 0xd7, 0xc2, 0xc5, 0xcc, 0xcb, 0xe6, 0xe1, 0xe8, 0xef, 0xfa, 0xfd, 0xf4, 0xf3
};

static COMM_I2C_CUL_HandleTypeDef		comm_i2c_cul = {0};
COMM_I2C_STO_HandleTypeDef 	comm_i2c_sto = {0};

__IO u8  CRC8_Table_Word(u16 Data)
{
  __IO u8  crc8 = 0;
	__IO u8 Temp;
	TypeWord tData;

	tData.Word = Data;

	Temp = crc8^tData.Byte[B2H];
	crc8 = CRC8Table[Temp];
	Temp = crc8^tData.Byte[B2L];
	crc8 = CRC8Table[Temp];

  return  crc8;
}
u8 COMM_I2C_init(void)
{
	u16 tmp_data16;
	STO_data_get(STO_DATA_I2C_ADDR, (u8*)&comm_i2c_sto.addr, STO_DATA_I2C_SIZE);
	if(comm_i2c_sto.addr == 0xFFFF)comm_i2c_sto.addr=2;
	delay_ms(10);
	HAL_I2C_EnableListen_IT(&COMM_I2C);
	COMM_I2C_reveive_enable();
	tmp_data16 = comm_i2c_sto.addr;
	COMM_I2C_addr_set(&tmp_data16);
	return 0;
}


u8 COMM_I2C_reveive_enable(void)
{
	return HAL_I2C_Slave_Seq_Receive_DMA(&COMM_I2C, comm_i2c_cul.rx_buf, COMM_I2C_BUF_SIZE, I2C_FIRST_FRAME);
}

u8 COMM_I2C_transmit_enable(u8 *tx_buf, u16 tx_size)
{
	return HAL_I2C_Slave_Seq_Transmit_DMA(&COMM_I2C, tx_buf, tx_size, I2C_FIRST_FRAME);
}

u8 COMM_I2C_rx_len_get(void)
{
	return (COMM_I2C_BUF_SIZE - __HAL_DMA_GET_COUNTER(COMM_I2C.hdmarx));
}

STAFeedback COMM_I2C_data_get(u16 address, u8 *pdata)
{
	TypeWord tmp_tdata;
	COMM_REG_data_get(address, &tmp_tdata.Word, 1);
	pdata[0] = tmp_tdata.Byte[B2H];
	pdata[1] = tmp_tdata.Byte[B2L];
	pdata[2] = CRC8_Table_Word(tmp_tdata.Word);
	return OK;
}

STAFeedback COMM_I2C_addr_set(u16 *pdata)
{
	u32 tmp_addr = *pdata;
	if(tmp_addr > 255)
		tmp_addr = 255;
	HAL_I2C_DisableListen_IT(&COMM_I2C);
	/*---------------------------- I2Cx OAR1 Configuration ---------------------*/
	/* Disable Own Address1 before set the Own Address1 configuration */
	COMM_I2C.Instance->OAR1 &= ~I2C_OAR1_OA1EN;

	/* Configure I2Cx: Own Address1 and ack own address1 mode */
	if (COMM_I2C.Init.AddressingMode == I2C_ADDRESSINGMODE_7BIT)
	{
		COMM_I2C.Instance->OAR1 = (I2C_OAR1_OA1EN | tmp_addr);
	}
	else /* I2C_ADDRESSINGMODE_10BIT */
	{
		COMM_I2C.Instance->OAR1 = (I2C_OAR1_OA1EN | I2C_OAR1_OA1MODE | tmp_addr);
	}
	COMM_I2C.Init.OwnAddress1 = tmp_addr;
	
	comm_i2c_sto.addr = tmp_addr;
	if(STO_data_save(STO_DATA_I2C_ADDR, (u8*)&comm_i2c_sto.addr, STO_DATA_I2C_SIZE) != STO_ERROR_OK)
		return FALSE;
	HAL_I2C_EnableListen_IT(&COMM_I2C);
	COMM_I2C_reveive_enable();
	return OK;
}

void COMM_I2C_addr_get(u16 *pdata)
{
	*pdata = comm_i2c_sto.addr;
}

//主机视角，对应从机为发送
void COMM_I2C_read_init(void)
{
	u32 tmp_rx_data_len = COMM_I2C_rx_len_get();
	if (tmp_rx_data_len == 2) {
		comm_i2c_cul.reg_read_addr = *((u16*)comm_i2c_cul.rx_buf);
	  comm_i2c_cul.reg_read_addr = BigtoLittle16(comm_i2c_cul.reg_read_addr);
	}
	else if (tmp_rx_data_len == 0) {
		;
	}
	else {
		comm_i2c_cul.flag.bit.read_addr_err = 1;
	}

	if (comm_i2c_cul.flag.bit.read_addr_err) {
		comm_i2c_cul.tx_buf[0] = 0XFF;
		comm_i2c_cul.tx_buf[1] = 0XFF;
		comm_i2c_cul.tx_buf[2] = 0XFF;
	}
	else {
		comm_i2c_cul.reg_read_addr_index = comm_i2c_cul.reg_read_addr;
		COMM_I2C_data_get(comm_i2c_cul.reg_read_addr_index, comm_i2c_cul.tx_buf);
	}
	COMM_I2C_transmit_enable(comm_i2c_cul.tx_buf, 3);
	comm_i2c_cul.flag.bit.read_flag = 1;
	comm_i2c_cul.flag.bit.direction = COMM_I2C_DIR_READ;
}
void COMM_I2C_read_done(void)
{
	if(comm_i2c_cul.flag.bit.read_addr_err) {
		comm_i2c_cul.tx_buf[0] = 0XFF;
		comm_i2c_cul.tx_buf[1] = 0XFF;
		comm_i2c_cul.tx_buf[2] = 0XFF;
	}
	else {
		comm_i2c_cul.reg_read_addr_index++;
		COMM_I2C_data_get(comm_i2c_cul.reg_read_addr_index, comm_i2c_cul.tx_buf);
	}
	COMM_I2C_transmit_enable(comm_i2c_cul.tx_buf, 3);
}
void COMM_I2C_write_init(void)
{
	COMM_I2C_reveive_enable();
	comm_i2c_cul.flag.bit.write_flag = 1;
	comm_i2c_cul.flag.bit.direction = COMM_I2C_DIR_WRITE;
}
void COMM_I2C_write_done(void)
{
	COMM_I2C_reveive_enable();
}
void COMM_I2C_frame_end(void)									
{																							//主机读，从机发
	if(comm_i2c_cul.flag.bit.direction == COMM_I2C_DIR_READ){
		comm_i2c_cul.flag.bit.read_flag = 0;
	}
	else{																				//主机发，从机读
		comm_i2c_cul.rx_data_len = COMM_I2C_rx_len_get();
		if(comm_i2c_cul.rx_data_len > 4){					//大于4代表是实际发送的内容
			comm_i2c_cul.flag.bit.save = 1;
			comm_i2c_cul.flag.bit.read_addr_err = 0;
			return;
		}
		else if(comm_i2c_cul.rx_data_len == 2){		//等于2代表主机发送的是从机地址
			comm_i2c_cul.reg_read_addr = *((u16*)comm_i2c_cul.rx_buf);
	    comm_i2c_cul.reg_read_addr = BigtoLittle16(comm_i2c_cul.reg_read_addr);
			
		}
		comm_i2c_cul.flag.bit.write_flag = 0;
	}
	comm_i2c_cul.flag.bit.read_addr_err = 0;
	HAL_I2C_EnableListen_IT(&COMM_I2C);
	COMM_I2C_reveive_enable();
}
void COMM_I2C_reg_save(void)
{
	u16 tmp_reg_len = 0;
	u16 tmp_rx_buf_index = 0;
	u16 tmp_buf_index = 0;
	u16 i = 0;
	u8 tmp_crc = 0;
	TypeWord tmp_buf[256];
	TypeWord tmp_reg_start_addr;
	TypeWord tmp_rx_data;
	if(comm_i2c_cul.flag.bit.save != 1)
		return;
	tmp_reg_start_addr.Byte[B2H] = comm_i2c_cul.rx_buf[tmp_rx_buf_index++];
	tmp_reg_start_addr.Byte[B2L] = comm_i2c_cul.rx_buf[tmp_rx_buf_index++];
	tmp_reg_len = (comm_i2c_cul.rx_data_len - 2) / 3;

	for(i = 0; i < tmp_reg_len ;i++){
		tmp_rx_data.Byte[B2H] = comm_i2c_cul.rx_buf[tmp_rx_buf_index++];
		tmp_rx_data.Byte[B2L] = comm_i2c_cul.rx_buf[tmp_rx_buf_index++];
		tmp_crc = CRC8_Table_Word(tmp_rx_data.Word);
		if(tmp_crc == comm_i2c_cul.rx_buf[tmp_rx_buf_index++]){
			tmp_buf[tmp_buf_index].Byte[B2H] = comm_i2c_cul.rx_buf[tmp_rx_buf_index - 3];
			tmp_buf[tmp_buf_index].Byte[B2L] = comm_i2c_cul.rx_buf[tmp_rx_buf_index - 2];
			tmp_buf_index++;
		}
		else{
			COMM_REG_data_set(tmp_reg_start_addr.Word, (u16*)tmp_buf, tmp_buf_index);
			tmp_reg_start_addr.Word += tmp_buf_index;
			tmp_buf_index = 0;
		}
	}
	COMM_REG_data_set(tmp_reg_start_addr.Word, (u16*)tmp_buf, tmp_buf_index);
	comm_i2c_cul.flag.bit.save = 0;
	HAL_I2C_EnableListen_IT(&COMM_I2C);
	COMM_I2C_reveive_enable();
}


void HAL_I2C_AddrCallback(I2C_HandleTypeDef *hi2c, uint8_t TransferDirection, uint16_t AddrMatchCode)
{
  __HAL_I2C_CLEAR_FLAG(hi2c, I2C_FLAG_ADDR);
  if(hi2c->Instance == COMM_I2C.Instance){

    if(TransferDirection == I2C_DIRECTION_RECEIVE){
    	COMM_I2C_read_init();
    }
    else if(TransferDirection == I2C_DIRECTION_TRANSMIT){
    	COMM_I2C_write_init();
    }
    else
      ;
  }
}
void HAL_I2C_ListenCpltCallback(I2C_HandleTypeDef *hi2c)//当检测到STOP进入
{
  if(hi2c->Instance == COMM_I2C.Instance){
    COMM_I2C_frame_end();
  }
}
void HAL_I2C_SlaveRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
  if(hi2c->Instance == COMM_I2C.Instance){
    COMM_I2C_write_done();
  }
}
void HAL_I2C_SlaveTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
  if(hi2c->Instance == COMM_I2C.Instance){
    COMM_I2C_read_done();
  }
}
void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
  if(hi2c->Instance == COMM_I2C.Instance){
    if ((hi2c->State != HAL_I2C_STATE_LISTEN)&&(hi2c->State != HAL_I2C_STATE_BUSY_RX_LISTEN)&&(hi2c->State != HAL_I2C_STATE_BUSY_TX_LISTEN))
    {
      HAL_I2C_EnableListen_IT(hi2c);
      COMM_I2C_init();
    }
  }
}


#endif
