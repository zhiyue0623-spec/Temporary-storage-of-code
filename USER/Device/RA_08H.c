#include "../User/Main/HeaderFileList.h"
#include "../User/Device/RA_08H.h"




void RA_08H_Uart_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	
	GPIO_InitStruct.Pin = GPIO_PIN_5;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	GPIO_InitStruct.Alternate = GPIO_AF4_USART3;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = GPIO_PIN_0;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	GPIO_InitStruct.Alternate = GPIO_AF4_USART3;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}




u8 E78_DRIVE_data_send(UART_HandleTypeDef *huart, u8 *pData, u8 Size, u32 Timeout)
{
  char tmp_tx_buf[128];
  u8 tmp_data_h, tmp_data_l;
  u8 tmp_index = 0;
  u8 i,sta;
  tmp_index = sprintf(tmp_tx_buf, "AT+DTRX=0,1,%d,", Size);
  for(i = 0; i<Size; i++){
    tmp_data_h = hextoa(*pData>>4);
    tmp_data_l = hextoa(*pData&0x0F);
    tmp_tx_buf[tmp_index] = tmp_data_h;
    tmp_index++;
    tmp_tx_buf[tmp_index] = tmp_data_l;
    tmp_index++;
    pData++;
  }
  tmp_tx_buf[tmp_index++] = 0x0D;//»Ø³µ
  tmp_tx_buf[tmp_index++] = 0x0A;//»»ÐÐ
  
  sta = HAL_UART_Transmit(huart, (u8*)tmp_tx_buf, tmp_index,Timeout);
	return sta;
}

u8 E78_DRIVE_join(UART_HandleTypeDef *huart, u32 Timeout)
{
#if (ENABLE_LORAWAN)
  char tmp_tx_buf[128];
  u8 tmp_index = 0;
  tmp_index = sprintf((char*)tmp_tx_buf, "AT+CJOIN=1,0,7,1");            
  tmp_tx_buf[tmp_index++] = 0x0D;
  tmp_tx_buf[tmp_index++] = 0x0A;
  return HAL_UART_Transmit(huart, (u8*)tmp_tx_buf, tmp_index,Timeout);
#endif
}

void E78_DRIVE_data_get(u8 *input_pData, u8 *input_str_len, u8 *output_pData, u8 *output_str_len)
{
  *output_str_len = 0;
  u8 tmpdata=0;
  input_pData+=17; 
  for(;*(input_pData)!=0X0D;input_pData+=2){
    sscanf(input_pData,"%2x", &tmpdata);
    *output_str_len = *output_str_len+1;
    *output_pData=tmpdata;
    output_pData++;
  }
}

