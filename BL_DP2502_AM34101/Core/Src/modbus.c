/****************************************************************************
** modbus.c
**
** Copyright (c) Siargo Ltd. 2020
** All Rights Reserved.
**
** BY HYY
**
** 实现modbus通信
**
**
** 文件历史
** 2020-12-11 韩堉元创建
*****************************************************************************/

/* Includes ----------------------------------------------------------------*/
#include "modbus.h"
#include "sys.h"
#include "bootloader.h"
#include "crc.h"

/* 定义变量 ----------------------------------------------------------------*/ 
static MODBUS_STO_HandleTypeDef modbus_sto = {0};
static MODBUS_CUL_HandleTypeDef modbus_cul = {0};
/* 函数定义 ----------------------------------------------------------------*/


/* --------------------------- 驱动代码 ------------------------------------*/	
void MODBUS_RECV_ENABLE(u8 *pdata)         
{
//	LL_GPIO_ResetOutputPin(RS485_DEN_GPIO_Port, RS485_DEN_Pin);
//	LL_GPIO_ResetOutputPin(RS485_REN_GPIO_Port, RS485_REN_Pin);
	
	LL_DMA_ConfigAddresses(MODBUS_DMA, MODBUS_DMA_CHANNEL, 
													LL_USART_DMA_GetRegAddr(MODBUS_UART, LL_USART_DMA_REG_DATA_RECEIVE), 
													(uint32_t)pdata, 
													LL_DMA_GetDataTransferDirection(MODBUS_DMA, MODBUS_DMA_CHANNEL));           
	LL_DMA_SetDataLength(MODBUS_DMA, MODBUS_DMA_CHANNEL, MODBUS_RX_BUF_SIZE);    
	
	  
	LL_DMA_EnableIT_TC(MODBUS_DMA, MODBUS_DMA_CHANNEL);
  LL_DMA_EnableIT_TE(MODBUS_DMA, MODBUS_DMA_CHANNEL);
	
	LL_USART_EnableDMAReq_RX(MODBUS_UART);
	LL_DMA_EnableChannel(MODBUS_DMA, MODBUS_DMA_CHANNEL);
}

void MODBUS_RECV_DISABLE(void)
{
	LL_DMA_DisableChannel(MODBUS_DMA, MODBUS_DMA_CHANNEL);
	
}

void MODBUS_DATA_SEND(u8 *pdata, u8 size)
{
	u32 tmp_data_index = 0;
	u16 timeout = MODBUS_TIMEOUT;
	
	LL_GPIO_SetOutputPin(MODBUS_TXEN_GPIO_Port, MODBUS_TXEN_Pin);
  /* Send characters one per one, until last char to be sent */
  while (tmp_data_index < size)
  {
    /* Wait for TXE flag to be raised */
    while (!LL_USART_IsActiveFlag_TXE(MODBUS_UART))
    {
      /* Check Systick counter flag to decrement the time-out value */
      if (LL_SYSTICK_IsActiveCounterFlag()) 
      { 
        if(timeout-- == 0)
        {
					return;
        }
      } 
    }

    /* If last char to be sent, clear TC flag */
    if (tmp_data_index == (size - 1))
    {
      LL_USART_ClearFlag_TC(MODBUS_UART); 
    }

    /* Write character in Transmit Data register.
       TXE flag is cleared by writing data in TDR register */
    LL_USART_TransmitData8(MODBUS_UART, pdata[tmp_data_index++]);
  }
	while (!LL_USART_IsActiveFlag_TC(MODBUS_UART))
  {
	}
	LL_GPIO_ResetOutputPin(MODBUS_TXEN_GPIO_Port, MODBUS_TXEN_Pin);
}
//void MODBUS_addr_get(u16 *pdata)
//{
//	*pdata = modbus_sto.addr;
//}
//
//u8 MODBUS_addr_set(u16 *pdata)
//{
//	if(*pdata != 0){        
//		modbus_sto.addr = *pdata;
//		//if(STO_data_save(STO_DATA_MODBUS_ADDR, (u8*)&modbus_sto, STO_DATA_MODBUS_SIZE) != STO_ERROR_OK)
//		//	return 1;
//		//return 0;
//	}
//	return 0;
//}
//
//void MODBUS_bps_get(u16 *pdata)
//{
//	*pdata = modbus_sto.bps;
//}
//
//u8 MODBUS_bps_set(u16 *bps_index)
//{
//	u32 tmp_bps;
//	switch(*bps_index){
//		case MODBUS_UART_BPS_INDEX_4800:
//			tmp_bps = 4800;
//			break;
//		case MODBUS_UART_BPS_INDEX_9600:
//			tmp_bps = 9600;
//			break;
//		case MODBUS_UART_BPS_INDEX_19200:
//			tmp_bps = 19200;
//			break;
//		case MODBUS_UART_BPS_INDEX_38400:
//			tmp_bps = 38400;
//			break;
//		case MODBUS_UART_BPS_INDEX_57600:
//			tmp_bps = 57600;
//			break;
//		case MODBUS_UART_BPS_INDEX_115200:
//			tmp_bps = 115200;
//			break;
//		default:
//			tmp_bps = 9600;
//			break;
//	}
//	if(MODBUS_BPS_SET(tmp_bps) != HAL_OK)
//		return 1;
//	if(modbus_sto.bps == *bps_index)
//		return 0;
//	modbus_sto.bps = *bps_index;
//	if(STO_data_save(STO_DATA_MODBUS_ADDR, (u8*)&modbus_sto, STO_DATA_MODBUS_SIZE) != STO_ERROR_OK)
//		return 1;
//	return 0;
//}

