#ifndef __WIRELESS_H__
#define __WIRELESS_H__


#define WIRELESS_RX_BUF_SIZE		256
#define WIRELESS_UART 				huart1
#define WIRELESS_TIMEOUT 			1000
#define WIRELESS_MIN_SIZE					3



typedef struct
{
	u8 rx_buf[WIRELESS_RX_BUF_SIZE];
	u8 rx_data_len;
	u8 wireless_flag;
} WIRELESS_CUL_HandleTypeDef;

extern WIRELESS_CUL_HandleTypeDef			wireless_cul;

#define WIRELESS_RECV_IT_IDLE_ENABLE()  			__HAL_UART_ENABLE_IT(&WIRELESS_UART, UART_IT_IDLE); //¿ªÆôIDLEÖÐ¶Ï
#define WIRELESS_RECV_DISABLE()   						HAL_UART_AbortReceive_IT(&WIRELESS_UART)
#define WIRELESS_RECV_IT_ENABLE(pDATA)        HAL_UART_Receive_IT(&WIRELESS_UART, pDATA, WIRELESS_RX_BUF_SIZE)


#define WIRELESS_DATA_SEND(pDATA, SIZE)                                       																			\
														do {                									 																			\
																	HAL_UART_Transmit(&WIRELESS_UART, pDATA, SIZE,WIRELESS_TIMEOUT);         \
                               } while(0)




u8 WIRELESS_cmd_set(u16 *pdata, u8 size);
u8 WIRELESS_autosend(u16 start_reg, u16 reg_len);
void WIRELESS_UART_PeriodElapsedCallback(void);


#endif

