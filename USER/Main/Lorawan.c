#include "../User/Main/HeaderFileList.h"
#include "../User/Main/Lorawan.h"
#include "../User/Device/RA_08H.h"


u8 lorawan_status = 0; 



void LORAWAN_reset(void)
{  
#if(ENABLE_LORAWAN)
	HAL_GPIO_WritePin(LORAWAN_RST_GPIO, LORAWAN_RST_PIN, GPIO_PIN_RESET);
  delay_ms(10);
  HAL_GPIO_WritePin(LORAWAN_RST_GPIO, LORAWAN_RST_PIN, GPIO_PIN_SET);  
	lorawan_status = 0;
#endif
}

u8 LORAWAN_join(void)
{
#if (ENABLE_LORAWAN)
  return E78_DRIVE_join(&LORAWAN_UART, LORAWAN_TIMEOUT);
#endif
}

void LORAWAN_done(u8 *pdata, u8 size)
{
#if (ENABLE_LORAWAN)
//  __SYS_FUNC_TypeDef func = {0};
	u8 tmp_tx_buf[256];
	u8 tmp_tx_data_len = 0;
  u8 tmp_rx_buf[256];
	u8 tmp_rx_data_len = 0;
	u8* tmp_pdata;
	if(size > LORAWAN_MIN_SIZE){
//  if(1){  
    if(strstr((char *)(pdata),"OK+RECV:")){
			tmp_pdata = strstr((char *)(pdata),"OK+RECV:");
      E78_DRIVE_data_get(tmp_pdata, &size, tmp_rx_buf, &tmp_rx_data_len);
    }    
    if(strstr((char *)(pdata),"+CJOIN:OK")){
			lorawan_status = 2;
    }      
    if(strstr((char *)(pdata),"OK+SENT:01")){
			lorawan_status = 0;
//      LORAWAN_VDD_disable();
    }       
    if(strstr((char *)(pdata),"ERR+SEND:00")){
			lorawan_status = 0;   
//      LORAWAN_VDD_disable();
    }        
    if(strstr((char *)(pdata),"+CJOIN:FAIL")){
			lorawan_status = 0;   
//      LORAWAN_VDD_disable();
    }
	}
#endif
}

void LORAWAN_status_set(u8 data)
{	
#if (ENABLE_LORAWAN)
    lorawan_status = data;  
#endif
}

u8 LORAWAN_status_get(void)
{                                                                              
#if (ENABLE_LORAWAN)
    return lorawan_status;  
#endif
}  