u8 MODBUS_addr_check(u16 addr)
{
	u32 result = 0;
	if(modbus_cul.inside_key.Long == MODBUS_INSID_PASSWARD)
		return result;
	else{
		if(INSIDE_LOCK_PARAMS(addr))
			result = 1;
	}
	if((modbus_cul.write_enable_key.Word != MODBUS_WIRTE_KEY)&&(modbus_cul.inside_key.Long != MODBUS_INSID_WIRTE_KEY)){
		if(PASSWARD_LOCK_PARAMS(addr))
			result = 1;
	}
	return result;	
}

u8 MODBUS_data_get(u16 addr, u16 *pdata, u8 size)
{
	u32 i;
	if(addr < MB_REGC_CALIB_DATA_BASE){
		for(i = 0; i < size; i++){
			switch(addr){
				case MB_REGA_STATUS     				: APP_status_get(pdata); break;
				case MB_REGA_DATA_LEN   				: APP_depth_get(pdata); break;
				case MB_REGA_DATA_CRC   				: APP_crc_get(pdata); break;
				case MB_REGA_DATA_WIDTH 				: APP_width_get(pdata); break;
				default:                           *pdata = MODBUS_DATA_NULL; break;
			}
			pdata++;
			addr++;
		}
	}
	return 0;
}
u8 MODBUS_data_set(u16 addr, u16 *pdata, u8 size)
{
	u32 i;
	t32 tmp_data32 = {0};
	u16 tmp_buf16[32];
	u32 error_num = 0;
	
	if(addr < MB_REGC_CALIB_DATA_BASE){
		for(i = 0; i < size; i++){
			if(MODBUS_addr_check(addr))
				return 1;
			switch(addr){
				case MB_REGA_DATA_LEN          : error_num += APP_depth_set(pdata); break;
				case MB_REGA_DATA_CRC          : error_num += APP_crc_set(pdata);break;
				case MB_REGA_DATA_CHECK        : error_num += APP_check_set(pdata);break;		
				default:
					;
			}
			pdata++;
			addr++;
		}
	}
	else{
		if(MODBUS_addr_check(addr))
			return 1;
		error_num += APP_data_set(addr - MB_REGA_DATA_WRITE, pdata, size);
	}
	if(error_num > 0)
		return 1;
	return 0;
}

u16 MODBUS_crc16(uint8_t pBuffer[], uint32_t BufferLength)
{
	register uint32_t data = 0;
  register uint32_t index = 0;

	SET_BIT(CRC->CR, CRC_CR_RESET);
	
	/* Compute the CRC of Data Buffer array*/
  for (index = 0; index < (BufferLength / 4); index++)
  {
    data  = ((uint32_t)pBuffer[4U * index] << 24U) | \
                         ((uint32_t)pBuffer[(4U * index) + 1U] << 16U) | \
                         ((uint32_t)pBuffer[(4U * index) + 2U] << 8U)  | \
                         (uint32_t)pBuffer[(4U * index) + 3U];
    LL_CRC_FeedData32(CRC, data);
  }
  
  /* Last bytes specific handling */
  if ((BufferLength % 4) != 0)
  {
    if  (BufferLength % 4 == 1)
    {
      LL_CRC_FeedData8(CRC, pBuffer[4U * index]);
    }
    if  (BufferLength % 4 == 2)
    {
      LL_CRC_FeedData16(CRC, ((uint16_t)(pBuffer[4U * index]) << 8U) | (uint16_t)pBuffer[(4U * index) + 1U]);
    }
    if  (BufferLength % 4 == 3)
    {
      LL_CRC_FeedData16(CRC, ((uint16_t)(pBuffer[4U * index]) << 8U) | (uint16_t)pBuffer[(4U * index) + 1U]);
      LL_CRC_FeedData8(CRC, pBuffer[(4U * index) + 2U]);
    }
  }

  /* Return computed CRC value */
  return(LL_CRC_ReadData16(CRC));
}

