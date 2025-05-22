#include "../User/Main/HeaderFileList.h"
#include "../User/Main/wireless.h"
#include "../User/Device/RA_08H.h"


WIRELESS_CUL_HandleTypeDef			wireless_cul;



u8 WIRELESS_cmd_set(u16 *pdata, u8 size)//Í¸´«
{
#if (ENABLE_WIRELESS)
  u8 tmp_tx_buf[WIRELESS_RX_BUF_SIZE];
	u8 lenth = 0;
	u32 i;
	#if (MODBUS_EN)
  u8 tx_data_len = size * 2;
	for(i = 0; i < size; i++){
    tmp_tx_buf[2*i] = SPLIT_16_TO_8(pdata, SPLIT_B2H);
    tmp_tx_buf[2*i + 1] = SPLIT_16_TO_8(pdata, SPLIT_B2L);
    pdata++;
  }   
  if(strstr(tmp_tx_buf, "+++"))
    tx_data_len=3;
  WIRELESS_DATA_SEND(tmp_tx_buf, tx_data_len);
	#endif
	#if (I2CS_EN)
	u8 tx_data_len = size*2;
	for(i=0; i < size; i++)
	{
		tmp_tx_buf[2*i] = SPLIT_16_TO_8(pdata, SPLIT_B2H);
    tmp_tx_buf[2*i + 1] = SPLIT_16_TO_8(pdata, SPLIT_B2L);
    pdata++;
	}
	WIRELESS_DATA_SEND(tmp_tx_buf, tx_data_len);
	#endif
#endif
  return 0;

}

u8 WIRELESS_autosend(u16 start_reg, u16 reg_len)
{
#if (ENABLE_WIRELESS)
  u16 modbus_addr=0;
	u16 rx_buf[WIRELESS_RX_BUF_SIZE];
  u8 tmp_rx_buf[WIRELESS_RX_BUF_SIZE];
  u8 tmp_rx_buf_index = 0;
  u8 tmp_tx_buf[WIRELESS_RX_BUF_SIZE];
  u8 tmp_tx_buf_index = 0;
  TypeWord tmp_start_reg;
  TypeWord tmp_reg_len;
  TypeWord tmp_crc_data;
	u16 tmp_alarm1, tmp_alarm2;
  tmp_start_reg.Word = start_reg;
  tmp_reg_len.Word = reg_len;

#if (MODBUS_EN) 
	COMM_I2C_addr_get(&i2cs_addr);
	//  ALARM_inf_get(ALARM_INF1_POSE, &tmp_alarm1);
	//  ALARM_inf_get(ALARM_INF2_POSE, &tmp_alarm2);
	//	if((tmp_alarm1|tmp_alarm2)!=0){
	//		reg_len+=3;
	//	}
	tmp_rx_buf[tmp_rx_buf_index++] = i2cs_addr;
  tmp_rx_buf[tmp_rx_buf_index++] = 0x03;
  tmp_rx_buf[tmp_rx_buf_index++] = tmp_start_reg.Byte[B2H];
  tmp_rx_buf[tmp_rx_buf_index++] = tmp_start_reg.Byte[B2L];
  tmp_rx_buf[tmp_rx_buf_index++] = tmp_reg_len.Byte[B2H];
  tmp_rx_buf[tmp_rx_buf_index++] = tmp_reg_len.Byte[B2L];
  tmp_crc_data.Word = MODBUS_CRC16(tmp_rx_buf, tmp_rx_buf_index);
	tmp_rx_buf[tmp_rx_buf_index++] = tmp_crc_data.Byte[B2L];
	tmp_rx_buf[tmp_rx_buf_index++] = tmp_crc_data.Byte[B2H];
  
  MODBUS_response(tmp_rx_buf, tmp_rx_buf_index, tmp_tx_buf, &tmp_tx_buf_index);
  LORAWAN_status_set(1);
  return E78_DRIVE_data_send(&WIRELESS_UART, tmp_tx_buf, tmp_tx_buf_index, WIRELESS_TIMEOUT);
	
#endif
#if (I2CS_EN)	
	
	COMM_REG_data_get(start_reg,rx_buf,reg_len);
	u16 tx_data_len = reg_len*2;
	tmp_tx_buf[0] = MBReg[INX_081];//modbusµØÖ·
	tmp_tx_buf[1] = 0x03;
	tmp_tx_buf[2] = tx_data_len;
	for(int i=0; i < tx_data_len; i++)
	{
		tmp_tx_buf[2*i+3] = SPLIT_16_TO_8(&rx_buf[i], SPLIT_B2H);
    tmp_tx_buf[2*i + 1+3] = SPLIT_16_TO_8(&rx_buf[i+1], SPLIT_B2L);
    //&rx_buf++;
	}
	tmp_crc_data.Word = ModBusCRC(tmp_tx_buf, tx_data_len+2);
	tmp_tx_buf[tx_data_len+3] = tmp_crc_data.Byte[B2L];
	tmp_tx_buf[tx_data_len+3+1] = tmp_crc_data.Byte[B2H];
	//for(int i=0;i<reg_len;i++)COMM_I2C_data_get(start_reg,&tmp_rx_buf[i]);
  LORAWAN_status_set(1);
	return E78_DRIVE_data_send(&WIRELESS_UART, tmp_tx_buf, tx_data_len+5, WIRELESS_TIMEOUT);
	
#endif

  
#endif

}


void WIRELESS_done(void)
{
#if (ENABLE_WIRELESS)
  //__SYS_FUNC_TypeDef func = {0};//LYY
	u8 data_len = 0;
	//data_len = MODBUS_RX_BUF_SIZE - __HAL_DMA_GET_COUNTER(MODBUS_UART.hdmarx);
	data_len = wireless_cul.rx_data_len;
	wireless_cul.rx_buf[data_len] = 0;
  //SYS_func_get(&func.all);//LYY
	if(data_len > WIRELESS_MIN_SIZE){
    wireless_cul.rx_buf[data_len] = 0;
#if (ENABLE_LORAWAN)
		LORAWAN_done(wireless_cul.rx_buf, data_len);
#endif	
#if (ENABLE_NBIOT)
	SIM7022_done(wireless_cul.rx_buf, data_len);
#endif      
#if (ENABLE_NBIOT_Y7025)
	Y7025_done(wireless_cul.rx_buf, data_len);
#endif  
#if (ENABLE_GPRS)
	SIM800C_done(wireless_cul.rx_buf, data_len);
#endif
//    if(func.bit.wireless_cmd){
//      MODBUS_DATA_SEND(wireless_cul.rx_buf, data_len);
//    }
    
	}      
#if (!ENABLE_BLE)
	WIRELESS_RECV_DISABLE();   	
  WIRELESS_RECV_IT_ENABLE(wireless_cul.rx_buf); 
#endif
#endif
}









void WIRELESS_UART_PeriodElapsedCallback(void)
{
 #if (ENABLE_WIRELESS)  
  wireless_cul.rx_data_len = WIRELESS_RX_BUF_SIZE - WIRELESS_UART.RxXferCount;
	//MODBUS_RECV_DISABLE();
	wireless_cul.wireless_flag = 1;
#endif  
 #if (ENABLE_BLE)  
	BLE_done(wireless_cul.rx_buf, wireless_cul.rx_data_len);
	WIRELESS_RECV_DISABLE();   	
  WIRELESS_RECV_ENABLE(wireless_cul.rx_buf);
#endif
}