u8 MODBUS_response(u8 *pdata_rx, u8 size_rx, u8 *pdata_tx, u8 *size_tx)
{
	u16 tmp_tx_buf_index = 0;
	t16 tmp_data16_buf[MODBUS_RX_BUF_SIZE>>1];
	t16 tmp_address_start;
	u32 tmp_address_end;
	t16 tmp_data_size;
	t16 tmp_crc_data;
	u32 i;
	if(size_rx < MODBUS_MIN_SIZE)
		return 1;
	if((pdata_rx[0] != modbus_sto.addr)&&(pdata_rx[0] != MODBUS_BOARDCASE_ADDR))
		return 1;
	tmp_crc_data.Byte[B2L] = pdata_rx[size_rx - 2];
	tmp_crc_data.Byte[B2H] = pdata_rx[size_rx - 1];
	if(tmp_crc_data.Word != MODBUS_CRC16(pdata_rx, size_rx - 2))
		return 1;
	switch(pdata_rx[1]){
		case MODBUS_READ:
			tmp_address_start.Byte[B2H] = pdata_rx[2];
			tmp_address_start.Byte[B2L] = pdata_rx[3];
			tmp_data_size.Byte[B2H] = pdata_rx[4];
			tmp_data_size.Byte[B2L] = pdata_rx[5];
			tmp_address_end = tmp_address_start.Word + tmp_data_size.Word - 1;
//			if(tmp_address_end <= MB_REG_END){
				pdata_tx[tmp_tx_buf_index++] = pdata_rx[0];
				pdata_tx[tmp_tx_buf_index++] = pdata_rx[1];
				pdata_tx[tmp_tx_buf_index++] = tmp_data_size.Word * 2;
				MODBUS_data_get(tmp_address_start.Word, (u16 *)tmp_data16_buf, tmp_data_size.Word);
				for(i = 0; i < tmp_data_size.Word; i++){
					pdata_tx[tmp_tx_buf_index++] = tmp_data16_buf[i].Byte[B2H];
					pdata_tx[tmp_tx_buf_index++] = tmp_data16_buf[i].Byte[B2L];
				}
				tmp_crc_data.Word = MODBUS_CRC16(pdata_tx, tmp_tx_buf_index);
				pdata_tx[tmp_tx_buf_index++] = tmp_crc_data.Byte[B2L];
				pdata_tx[tmp_tx_buf_index++] = tmp_crc_data.Byte[B2H];
//			}
//			else
//				return 1;
			break;
		case MODBUS_WRITE_ONE:
			tmp_address_start.Byte[B2H] = pdata_rx[2];
			tmp_address_start.Byte[B2L] = pdata_rx[3];
//			if(tmp_address_start.Word <= MB_REG_END){
				tmp_data16_buf[0].Byte[B2H] = pdata_rx[4];
				tmp_data16_buf[0].Byte[B2L] = pdata_rx[5];
				tmp_data_size.Word = 1;
				MODBUS_data_set(tmp_address_start.Word, (u16 *)tmp_data16_buf, tmp_data_size.Word);
				for(i = 0; i < 6; i++){
					pdata_tx[i] = pdata_rx[i];
				}
				tmp_tx_buf_index = i;
				tmp_crc_data.Word = MODBUS_CRC16(pdata_tx, tmp_tx_buf_index);
				pdata_tx[tmp_tx_buf_index++] = tmp_crc_data.Byte[B2L];
				pdata_tx[tmp_tx_buf_index++] = tmp_crc_data.Byte[B2H];
//			}
//			else
//				return 1;
			break;
		case MODBUS_WRITE_MORE:
			tmp_address_start.Byte[B2H] = pdata_rx[2];
			tmp_address_start.Byte[B2L] = pdata_rx[3];
			tmp_data_size.Byte[B2H] = pdata_rx[4];
			tmp_data_size.Byte[B2L] = pdata_rx[5];
			tmp_address_end = tmp_address_start.Word + tmp_data_size.Word - 1;
			if((tmp_data_size.Word<<1) != pdata_rx[6])
				return 1;
//			if(tmp_address_end <= MB_REG_END){
				tmp_tx_buf_index = 7;
				for(i = 0; i < tmp_data_size.Word; i++){
					tmp_data16_buf[i].Byte[B2H] = pdata_rx[tmp_tx_buf_index++];
					tmp_data16_buf[i].Byte[B2L] = pdata_rx[tmp_tx_buf_index++];
				}
				MODBUS_data_set(tmp_address_start.Word, (u16 *)tmp_data16_buf, tmp_data_size.Word);
				for(i = 0; i < 6; i++){
					pdata_tx[i] = pdata_rx[i];
				}
				tmp_tx_buf_index = i;
				tmp_crc_data.Word = MODBUS_CRC16(pdata_tx, tmp_tx_buf_index);
				pdata_tx[tmp_tx_buf_index++] = tmp_crc_data.Byte[B2L];
				pdata_tx[tmp_tx_buf_index++] = tmp_crc_data.Byte[B2H];
//			}
			break;
		default:
			return 1;
	}
	*size_tx = tmp_tx_buf_index;
	return 0;
}

/* --------------------------- 用户代码 ------------------------------------*/
u8 MODBUS_init(void)
{
	u16 tmp_bps;
	modbus_sto.addr = app.modbus_addr;
	modbus_sto.bps = 1;
//	if(STO_data_init(STO_DATA_MODBUS_ADDR, (u8*)&modbus_sto, STO_DATA_MODBUS_SIZE))
//		return 1;
	modbus_cul.inside_key.Long = 0;
	modbus_cul.write_enable_key.Word = 0;
	modbus_cul.rx_data_len = 0;
	tmp_bps = modbus_sto.bps;
//	if(MODBUS_bps_set(&tmp_bps))
//		return 1;
	//HAL_GPIO_WritePin(RS485_DEN_GPIO_Port, RS485_DEN_Pin, GPIO_PIN_RESET);
	//HAL_GPIO_WritePin(RS485_REN_GPIO_Port, RS485_REN_Pin, GPIO_PIN_RESET);
	LL_GPIO_ResetOutputPin(MODBUS_TXEN_GPIO_Port, MODBUS_TXEN_Pin);
	LL_USART_Enable(MODBUS_UART);
  
	MODBUS_RECV_ENABLE(modbus_cul.rx_buf);
	MODBUS_RECV_IT_ENABLE();
	return 0;
}

void MODBUS_lp_enter(void)
{
	//HAL_GPIO_WritePin(RS485_DEN_GPIO_Port, RS485_DEN_Pin, GPIO_PIN_RESET);
	//HAL_GPIO_WritePin(RS485_REN_GPIO_Port, RS485_REN_Pin, GPIO_PIN_SET);	
}
void MODBUS_lp_exit(void)
{
	//HAL_GPIO_WritePin(RS485_DEN_GPIO_Port, RS485_DEN_Pin, GPIO_PIN_RESET);
	//HAL_GPIO_WritePin(RS485_REN_GPIO_Port, RS485_REN_Pin, GPIO_PIN_RESET);
}

void MODBUS_UART_PeriodElapsedCallback(void)
{
	modbus_cul.rx_data_len = MODBUS_RX_BUF_SIZE - LL_DMA_GetDataLength(MODBUS_DMA, MODBUS_DMA_CHANNEL);
	//MODBUS_RECV_DISABLE();
	sys_cul.flag.bit.modbus = 1;
}

void MODBUS_UART_ErrorCallback(void)
{
	MODBUS_RECV_DISABLE();
	MODBUS_RECV_ENABLE(modbus_cul.rx_buf);
}
void MODBUS_done(void)
{
	u32 data_len = 0;
	u8 tmp_tx_buf[MODBUS_RX_BUF_SIZE];
	u8 tmp_tx_data_len = 0;
	//data_len = MODBUS_RX_BUF_SIZE - __HAL_DMA_GET_COUNTER(MODBUS_UART.hdmarx);
	data_len = modbus_cul.rx_data_len;
	if(data_len > 7){
		MODBUS_response(modbus_cul.rx_buf, data_len, tmp_tx_buf, &tmp_tx_data_len);
		if(modbus_cul.rx_buf[0] != MODBUS_BOARDCASE_ADDR)
			MODBUS_DATA_SEND(tmp_tx_buf, tmp_tx_data_len);
	}
	MODBUS_RECV_DISABLE();
	MODBUS_RECV_ENABLE(modbus_cul.rx_buf);
}
/************************ Copyright (c) Siargo Ltd. 2020 *****END OF FILE****/
